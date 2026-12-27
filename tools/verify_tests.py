"""Tests of the parts of verify.py that decide what to run: which files a check needs, which checks a change calls for,
when an earlier pass may be used again, how many checks run at once, and the lock that keeps two heavy runs apart.

Usage: .venv/bin/python tools/verify_tests.py
Most tests build a small made-up project in a temporary folder, so the expected values do not come from this project.
The tests in RealLists read this project's own files: they check that each check's list holds the files its scripts name.
"""
import contextlib, io, json, os, pathlib, re, subprocess, sys, tempfile, threading, time, unittest
from unittest import mock

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import verify as V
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

    def test_a_script_named_without_a_folder_is_the_one_next_to_it(self):
        tree(self.root, {'e/a.js': "spawn(join(HERE, 'fake.mjs')); read('elsewhere.js')\n", 'e/fake.mjs': '', 'elsewhere.js': ''})
        self.assertEqual(L.js_needs(self.root, ['e/a.js']), {'e/a.js', 'e/fake.mjs'})


class NamedFiles(Case):
    # What the scripts lead to, with docs/ and fw/ as in this project: fw/ counts by folder, an/ by the files' own names
    def inputs(self, *scripts): return L.Named(self.root, ['fw'], {'an': 3}, {'build'}).inputs(scripts)

    def setUp(self):
        super().setUp()
        tree(self.root, {'docs/a.md': '', 'docs/p/log.md': '', 'docs/q/log.md': '', 'fw/x/1.bin': '', 'fw/y/2.bin': '', 'e/data.json': '', 'e/build/made.txt': '',
                         'an/x/1/ram.bin': '', 'an/x/1/code.c': '', 'an/y/1/ram.bin': ''})

    def test_python_paths_whole_or_built_with_a_slash(self):
        tree(self.root, {'e/a.py': "A = R / 'docs/a.md'\nB = R / 'fw' / part\nC = open(HERE / 'data.json')\n"})
        self.assertEqual(self.inputs('e/a.py'), {'docs/a.md', 'fw/', 'e/data.json'})
        tree(self.root, {'e/a.py': "A = R / 'docs' / 'a.md'\nB = f'fw/x/{name}.bin'\n"})
        self.assertEqual(self.inputs('e/a.py'), {'docs/a.md', 'fw/x/'})

    def test_javascript_paths_from_the_scripts_own_folder_with_parts_filled_in_later(self):
        tree(self.root, {'e/a.js': "read(new URL(`../docs/${part}/log.md`, import.meta.url)); read(`../fw/x/${n}`); read('./data.json')\n"})
        self.assertEqual(self.inputs('e/a.js'), {'docs/*/log.md', 'fw/x/', 'e/data.json'})
        tree(self.root, {'e/a.js': "const read = name => readFileSync(new URL(`../${name}`, import.meta.url))\nread('docs/a.md')\n"})
        self.assertEqual(self.inputs('e/a.js'), {'docs/a.md'})

    def test_only_the_files_an_analysis_script_names(self):
        tree(self.root, {'e/a.py': "d = R / 'an' / part / version; (d / 'ram.bin').read_bytes()\n", 'e/b.py': "d = R / 'an/x'\n"})
        self.assertEqual(self.inputs('e/a.py'), {'an/*/*/ram.bin'})
        self.assertEqual(self.inputs('e/b.py'), {'an/x/'})             # no name given: all of them

    def test_comments_sentences_and_files_made_on_this_computer_do_not_count(self):
        tree(self.root, {'e/a.py': "\"\"\"See docs/a.md.\"\"\"\n# 'docs/a.md'\nsay('read docs/a.md first')\n", 'e/a.js': "// 'docs/a.md'\nread('./build/made.txt')\n"})
        self.assertEqual(self.inputs('e/a.py', 'e/a.js'), set())

    def test_a_star_stands_for_part_of_one_name(self):
        self.assertEqual(L.expand(self.root, ['docs/*/log.md']), ['docs/p/log.md', 'docs/q/log.md'])
        self.assertTrue(L.covers(['docs/*/log.md'], 'docs/new/log.md')); self.assertFalse(L.covers(['docs/*/log.md'], 'docs/new/more/log.md'))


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

    def test_a_run_that_goes_first_keeps_its_place_between_its_first_try_and_its_wait(self):
        other = L.Lock(self.root / 'lock', 'another'); self.assertTrue(other.take(wait=False))
        main, later = L.Lock(self.root / 'lock', 'main', first=True), L.Lock(self.root / 'lock', 'a branch')
        self.assertFalse(main.take(wait=False)); other.release()
        self.assertFalse(later.take(wait=False), 'a branch took the lock while main waited')
        main.release(); self.assertTrue(later.take(wait=False)); later.release()      # main gave up: nobody is held back

    def test_main_cannot_come_between_a_branchs_look_and_its_try(self):
        other = L.Lock(self.root / 'lock', 'another'); self.assertTrue(other.take(wait=False))
        main, later = L.Lock(self.root / 'lock', 'main', first=True), L.Lock(self.root / 'lock', 'a branch')
        got, grab = [], later.grab
        t = threading.Thread(target=lambda: got.append(main.take(wait=False)))
        # the branch has looked: main comes, and has to wait until the branch has tried
        def tries(): t.start(); time.sleep(0.2); self.assertEqual(got, []); other.release(); return grab()
        later.grab = tries
        self.assertTrue(later.take(wait=False)); t.join(20); self.assertEqual(got, [False])
        later.release(); later.grab = grab
        self.assertFalse(later.take(wait=False)); self.assertTrue(main.take(wait=False)); main.release()

    def test_main_marks_its_place_also_while_a_branch_looks(self):
        main, later = L.Lock(self.root / 'lock', 'main', first=True), L.Lock(self.root / 'lock', 'a branch')
        look = open(main.ahead, 'a+'); L.fcntl.flock(look, L.fcntl.LOCK_EX)
        t = threading.Timer(0.1, look.close); t.start(); main.announce(); t.join()
        self.assertFalse(later.take(wait=False)); main.release(); self.assertTrue(later.take(wait=False)); later.release()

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


# Whole runs of verify.py's main() on a made-up project with made-up checks
class Runs(Case):
    def setUp(self):
        super().setUp(); self.ran = []
        tree(self.root, {'a.txt': '1', 'b.txt': '1'})
        self.git('init', '-q', '-b', 'main'); self.commit('first')
        self.list = [self.check('A', 'a.txt'), self.check('B', 'b.txt')]
        env = {k: v for k, v in os.environ.items() if not k.startswith(('KS_VERIFY', 'KS_VERSIONS'))}
        for p in (mock.patch.object(V, 'R', self.root), mock.patch.object(V, 'checks', lambda jobs, versions='all': self.list), mock.patch.dict(os.environ, env, clear=True)):
            p.start(); self.addCleanup(p.stop)

    # Run git in the made-up project
    def git(self, *args):
        return subprocess.run(['git', '-c', 'user.name=t', '-c', 'user.email=t@example.invalid', '-c', 'commit.gpgsign=false', *args],
                              cwd=self.root, check=True, capture_output=True, text=True).stdout.strip()

    # Commit everything
    def commit(self, text): self.git('add', '-A'); self.git('commit', '-qm', text)

    # A made-up check that reads one file, notes that it ran, and does `also` while it runs
    def check(self, name, file, also=lambda: None, starts=2):
        def run(): self.ran.append(name); also(); return []
        return V.Check(name, run, [file], starts)

    # One run with these words on the command line: (exit code, what it printed). self.ran then holds the checks that ran
    def verify(self, *words):
        self.ran.clear(); out = io.StringIO()
        with mock.patch.object(sys, 'argv', ['verify.py', *words]), contextlib.redirect_stdout(out): code = V.main()
        return code, out.getvalue()

    # Start `count` runs of every check while another run holds the lock, call `meanwhile`, let them go on and wait for them
    def waiting(self, count, meanwhile=lambda: None):
        self.ran.clear(); held = L.Lock(self.root / '.git/verify.lock', 'another run'); self.assertTrue(held.take(wait=False))
        out = io.StringIO(); runs = [threading.Thread(target=V.main) for _ in range(count)]
        with mock.patch.object(sys, 'argv', ['verify.py']), contextlib.redirect_stdout(out):
            for r in runs: r.start()
            until = time.time() + 20
            while out.getvalue().count('Waiting') < count and time.time() < until: time.sleep(0.02)
            meanwhile(); held.release()
            for r in runs: r.join(20)

    def test_changed_on_main_sees_what_was_committed_since_the_last_checked_commit(self):
        self.assertEqual(self.verify()[0], 0)                          # every check passes at the first commit
        tree(self.root, {'a.txt': '2'}); self.commit('a fix on main')
        self.verify('--changed'); self.assertEqual(self.ran, ['A'])
        tree(self.root, {'b.txt': '2'}); self.commit('another')         # the run above moved the mark: A is not called for again
        self.verify('--changed', '--no-cache'); self.assertEqual(self.ran, ['B'])

    def test_changed_on_main_counts_what_is_not_committed_and_does_not_mark_it(self):
        self.verify(); tree(self.root, {'a.txt': '2'})
        self.verify('--changed', '--no-cache'); self.assertEqual(self.ran, ['A'])
        self.commit('now committed'); self.verify('--changed', '--no-cache'); self.assertEqual(self.ran, ['A'])

    def test_changed_on_main_with_no_checked_commit_runs_everything(self):
        self.verify('--changed'); self.assertEqual(sorted(self.ran), ['A', 'B'])

    def test_a_listing_that_only_people_read_calls_for_no_check_and_another_file_on_no_list_for_all(self):
        self.verify(); tree(self.root, {'analysis/bms/2.19/listing.asm': '1', '.gitignore': 'x'}); self.commit('listings')
        self.verify('--changed', '--no-cache'); self.assertEqual(self.ran, [])
        tree(self.root, {'other.txt': '1'}); self.commit('who knows what reads this')
        self.verify('--changed', '--no-cache'); self.assertEqual(sorted(self.ran), ['A', 'B'])

    def test_a_failed_run_does_not_mark_the_commit(self):
        self.verify(); good = self.list[0]
        bad = self.check('A', 'a.txt'); bad.run = lambda: self.ran.append('A') or ['wrong']; self.list[0] = bad
        tree(self.root, {'a.txt': '2'}); self.commit('a fault on main')
        self.assertEqual(self.verify('--changed')[0], 1); self.list[0] = good
        self.verify('--changed'); self.assertEqual(self.ran, ['A'])

    def test_a_branch_checked_from_a_checked_commit_counts_on_main_after_the_merge(self):
        self.verify(); self.git('checkout', '-qb', 'work'); tree(self.root, {'a.txt': '2'}); self.commit('mine')
        self.verify('--changed'); self.assertEqual(self.ran, ['A'])
        self.git('checkout', '-q', 'main'); self.git('merge', '-q', '--no-ff', '-m', 'merge', 'work')
        self.verify('--changed', '--no-cache'); self.assertEqual(self.ran, [])

    def test_a_branch_checked_from_an_unchecked_commit_does_not_hide_that_commit(self):
        self.verify(); tree(self.root, {'b.txt': '2'}); self.commit('on main, not checked')
        self.git('checkout', '-qb', 'work'); tree(self.root, {'a.txt': '2'}); self.commit('mine')
        self.verify('--changed'); self.assertEqual(self.ran, ['A'])
        self.git('checkout', '-q', 'main'); self.git('merge', '-q', '--no-ff', '-m', 'merge', 'work')
        self.verify('--changed'); self.assertEqual(self.ran, ['B'])

    def test_a_pass_is_remembered_for_the_files_as_they_are_when_the_check_starts(self):
        self.waiting(1, lambda: tree(self.root, {'a.txt': '2'}))       # A runs with '2'
        self.assertEqual(sorted(self.ran), ['A', 'B'])
        self.verify(); self.assertEqual(self.ran, [])
        tree(self.root, {'a.txt': '1'}); self.verify(); self.assertEqual(self.ran, ['A'])

    def test_a_pass_is_not_remembered_if_a_file_changes_while_the_check_runs(self):
        self.list[0] = self.check('A', 'a.txt', lambda: tree(self.root, {'a.txt': '2'}))
        self.assertIn('changed while', self.verify()[1]); self.list[0] = self.check('A', 'a.txt')
        self.verify(); self.assertEqual(self.ran, ['A'])
        tree(self.root, {'a.txt': '1'}); self.verify(); self.assertEqual(self.ran, ['A'])

    def test_a_file_changed_and_put_back_while_the_check_runs_counts_as_changed(self):
        def there_and_back(): tree(self.root, {'a.txt': '2'}); time.sleep(0.01); tree(self.root, {'a.txt': '1'})
        self.list[0] = self.check('A', 'a.txt', there_and_back); self.verify()
        self.verify(); self.assertEqual(self.ran, ['A'])

    def test_a_run_that_waited_skips_what_passed_meanwhile(self):
        self.waiting(2); self.assertEqual(sorted(self.ran), ['A', 'B'])

    # The made-up checks, as verify.py makes them for a run with these versions
    def narrowed(self):
        made = lambda jobs, versions='all': [self.check(n, f).narrow(versions) for n, f in (('A', 'a.txt'), ('B', 'b.txt'))]
        p = mock.patch.object(V, 'checks', made); p.start(); self.addCleanup(p.stop)

    def test_a_pass_with_the_newest_version_does_not_count_when_every_version_is_asked_for(self):
        self.narrowed()
        self.assertIn('newest version', self.verify()[1]); self.assertEqual(sorted(self.ran), ['A', 'B'])
        self.verify(); self.assertEqual(self.ran, [])
        self.assertIn('Every version', self.verify('--full')[1]); self.assertEqual(sorted(self.ran), ['A', 'B'])
        self.verify('--all-versions', 'A'); self.assertEqual(self.ran, [])

    def test_a_pass_with_every_version_counts_when_only_the_newest_is_asked_for(self):
        self.narrowed()
        self.verify('--full'); self.assertEqual(sorted(self.ran), ['A', 'B'])
        os.environ.pop('KS_VERSIONS'); self.verify(); self.assertEqual(self.ran, [])

    def test_the_tests_are_told_to_run_every_version_only_with_a_flag(self):
        self.narrowed()
        self.verify(); self.assertNotIn('KS_VERSIONS', os.environ)
        self.verify('--all-versions', 'A'); self.assertEqual(os.environ.get('KS_VERSIONS'), 'all')


# The time limit that verify.py gives a test file
class Limits(unittest.TestCase):
    def test_a_program_that_ends_in_time_gives_its_exit_code_and_what_it_printed(self):
        r = V.limited(['sh', '-c', 'echo done; exit 3'], 20)
        self.assertEqual((r.returncode, r.stdout), (3, 'done\n'))

    def test_a_program_that_hangs_is_stopped_at_the_limit_with_what_it_started(self):
        started = time.time(); r = V.limited(['sh', '-c', 'sleep 60 & echo $!; sleep 60'], 0.5)
        self.assertIsNone(r); self.assertLess(time.time() - started, 10)


# The checks that verify.py makes for a made-up project
class Lists(Case):
    def setUp(self):
        super().setUp()
        for p in (mock.patch.object(V, 'R', self.root), mock.patch.object(V.shutil, 'which', lambda name: None)): p.start(); self.addCleanup(p.stop)
        tree(self.root, {'tools/bms_model.py': "\"\"\"See decompiled.c.\"\"\"\nram = R / 'analysis/bms' / version / 'ram.bin'   # not listing.asm\nfw = R / 'firmware/bms/x.bin'\n",
                         'analysis/bms/2.19/ram.bin': '1', 'analysis/bms/2.19/decompiled.c': '1', 'analysis/bms/2.19/listing.asm': '1',
                         'firmware/bms/x.bin': '1', 'firmware/display/y.bin': '1', 'requirements.txt': ''})

    # The key of one check, with everything read afresh
    def key(self, name='Battery model'):
        c = next(c for c in V.checks(1) if c.name == name); return L.Hashes(self.root).key(c.name, c.keyed, c.about)

    def test_a_file_that_the_check_does_not_read_leaves_its_key_alone(self):
        before = self.key()
        for f in ('analysis/bms/2.19/decompiled.c', 'analysis/bms/2.19/listing.asm', 'analysis/bms/2.20/ghidra.log', 'firmware/display/y.bin'):
            tree(self.root, {f: '2'}); self.assertEqual(before, self.key(), f)

    def test_a_file_that_the_check_reads_changes_its_key(self):
        for f in ('analysis/bms/2.19/ram.bin', 'analysis/bms/2.20/ram.bin', 'firmware/bms/x.bin'):
            before = self.key(); tree(self.root, {f: '2'}); self.assertNotEqual(before, self.key(), f)

    def test_a_listing_counts_for_a_check_whose_script_reads_it(self):
        tree(self.root, {'tools/bms_model.py': "t = open(R / 'analysis/bms/2.19' / 'decompiled.c')\n"})
        before = self.key(); tree(self.root, {'analysis/bms/2.19/decompiled.c': '2'}); self.assertNotEqual(before, self.key())


# This project's own lists
class RealLists(unittest.TestCase):
    @classmethod
    def setUpClass(cls): cls.checks = {c.name: c for c in V.checks(1)}

    # The files of this project that a script names between quotes, found in a plainer way than verify_lib.py's: any quoted
    # text on a line that is not a comment, taken from the top of the project and from the script's own folder
    def quoted(self, name):
        found = set()
        for line in (V.R / name).read_text().split('\n'):
            if line.strip().startswith(('//', '#', '*')): continue
            for text in re.findall(r"""['"`]([\w.][\w./+-]*\.\w+)['"`]""", line):
                for base in (V.R, (V.R / name).parent):
                    p = pathlib.Path(os.path.normpath(base / text))
                    if p.is_file() and p.is_relative_to(V.R): found.add(p.relative_to(V.R).as_posix())
        return found

    def test_every_file_a_test_names_is_on_its_checks_list(self):
        missing, seen = [], 0
        for c in self.checks.values():
            if c.quick or c.name == 'Choosing the checks': continue        # that one reads the scripts' text, not what they read
            for test in [n for n in c.needs if re.search(r'\.test\.js$|(^|/)test_\w+\.py$', n)]:
                for f in self.quoted(test): seen += 1; missing += [] if L.covers(c.needs, f) else [f'{c.name}: {test} reads {f}']
        self.assertEqual(missing, []); self.assertGreater(seen, 50)

    def test_the_pages_that_tests_read_call_for_those_tests(self):
        for name, page in (('Simulator engine: 3D view, notes', 'docs/controller/release-notes-en.json'), ('Simulator engine: 3D view, markdown', 'docs/bms/changelog.md'),
                           ('Probe: battery_probe', 'docs/bms/reference.md')):
            if name in self.checks: self.assertTrue(L.covers(self.checks[name].needs, page), f'{name}: {page}')

    def test_the_page_and_its_style_sheet_call_for_the_tests_that_read_them_and_not_for_every_test_of_the_3d_view(self):
        if not (V.R / 'sim/web/style.css').exists() or 'Simulator engine: 3D view, panels' not in self.checks: self.skipTest('needs the 3D view and Node.js')
        reads = lambda f: {n for n, c in self.checks.items() if not c.quick and L.covers(c.needs, f)}
        self.assertEqual(reads('sim/web/style.css'), {'Simulator engine: 3D view, panels'})
        page = reads('sim/web/index.html')
        self.assertIn('Simulator engine: 3D view, choices', page); self.assertNotIn('Simulator engine: 3D view, store', page); self.assertLess(len(page), 12)
        # and a page file that no test names is still on a list, so that a change to it does not call for every check
        for f in L.expand(V.R, ['sim/web/']):
            if '/test/' not in f: self.assertTrue(any(L.covers(c.needs, f) for c in self.checks.values()), f)

    def test_no_check_lists_a_file_that_only_people_read(self):
        for c in self.checks.values():
            for f in ('analysis/controller/2.55/decompiled.c', 'analysis/controller/2.55/listing.asm', 'analysis/controller/2.55/ghidra.log'):
                self.assertFalse(L.covers(c.needs, f), f'{c.name}: {f}')


if __name__ == '__main__':
    unittest.main()
