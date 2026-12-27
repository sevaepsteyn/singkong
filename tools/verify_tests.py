"""Tests of the parts of verify.py that decide what to run: which files a check needs, which checks a change calls for,
when an earlier pass may be used again, how many checks run at once, and the lock that keeps two heavy runs apart.

Usage: .venv/bin/python tools/verify_tests.py
Each test builds a small made-up project in a temporary folder, so the expected values do not come from this project.
"""
import json, os, pathlib, subprocess, sys, tempfile, threading, time, unittest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import verify_lib as L


# Write the files of a made-up project: {path: text}
def tree(root, files):
    for name, text in files.items():
        p = pathlib.Path(root) / name; p.parent.mkdir(parents=True, exist_ok=True); p.write_text(text)


class Case(unittest.TestCase):
    # Each test gets an empty folder
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory(); self.root = pathlib.Path(self.tmp.name).resolve()
        self.addCleanup(self.tmp.cleanup)


class PythonNeeds(Case):
    def test_follows_imports_through_other_scripts(self):
        tree(self.root, {'tools/a.py': 'import os, b\n', 'tools/b.py': 'from c import x\n', 'tools/c.py': 'x = 1\n', 'tools/d.py': ''})
        self.assertEqual(L.python_needs(self.root, ['tools/a.py']), {'tools/a.py', 'tools/b.py', 'tools/c.py'})

    def test_finds_modules_named_from_the_top_folder(self):
        tree(self.root, {'sim/__init__.py': '', 'sim/probe.py': 'from sim.controller import BASE\n', 'sim/controller.py': '', 'sim/frames.py': '',
                         'sim/tests/test_a.py': 'from sim.probe import Probe\nfrom sim import frames\n'})
        self.assertEqual(L.python_needs(self.root, ['sim/tests/test_a.py']),
                         {'sim/tests/test_a.py', 'sim/probe.py', 'sim/controller.py', 'sim/frames.py', 'sim/__init__.py'})

    def test_a_script_in_another_folder_finds_the_tools(self):
        tree(self.root, {'sim/frames.py': 'import sys\nsys.path.insert(0, "tools")\nimport model\n', 'tools/model.py': ''})
        self.assertEqual(L.python_needs(self.root, ['sim/frames.py']), {'sim/frames.py', 'tools/model.py'})

    def test_a_script_named_in_a_string_counts_as_needed(self):
        tree(self.root, {'tools/a.py': "subprocess.run(['python', 'tools/b.py'])\nrun('c.py')\n", 'tools/b.py': '', 'tools/c.py': '', 'tools/d.py': ''})
        self.assertEqual(L.python_needs(self.root, ['tools/a.py']), {'tools/a.py', 'tools/b.py', 'tools/c.py'})

    def test_imports_inside_functions_count(self):
        tree(self.root, {'tools/a.py': 'def f():\n    from b import y\n', 'tools/b.py': ''})
        self.assertEqual(L.python_needs(self.root, ['tools/a.py']), {'tools/a.py', 'tools/b.py'})

    def test_a_file_that_does_not_parse_still_gives_what_its_text_names(self):
        tree(self.root, {'tools/a.py': 'import b\nthis is not python (\n', 'tools/b.py': ''})
        self.assertEqual(L.python_needs(self.root, ['tools/a.py']), {'tools/a.py', 'tools/b.py'})


class JavaScriptNeeds(Case):
    def test_follows_imports_workers_and_parent_folders(self):
        tree(self.root, {'e/test/a.test.js': "import { x } from '../board.js'\nimport { each } from './versions.js'\n",
                         'e/board.js': "import { y } from './core.js'\n", 'e/core.js': '', 'e/other.js': '',
                         'e/test/versions.js': "new Worker(new URL('./worker.js', import.meta.url))\n", 'e/test/worker.js': ''})
        self.assertEqual(L.js_needs(self.root, ['e/test/a.test.js']),
                         {'e/test/a.test.js', 'e/board.js', 'e/core.js', 'e/test/versions.js', 'e/test/worker.js'})

    def test_a_missing_file_is_left_out(self):
        tree(self.root, {'e/a.js': "import './gone.js'\n"})
        self.assertEqual(L.js_needs(self.root, ['e/a.js']), {'e/a.js'})


class Inputs(Case):
    def test_a_folder_gives_every_file_in_it(self):
        tree(self.root, {'fw/a.bin': '1', 'fw/sub/b.bin': '2', 'fw/__pycache__/x.pyc': '3', 'one.txt': '4', 'two.txt': '5'})
        self.assertEqual(L.expand(self.root, ['fw/', 'one.txt', 'missing.txt']), ['fw/a.bin', 'fw/sub/b.bin', 'one.txt'])

    def test_covers(self):
        self.assertTrue(L.covers(['fw/', 'one.txt'], 'fw/sub/b.bin'))
        self.assertTrue(L.covers(['fw/', 'one.txt'], 'one.txt'))
        self.assertFalse(L.covers(['fw/', 'one.txt'], 'fwx/b.bin'))
        self.assertFalse(L.covers(['fw/', 'one.txt'], 'two.txt'))


class Selection(unittest.TestCase):
    INPUTS = {'links': ['README.md', 'docs/'], 'files': ['firmware/'], 'model': ['tools/model.py', 'tools/lib.py', 'firmware/'],
              'pictures': ['tools/draw.py', 'tools/lib.py', 'docs/img/', 'firmware/'], 'engine': ['sim/engine/core.js', 'firmware/']}

    def test_a_page_selects_only_the_check_of_the_pages(self):
        self.assertEqual(L.select(self.INPUTS, ['docs/a.md']), ({'links'}, []))

    def test_a_script_selects_the_checks_that_need_it(self):
        self.assertEqual(L.select(self.INPUTS, ['tools/model.py']), ({'model'}, []))
        self.assertEqual(L.select(self.INPUTS, ['tools/lib.py', 'README.md']), ({'model', 'pictures', 'links'}, []))

    def test_a_picture_selects_the_check_that_draws_it(self):
        self.assertEqual(L.select(self.INPUTS, ['docs/img/a.png']), ({'links', 'pictures'}, []))

    def test_firmware_selects_everything_that_reads_it(self):
        self.assertEqual(L.select(self.INPUTS, ['firmware/x/manifest.csv'])[0], {'files', 'model', 'pictures', 'engine'})

    def test_a_file_no_check_knows_is_reported(self):
        self.assertEqual(L.select(self.INPUTS, ['docs/a.md', '.gitignore', 'tools/deleted.py']), ({'links'}, ['.gitignore', 'tools/deleted.py']))

    def test_no_change_selects_nothing(self):
        self.assertEqual(L.select(self.INPUTS, []), (set(), []))


class Keys(Case):
    def setUp(self):
        super().setUp(); tree(self.root, {'a.py': 'one', 'fw/x.bin': 'two', 'other.txt': 'three'})

    # The key of the made-up check, with a new reader of the files each time
    def key(self, name='check', inputs=('a.py', 'fw/'), about='python 3'):
        return L.Hashes(self.root).key(name, inputs, about)

    def test_the_same_files_give_the_same_key(self):
        self.assertEqual(self.key(), self.key())

    def test_a_changed_input_changes_the_key(self):
        before = self.key(); (self.root / 'fw/x.bin').write_text('TWO')
        self.assertNotEqual(before, self.key())

    def test_a_new_or_a_removed_input_changes_the_key(self):
        before = self.key(); (self.root / 'fw/y.bin').write_text('')
        added = self.key(); self.assertNotEqual(before, added)
        (self.root / 'a.py').unlink(); self.assertNotEqual(added, self.key())

    def test_moving_bytes_from_one_file_to_the_next_changes_the_key(self):
        tree(self.root, {'p/a': 'xy', 'p/b': 'z'}); before = self.key(inputs=['p/'])
        tree(self.root, {'p/a': 'x', 'p/b': 'yz'}); self.assertNotEqual(before, self.key(inputs=['p/']))

    def test_a_file_that_is_not_an_input_does_not(self):
        before = self.key(); (self.root / 'other.txt').write_text('changed')
        self.assertEqual(before, self.key())

    def test_the_name_and_the_programs_used_are_part_of_the_key(self):
        self.assertNotEqual(self.key(), self.key(name='other'))
        self.assertNotEqual(self.key(), self.key(about='python 4'))


class Passes(Case):
    def test_a_pass_is_remembered_only_for_its_key(self):
        store = L.Passes(self.root / 'cache'); self.assertIsNone(store.passed('check', 'k1'))
        store.record('check', 'k1', 12.5)
        again = L.Passes(self.root / 'cache')
        self.assertEqual(again.passed('check', 'k1')['seconds'], 12.5)
        self.assertIsNone(again.passed('check', 'k2')); self.assertIsNone(again.passed('other', 'k1'))
        self.assertEqual(again.seconds('check'), 12.5); self.assertEqual(again.seconds('other'), 0)

    def test_two_runs_at_once_keep_each_others_passes(self):
        one, two = L.Passes(self.root / 'cache'), L.Passes(self.root / 'cache')
        one.record('a', 'k1', 1); two.record('b', 'k2', 2)
        again = L.Passes(self.root / 'cache')
        self.assertIsNotNone(again.passed('a', 'k1')); self.assertIsNotNone(again.passed('b', 'k2'))

    def test_a_damaged_file_is_treated_as_no_pass(self):
        store = L.Passes(self.root / 'cache'); store.record('check', 'k1', 1)
        for f in (self.root / 'cache').iterdir(): f.write_text('{not json')
        self.assertIsNone(L.Passes(self.root / 'cache').passed('check', 'k1')); self.assertEqual(store.seconds('check'), 0)
        store.record('check', 'k1', 1); self.assertIsNotNone(L.Passes(self.root / 'cache').passed('check', 'k1'))

    def test_each_check_has_its_own_file_whatever_its_name(self):
        store = L.Passes(self.root / 'cache'); store.record('a/b: c', 'k1', 1); store.record('a/b: d', 'k2', 1)
        self.assertEqual(len(list((self.root / 'cache').iterdir())), 2)
        self.assertIsNotNone(store.passed('a/b: c', 'k1')); self.assertIsNone(store.passed('a/b: c', 'k2'))


class Sources(unittest.TestCase):
    def test_the_mark_of_a_function_changes_with_its_text_only(self):
        def one(): return 1
        def two(): return 2
        self.assertEqual(L.source_mark([one, two]), L.source_mark([one, two]))
        self.assertNotEqual(L.source_mark([one]), L.source_mark([two]))
        self.assertNotEqual(L.source_mark([one]), L.source_mark([one, two]))


class Turns(unittest.TestCase):
    def test_starts_as_many_as_fit(self):
        waiting = [('big', 4), ('a', 1), ('b', 1), ('c', 1)]
        self.assertEqual(L.fitting(waiting, 0, 5), ['big', 'a'])
        self.assertEqual(L.fitting(waiting[2:], 5, 5), [])
        self.assertEqual(L.fitting(waiting[2:], 4, 5), ['b'])

    def test_a_check_wider_than_the_limit_runs_alone(self):
        self.assertEqual(L.fitting([('wide', 9), ('a', 1)], 0, 4), ['wide'])
        self.assertEqual(L.fitting([('wide', 9), ('a', 1)], 1, 4), ['a'])

    def test_width_is_held_to_the_limit(self):
        self.assertEqual(L.width(9, 4), 4); self.assertEqual(L.width(1, 4), 1); self.assertEqual(L.width(0, 4), 1)

    def test_the_limit_comes_from_the_option_then_the_setting_then_four_fifths_of_the_processors(self):
        self.assertEqual(L.limit(3, {'KS_VERIFY_JOBS': '2'}, 10), 3)
        self.assertEqual(L.limit(None, {'KS_VERIFY_JOBS': '2'}, 10), 2)
        self.assertEqual(L.limit(None, {}, 10), 8); self.assertEqual(L.limit(None, {}, 4), 3); self.assertEqual(L.limit(None, {}, 1), 1)
        self.assertEqual(L.limit(0, {}, 10), 1)


# A second process that takes the lock, says so, and holds it until it is told to stop or is killed
HOLDER = '''
import sys
sys.path.insert(0, sys.argv[1])
import verify_lib as L
lock = L.Lock(sys.argv[2], 'the other worktree')
assert lock.take(wait=False)
print('held', flush=True)
sys.stdin.read()
'''


class Locking(Case):
    # Start the second process and wait until it holds the lock
    def holder(self):
        p = subprocess.Popen([sys.executable, '-c', HOLDER, str(pathlib.Path(__file__).resolve().parent), str(self.root / 'lock')],
                             stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True)
        self.addCleanup(lambda: (p.kill(), p.wait(), p.stdin.close(), p.stdout.close()))
        self.assertEqual(p.stdout.readline().strip(), 'held')
        return p

    def test_a_free_lock_is_taken_at_once_and_can_be_taken_again_after_release(self):
        a = L.Lock(self.root / 'lock', 'here'); self.assertTrue(a.take(wait=False)); a.release()
        b = L.Lock(self.root / 'lock', 'here'); self.assertTrue(b.take(wait=False)); b.release()

    def test_a_held_lock_is_refused_and_names_its_holder(self):
        p = self.holder(); mine = L.Lock(self.root / 'lock', 'here')
        self.assertFalse(mine.take(wait=False))
        who = mine.holder()
        self.assertEqual(who['pid'], p.pid); self.assertEqual(who['where'], 'the other worktree')
        self.assertLess(abs(who['started'] - time.time()), 60)

    def test_a_waiting_run_goes_on_when_the_holder_ends(self):
        p = self.holder(); mine = L.Lock(self.root / 'lock', 'here'); said = []
        started = time.time(); p.stdin.write('x'); p.stdin.close()      # the holder ends by itself in a moment
        self.assertTrue(mine.take(wait=True, say=said.append, every=0.05))
        self.assertLess(time.time() - started, 20)
        self.assertEqual(mine.holder()['pid'], os.getpid()); mine.release()

    def test_waiting_says_who_holds_the_lock(self):
        p = self.holder(); mine = L.Lock(self.root / 'lock', 'here'); said = []
        # the holder is stopped only after the first message, so there is something to wait for
        def say(text): said.append(text); p.kill()
        self.assertTrue(mine.take(wait=True, say=say, every=0.05))
        self.assertIn(str(p.pid), said[0]); self.assertIn('the other worktree', said[0]); mine.release()

    def test_a_run_that_goes_first_gets_the_lock_before_one_that_waited_longer(self):
        p = self.holder(); order = []
        later = L.Lock(self.root / 'lock', 'a branch'); main = L.Lock(self.root / 'lock', 'main', first=True)
        def wait(lock, name):
            lock.take(wait=True, say=lambda _: None, every=0.05); order.append(name); time.sleep(0.3); lock.release()
        a = threading.Thread(target=wait, args=(later, 'branch')); a.start(); time.sleep(0.3)
        b = threading.Thread(target=wait, args=(main, 'main')); b.start(); time.sleep(0.3)
        p.kill(); p.wait(); a.join(20); b.join(20)
        self.assertEqual(order, ['main', 'branch'])

    def test_a_run_that_goes_first_and_is_gone_does_not_hold_the_others_back(self):
        main = L.Lock(self.root / 'lock', 'main', first=True); self.assertTrue(main.take(wait=False)); main.release()
        mine = L.Lock(self.root / 'lock', 'a branch'); self.assertTrue(mine.take(wait=False)); mine.release()

    def test_a_holder_that_is_killed_frees_the_lock(self):
        p = self.holder(); mine = L.Lock(self.root / 'lock', 'here')
        self.assertFalse(mine.take(wait=False))
        p.kill(); p.wait()
        self.assertTrue(mine.take(wait=False)); mine.release()


class Changed(Case):
    # Run git in the made-up project
    def git(self, *args):
        subprocess.run(['git', '-c', 'user.name=t', '-c', 'user.email=t@example.invalid', '-c', 'commit.gpgsign=false', *args],
                       cwd=self.root, check=True, capture_output=True)

    def test_lists_what_differs_from_main_committed_or_not_and_new_files_but_not_ignored_ones(self):
        tree(self.root, {'a.txt': '1', 'b.txt': '1', 'c.txt': '1', 'gone.txt': '1', '.gitignore': '*.bin\n'})
        self.git('init', '-q', '-b', 'main'); self.git('add', '.'); self.git('commit', '-qm', 'first')
        self.git('checkout', '-qb', 'work')
        tree(self.root, {'a.txt': '2'}); self.git('commit', '-qam', 'second')
        tree(self.root, {'b.txt': '2', 'new file.txt': '', 'x.bin': ''}); (self.root / 'gone.txt').unlink()
        self.assertEqual(L.changed(self.root, 'main'), ['a.txt', 'b.txt', 'gone.txt', 'new file.txt'])

    def test_main_moving_on_does_not_count_as_a_change(self):
        tree(self.root, {'a.txt': '1', 'b.txt': '1'})
        self.git('init', '-q', '-b', 'main'); self.git('add', '.'); self.git('commit', '-qm', 'first')
        self.git('checkout', '-qb', 'work'); tree(self.root, {'a.txt': '2'}); self.git('commit', '-qam', 'mine')
        self.git('checkout', '-q', 'main'); tree(self.root, {'b.txt': '2'}); self.git('commit', '-qam', 'theirs')
        self.git('checkout', '-q', 'work')
        self.assertEqual(L.changed(self.root, 'main'), ['a.txt'])

    def test_no_such_branch_gives_none(self):
        tree(self.root, {'a.txt': '1'}); self.git('init', '-q', '-b', 'trunk'); self.git('add', '.'); self.git('commit', '-qm', 'first')
        self.assertIsNone(L.changed(self.root, 'main'))


if __name__ == '__main__':
    unittest.main()
