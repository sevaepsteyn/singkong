"""Check the project: files, documentation links, and every result that can be re-run.

Usage: .venv/bin/python tools/verify.py                  every check, with the newest version of each program only
       .venv/bin/python tools/verify.py --full           every check, with every version: 20 controllers, 11 displays, 2 batteries
       .venv/bin/python tools/verify.py --changed        only the checks that the files changed since main call for;
                                                         on main: changed since the last commit that passed
       .venv/bin/python tools/verify.py NAME ...         the checks whose names contain one of these words, such as: engine
       .venv/bin/python tools/verify.py --list           the checks, what each takes, and whether it would run now

Options: --since BRANCH   with --changed: compare with this branch or commit and not with main
         --jobs N         keep at most N processors busy (default: four fifths of them, or the KS_VERIFY_JOBS setting)
         --no-cache       run every chosen check, also those that passed before with the same files
         --no-wait        if another run holds the lock, stop at once with exit code 2
         --full           every check, and every version of each program in the tests that ride or start them
         --all-versions   every version, for the checks chosen by --changed or by name

A check that passed is not run again while everything it reads is the same: its own script, the scripts that one uses,
the firmware, analysis files and pages that those name, and the versions of Python, its packages and Node.js. The passes are kept in
verify-cache/ in git's own folder, which all worktrees share. The quick checks (files, links, packages) always run.

The long tests ride or start the newest controller (2.55), display (1.13) and battery (2.19) only: 20 rides cost 20 times
as much as one. --full and --all-versions give every version (they set KS_VERSIONS=all, which the tests read; KS_VERSIONS=254,255
names versions). A pass with every version also counts when only the newest is asked for, and not the other way round.

Only one run with heavy checks goes on at a time on this computer, in any worktree: the others wait for it, and say whose
run they wait for. With nothing remembered, a run with --full takes about 20 minutes on 5 of 10 processors and 13 on 8; see docs/tools.md.

Works offline and changes nothing in the project. Exits with 1 if any check fails.
Setup, including how to get the firmware, is in docs/tools.md.
"""
import argparse, concurrent.futures, csv, filecmp, hashlib, importlib.metadata, os, pathlib, re, shutil, signal, subprocess, sys, tempfile, time

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import verify_lib as L

R = pathlib.Path(__file__).resolve().parent.parent
PARTS = ('controller', 'bms', 'display')
APP = 'app'                                           # the folder for copies of KingSong's app


# Every check returns a list of problems; an empty list means it passed

def python_packages():
    """The versions in requirements.txt are installed."""
    bad = []
    for line in (R / 'requirements.txt').read_text().split('\n'):
        name, _, want = line.split('#')[0].strip().partition('==')
        if not name: continue
        try: have = importlib.metadata.version(name)
        except importlib.metadata.PackageNotFoundError: have = 'not installed'
        if have != want: bad.append(f'{name}: {have}, should be {want}')
    return bad


def firmware_files():
    """Every file in the manifests is there with the right hash, and there are no others."""
    bad = []
    for part in PARTS:
        d, listed = R / 'firmware' / part, set()
        for m in d.glob('manifest*.csv'):
            with open(m, newline='', encoding='utf-8') as f: rows = list(csv.DictReader(f))
            for r in rows:
                f = d / r['file']; listed.add(r['file'])
                if not f.exists(): bad.append(f'missing: {part}/{f.name}')
                elif hashlib.sha256(f.read_bytes()).hexdigest() != r['sha256']: bad.append(f'wrong hash: {part}/{f.name}')
        bad += [f'not in a manifest: {part}/{p.name}' for p in d.glob('*.bin') if p.name not in listed]
    return bad


def app_files():
    """Copies of KingSong's app, if there are any, are the versions in the manifest. Nothing else needs them."""
    with open(R / 'app/manifest.csv', newline='', encoding='utf-8') as f: want = {r['file']: r['sha256'] for r in csv.DictReader(f)}
    return [f'not in the manifest, or wrong hash: app/{p.name}' for p in (R / 'app').glob('*.apk')
            if hashlib.sha256(p.read_bytes()).hexdigest() != want.get(p.name)]


def decryption():
    """Decrypting the controller files again gives the same files and the same list."""
    with tempfile.TemporaryDirectory() as t:
        bad = run('decrypt_controller.py', str(R / 'firmware/controller'), t)
        if bad: return bad
        from decrypt_controller import encrypt
        new = sorted(pathlib.Path(t).iterdir())
        for p in new:                                 # and encrypting them again gives KingSong's files
            if p.suffix == '.bin' and encrypt(p.read_bytes()) != (R / 'firmware/controller' / p.name.replace('-decrypted', '')).read_bytes():
                return [f'encrypting again differs: {p.name}']
        return [f'differs: {p.name}' for p in new if not (q := R / 'firmware/controller' / p.name).exists() or not filecmp.cmp(p, q, False)] \
            or ([] if new else ['nothing was decrypted'])


def starting_memory():
    """ram.bin and params.json for the 20 controller versions can be rebuilt exactly from the firmware."""
    from emulate_tiltback import FILES
    bad = []
    with tempfile.TemporaryDirectory() as t:
        for ver, (name, *_) in FILES.items():
            out = pathlib.Path(t) / ver; out.mkdir()
            bad += run('restore_ram.py', str(R / f'firmware/controller/{name}-decrypted.bin'), str(out))
            bad += [f'differs: {ver}/{p.name}' for p in out.iterdir() if not filecmp.cmp(p, R / 'analysis/controller' / ver / p.name, False)]
            if not (out / 'ram.bin').exists(): bad.append(f'{ver}: no ram.bin made')
    return bad


def doc_links():
    """Links between the pages, and to headings in them, all lead somewhere."""
    pages, bad = [*R.glob('*.md'), *(R / 'docs').glob('**/*.md')], []
    def anchor(h):                                    # GitHub's rule for turning a heading into a link
        h = re.sub(r'\[([^\]]*)\]\([^)]*\)', r'\1', h.lstrip('#').strip()).replace('`', '').replace('*', '')
        return re.sub(r'[^\w\- ]', '', h.lower()).strip().replace(' ', '-')
    anchors = {p.resolve(): {anchor(l) for l in p.read_text().split('\n') if re.match('#+ ', l)} for p in pages}
    for p in pages:
        for target in re.findall(r'\]\(([^)\s]+)\)', p.read_text()):
            if re.match(r'\w+:', target): continue
            f, _, a = target.partition('#'); q = (p.parent / f).resolve() if f else p.resolve()
            if not q.exists() or a and a not in anchors.get(q, ()): bad.append(f'{p.relative_to(R)}: {target}')
    return bad


def python_scripts():
    """Every Python script in tools/ and sim/ can be read by Python. For the scripts that no other check runs, this is the only check."""
    bad = []
    for p in sorted([*(R / 'tools').glob('**/*.py'), *(R / 'sim').glob('**/*.py')]):
        try: compile(p.read_text(), str(p), 'exec')
        except SyntaxError as e: bad.append(f'{p.relative_to(R)}: line {e.lineno}: {e.msg}')
    return bad


# Run one of the tools; it passes if it exits with 0
def run(script, *args):
    r = subprocess.run([sys.executable, str(R / 'tools' / script), *args], capture_output=True, text=True)
    return [] if r.returncode == 0 else (r.stdout + r.stderr).strip().split('\n')[-6:]


# One file of the probe's own tests (sim/tests/): KingSong's programs start in it as the reference pages say
def boot_probe(module):
    r = limited([sys.executable, '-m', 'unittest', module], LIMIT, cwd=R)
    if r is None: return [f'still running after {LIMIT} s: stopped. A test that hangs, or a very busy computer']
    return [] if r.returncode == 0 else r.stderr.strip().split('\n')[-12:]


# The longest a test file may run [s]: 5 minutes with the newest versions, where the slowest takes one; 30 with every version.
# main() sets it. Without it a test that hangs holds the whole run up until its own limits end, if it has any
LIMIT = 1800


# Run a program and wait for it, but no longer than `seconds`: then it and what it started are stopped, and None is returned
def limited(command, seconds, **more):
    p = subprocess.Popen(command, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, start_new_session=True, **more)
    try: p.stdout_text, p.stderr_text = p.communicate(timeout=seconds)
    except subprocess.TimeoutExpired:
        try: os.killpg(p.pid, signal.SIGKILL)
        except OSError: pass
        p.communicate(); return None
    return subprocess.CompletedProcess(command, p.returncode, p.stdout_text, p.stderr_text)


# One test file of the simulator's JavaScript engine or of its 3D view. `threads` is given to the files that run every
# controller version in worker threads: see sim/engine/test/versions.js
def engine(file, threads):
    r = limited(['node', '--test', file], LIMIT, cwd=R, env={**os.environ, 'KS_JOBS': str(threads)})
    if r is None: return [f'still running after {LIMIT} s: stopped. A test that hangs, or a very busy computer']
    return [] if r.returncode == 0 else [l for l in r.stdout.split('\n') if l.startswith(('✖', 'not ok'))][:12] or r.stderr.strip().split('\n')[-6:]


def bluetooth_helper():
    """The Bluetooth helper's own logic passes its tests, built with the Swift on this computer. No radio is used."""
    r = subprocess.run(['sh', 'sim/bluetooth/run.sh', 'test'], capture_output=True, text=True, cwd=R)
    return [] if r.returncode == 0 else (r.stdout + r.stderr).strip().split('\n')[-12:]


def javascript_reads(files):
    """Node.js can read each of these files: they have no mistakes of grammar. It does not run them."""
    bad = []
    for f in files:
        r = subprocess.run(['node', '--check', f], capture_output=True, text=True, cwd=R)
        if r.returncode: bad.append(f'{f}: ' + ' '.join(r.stderr.strip().split('\n')[:1] + r.stderr.strip().split('\n')[-1:] if 'SyntaxError' not in r.stderr else [l for l in r.stderr.split('\n') if 'SyntaxError' in l][:1]))
    return bad


# The source is made afresh, so this does not touch or test an edited copy
def display_boot():
    """The display program starts from power-on in the emulator, and its pins show the screen it means to draw."""
    with tempfile.TemporaryDirectory() as t: return run('boot_display.py', t)


def display_pictures():
    """The pictures in the documentation are what the display program draws."""
    return run('display_screens.py', '--check')


def rebuilding():
    """Source made from the display, controller and battery files builds to the same files again."""
    bad = []
    with tempfile.TemporaryDirectory() as t:
        for part in PARTS:
            src = str(pathlib.Path(t) / f'{part}.s')
            bad += run('disassemble.py', part, src) or run('build_firmware.py', part, src, str(pathlib.Path(t) / f'{part}.bin'), '--same')
    return bad


# One check: its name, the function that runs it, the files it reads (see verify_lib.py), how many processes or threads it
# starts, and whether it is one of the quick ones. Quick checks always run, are never taken from an earlier pass, and
# need no lock. A check's key is made from the files it reads, from `about`, which names the programs it runs with and what
# it is called with, and from the text of the functions in `code`, which are the ones in this script that carry it out.
# This script is on every check's list, so that `--changed` runs everything after a change to it; but only those functions
# are part of the key, so that a change elsewhere in this script does not make every check run again
class Check:
    def __init__(self, name, run, needs, starts=1, quick=False, about='', code=(), own=False):
        self.name, self.run, self.needs, self.starts, self.quick = name, run, sorted(set(needs)), starts, quick
        self.about = f'{about} {L.source_mark(code)} {PARTS} {APP}'
        self.keyed = [n for n in self.needs if own or n not in OWN]
        self.wider = None

    # Say which versions the tests run, if not all of them: this goes into the key, so that a pass with the newest version
    # is not taken for a pass with all. `wider` is the key's text for all versions: such a pass counts for fewer too
    def narrow(self, versions):
        if versions != 'all' and not self.quick: self.wider, self.about = self.about, f'{self.about} versions {versions}'
        return self


# What every check's result may depend on: this script and the pinned packages
OWN = ['tools/verify.py', 'tools/verify_lib.py']
COMMON = [*OWN, 'requirements.txt']
# The firmware and the analysis files are on a check's list only if one of its scripts names them. Scripts make up the names
# in firmware/ as they run, so a folder of it counts as a whole. analysis/<part>/<version>/ also holds files that only
# people read, such as decompiled.c, so there the files count whose own names the scripts give. See Named in verify_lib.py
DATA, SORTS = ['firmware'], {'analysis': 3}
# What no check reads, so that a change to it calls for the quick checks only: the listings in analysis/ that are for people
# (a file there that a check does read is on that check's list, which is looked at first), the scripts that make them, and
# git's own list. Any other file that is on no list still calls for every check, as nobody can say what it affects
UNREAD = ['.gitignore', 'analysis/', 'tools/ghidra/', 'tools/blutter-dispatch.patch']
# Folders in sim/bluetooth/ for what is made on each computer: git ignores them and no check reads them
MADE = {'build', 'log', 'state'}


# The installed version of Python and of each pinned package, and the kind of processor
def python_about():
    packages = []
    for name in ('capstone', 'unicorn'):
        try: packages.append(f'{name} {importlib.metadata.version(name)}')
        except importlib.metadata.PackageNotFoundError: packages.append(f'{name} missing')
    return f'python {sys.version} {os.uname().machine} ' + ' '.join(packages)


# The size and date of a program outside the project, such as the assembler: enough to notice a different one
def program_about(path):
    try: s = os.stat(path); return f'{path.name} {s.st_size} {int(s.st_mtime)}'
    except OSError: return f'{path.name} missing'


# All the checks, in the order they are listed. `jobs` is the most processors a run may keep busy. `versions` is what the
# tests run of each program: 'all', or the KS_VERSIONS setting they are given, or 'newest'
def checks(jobs, versions='all'):
    return [c.narrow(versions) for c in every_check(jobs, versions == 'all')]


# `wide`: the tests run every version, so those that run them side by side start many processes; with a few versions, 2
def every_check(jobs, wide=True):
    many = lambda starts: starts if wide else 2
    py, data = python_about(), L.Named(R, DATA, SORTS, MADE)
    # what a check reads: these scripts, every script they use, and the other files that those or its own functions name
    def reads(entries, code=()):
        found = L.python_needs(R, entries); return [*found, *data.inputs(found, code)]
    # a check that runs one of the tools
    def tool(name, script, *args, starts=1, more=(), about=''):
        return Check(name, lambda: run(script, *args), [*reads([f'tools/{script}']), *COMMON, *more], starts, about=f'{py}{about} {script} {args}', code=[run])
    def made(name, fn, entries, starts=1, more=(), about=''):
        return Check(name, fn, [*reads(entries, [fn]), *COMMON, *more], starts, about=py + about, code=[fn, run])
    scripts = sorted(p.relative_to(R).as_posix() for d in ('tools', 'sim') for p in (R / d).glob('**/*.py'))
    pages = sorted(p.name for p in R.glob('*.md'))
    all_ = [
        Check('Python packages', python_packages, COMMON, quick=True),
        Check('Firmware files', firmware_files, ['firmware/', *COMMON], quick=True),
        Check('App files', app_files, [f'{APP}/', *COMMON], quick=True),
        Check('Documentation links', doc_links, [*pages, 'docs/', *COMMON], quick=True),
        Check('Python scripts', python_scripts, [*scripts, *COMMON], quick=True),
        # the tests of this script: they also look at the lists of the real checks, which are made from the scripts. Its key
        # holds this script too, unlike the others', so it runs again after a change here and not after a change to a page
        Check('Choosing the checks', lambda: run('verify_tests.py'), ['tools/verify_tests.py', *scripts, *sorted(p.relative_to(R).as_posix() for p in (R / 'sim').glob('**/*.js') if not (MADE | L.SKIP) & set(p.relative_to(R).parts)), *COMMON], own=True, code=[run]),
        made('Decryption', decryption, ['tools/decrypt_controller.py']),
        made('Starting memory rebuilds', starting_memory, ['tools/restore_ram.py', 'tools/emulate_tiltback.py']),
        tool('Controller model', 'controller_model.py', starts=4), tool('Battery model', 'bms_model.py'),
        tool('Display model', 'display_model.py'), made('Display from power-on', display_boot, ['tools/boot_display.py']),
        made('Pictures of the display', display_pictures, ['tools/display_screens.py'], starts=5, more=['docs/display/img/']),
        tool('Error numbers', 'error_codes.py'), tool('Texts in the app', 'app_texts.py'),
        tool('Tilt-back', 'emulate_tiltback.py', starts=many(6)), tool('Tilt-back after a fault', 'fault_tiltback.py', starts=many(6)),
        tool('Serial number check', 'check_serial.py', '--test'),
        tool('Phone, controller and battery', 'battery_link.py', starts=6), tool('Starting values of RAM', 'ram_values.py'),
    ]
    # one check for each file of the probe's tests, so that they run side by side and a change calls for those that read it.
    # Those that start many versions at once count as 6
    for p in sorted((R / 'sim/tests').glob('test_*.py')):
        file = p.relative_to(R).as_posix(); module = file[:-3].replace('/', '.')
        all_.append(Check(f'Probe: {p.stem[5:]}', lambda module=module: boot_probe(module), [*reads([file, 'sim/tests/__init__.py']), *COMMON],
                          many(6) if 'multiprocessing' in p.read_text() else 1, about=f'{py} {module}', code=[boot_probe]))
    # This needs a copy of KingSong's app, which is not needed for anything else
    if (R / APP / 'SoftTuner_1.4.173.apk').exists():
        all_.append(tool('Commands in the newer app', 'app_commands.py', more=[f'{APP}/SoftTuner_1.4.173.apk', f'{APP}/manifest.csv']))
    # These need a 1 GB toolchain that nothing else uses
    if (R / '.tools/arm-gnu/bin').exists():
        arm = ' ' + program_about(R / '.tools/arm-gnu/bin/arm-none-eabi-as')
        all_ += [made('Rebuilding', rebuilding, ['tools/disassemble.py', 'tools/build_firmware.py'], about=arm),
                 tool('Rebuilding with moved code', 'test_rebuild.py', '--fresh', starts=4, about=arm)]
    # This needs TLC, which nothing else uses: the models of our own code's state machines (docs/state-machines.md)
    if (R / '.tools/tla/tla2tools.jar').exists():
        all_.append(tool('TLA+ models', 'tla_check.py', starts=4, more=['tla/'], about=' ' + program_about(R / '.tools/tla/tla2tools.jar')))
    # This needs Node.js, which nothing else uses
    if shutil.which('node'): all_ += engine_checks(jobs, py, scripts, data, many)
    return all_


# One check for each test file of the simulator's JavaScript engine (sim/engine/test/), of its 3D view (sim/web/test/) and of
# the Bluetooth bridge (sim/bluetooth/test/).
# Each reads the JavaScript files it imports, the other files of sim/engine/ (and of sim/bluetooth/ for its tests), and the
# firmware, analysis files, pages and page files (index.html, style.css, models) that those scripts name. Those that start Python read the simulator's Python scripts too, and what those name. Those that run every controller version get `jobs` threads,
# and count as 2 when only a few versions run (`many`)
def engine_checks(jobs, py, scripts, data, many=lambda starts: starts):
    node = subprocess.run(['node', '--version'], capture_output=True, text=True).stdout.strip()
    other = lambda folder: [p.relative_to(R).as_posix() for p in (R / folder).glob('**/*') if p.is_file() and p.suffix not in ('.js', '.mjs') and not (MADE | L.SKIP) & set(p.relative_to(R).parts)]
    probe = sorted(L.python_needs(R, [p for p in scripts if p.startswith('sim/') and not p.startswith('sim/tests/')]))
    probe += sorted(data.inputs(probe))
    found, loaded = [], set()
    for folder, prefix in (('sim/engine/test', ''), ('sim/web/test', '3D view, '), ('sim/bluetooth/test', 'Bluetooth, ')):
        for p in sorted((R / folder).glob('*.test.js')):
            file, text = p.relative_to(R).as_posix(), p.read_text()
            scripts_used = L.js_needs(R, [file]); loaded |= scripts_used
            # of sim/engine/ only package.json counts for all: the recorded replies in test/ are read by the tests that name them
            needs = [*scripts_used, *data.inputs(scripts_used), 'sim/engine/package.json', *COMMON]
            # the page, its style sheet and the Bluetooth helper's files are read by the few tests that name them: an edit calls for those
            if any('.venv' in (R / s).read_text() for s in scripts_used): needs += probe
            starts = many(jobs) if re.search(r"import \{[^}]*\beach\b[^}]*\} from '[./a-z]*/versions\.js'", text) else many(6) if 'sim.trace' in text else 1
            found.append(Check(f'Simulator engine: {prefix}{p.name.removesuffix(".test.js")}', lambda file=file: engine(file, jobs), needs, starts, about=f'{py} node {node} {file}', code=[engine]))
    # the files that no test loads, such as the page's own script, get the one check that can be made without a browser
    rest = sorted(q.relative_to(R).as_posix() for q in (R / 'sim').glob('**/*') if q.suffix in ('.js', '.mjs') and q.relative_to(R).as_posix() not in loaded)
    # the helper's own tests are in Swift, which comes with macOS; elsewhere they are left out
    if shutil.which('swiftc') and (R / 'sim/bluetooth/run.sh').exists():
        swift = subprocess.run(['swiftc', '--version'], capture_output=True, text=True).stdout.strip().split('\n')[0]
        found.append(Check('Bluetooth helper', bluetooth_helper, [*other('sim/bluetooth'), *COMMON], 1, about=swift, code=[bluetooth_helper]))
    # the files of the page that no test names, such as a picture, are listed here so that a change to one does not call for every check
    loose = [f for folder in ('sim/web', 'sim/engine', 'sim/bluetooth') for f in other(folder) if not any(L.covers(c.needs, f) for c in found)]
    return [Check('JavaScript that no test loads', lambda: javascript_reads(rest), [*rest, *loose, *COMMON], quick=True), *found]


# Run one check, time it, and turn a crash into a failure. Also gives the key of the files it ran with, read just before it
# starts, or None if one of them changed before it ended: then nobody can say which bytes it ran with. A quick check has no key
def timed(check):
    def state(): return None if check.quick else (L.Hashes(R).key(check.name, check.keyed, check.about), L.written(R, check.keyed))
    try: before = state()
    except OSError: before = None                     # a file went away while it was read
    t = time.time()
    try: bad = check.run()
    except Exception as e: bad = [repr(e)]
    seconds = time.time() - t
    try: same = before is not None and state() == before
    except OSError: same = False
    return bad, seconds, before[0] if same else None


# Run the checks in `todo`, widest and slowest first, never with more than `jobs` processors' worth at once.
# `done(check, problems, seconds, key)` is called as each one ends
def run_checks(todo, jobs, last, done):
    waiting = sorted(todo, key=lambda c: (-L.width(c.starts, jobs), -last(c.name)))
    running = {}
    with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
        while waiting or running:
            used = sum(L.width(c.starts, jobs) for c in running.values())
            for name in L.fitting([(c.name, c.starts) for c in waiting], used, jobs):
                c = next(c for c in waiting if c.name == name); waiting.remove(c)
                running[pool.submit(timed, c)] = c
            for j in concurrent.futures.wait(running, return_when=concurrent.futures.FIRST_COMPLETED).done:
                done(running.pop(j), *j.result())


# The folder for the lock and the remembered passes: git's own folder, which all of this project's worktrees share and
# which is never committed. If git cannot say where it is, a folder in the computer's temporary folder
def shared():
    r = subprocess.run(['git', 'rev-parse', '--git-common-dir'], cwd=R, capture_output=True, text=True)
    return (R / r.stdout.strip()).resolve() if r.returncode == 0 else pathlib.Path(tempfile.gettempdir()) / 'kingsong-verify'


# The checks to run for the command's words: (the chosen checks, a line that says why). `base` is the commit that --changed
# compares with
def choose(all_, args, base=None):
    by = {c.name: c for c in all_}
    if args.names:
        chosen = [c for c in all_ if any(w.lower() in c.name.lower() for w in args.names)]
        missing = [w for w in args.names if not any(w.lower() in n.lower() for n in by)]
        if missing: sys.exit(f'No check has "{missing[0]}" in its name. The names: ' + ', '.join(by))
        return chosen, f'{len(chosen)} of {len(all_)} checks, chosen by name'
    if not args.changed: return all_, f'All {len(all_)} checks'
    if base is None:
        return all_, (f'No commit in this history of {args.since} is known to have passed, so there is nothing to compare with (--since COMMIT names one): '
                      if L.left(R, args.since) else f'Git cannot tell what changed since {args.since}: ') + f'all {len(all_)} checks'
    paths, since = L.changed(R, base=base), args.since if L.left(R, args.since) == base else f'{base[:7]}, the last commit that passed'
    if paths is None: return all_, f'Git cannot tell what changed since {since}: all {len(all_)} checks'
    names, unknown = L.select({c.name: c.needs for c in all_}, paths)
    unknown = [p for p in unknown if not L.covers(UNREAD, p)]
    if unknown:
        return all_, f'No check knows what {unknown[0]}{f" and {len(unknown) - 1} more" if len(unknown) > 1 else ""} affects: all {len(all_)} checks'
    chosen = [c for c in all_ if c.quick or c.name in names]
    return chosen, f'{len(paths)} files differ from {since}: the quick checks and {sum(not c.quick for c in chosen)} of the other {sum(not c.quick for c in all_)}'


# Seconds as a short text
def took(seconds):
    return f'{seconds:.0f} s' if seconds < 120 else f'{seconds / 60:.1f} min'


def main():
    """Read the command, choose the checks, leave out those that passed before with the same files, and run the rest."""
    a = argparse.ArgumentParser(usage='verify.py [--changed [--since BRANCH]] [--full] [--all-versions] [--list] [--jobs N] [--no-cache] [--no-wait] [NAME ...]',
                                description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('names', nargs='*', metavar='NAME'); a.add_argument('--changed', action='store_true'); a.add_argument('--since', default='main')
    a.add_argument('--full', action='store_true'); a.add_argument('--list', action='store_true'); a.add_argument('--jobs', type=int)
    a.add_argument('--no-cache', action='store_true'); a.add_argument('--no-wait', action='store_true'); a.add_argument('--all-versions', action='store_true')
    args = a.parse_args()
    if args.full and (args.names or args.changed): a.error('--full runs everything: give it without names and without --changed')
    jobs = L.limit(args.jobs, os.environ, os.cpu_count() or 2)
    # the tests read this setting, and run the newest version of each program without it
    if args.full or args.all_versions: os.environ['KS_VERSIONS'] = 'all'
    versions = os.environ.get('KS_VERSIONS') or 'newest'
    global LIMIT; LIMIT = 1800 if versions == 'all' else 300
    folder = pathlib.Path(os.environ.get('KS_VERIFY_CACHE') or shared() / 'verify-cache')
    passes, checked = L.Passes(folder), L.Checked(folder / 'checked')

    # look at the files as they are now: which checks there are, which are chosen and why, and which of those passed before with the same files
    def plan():
        commit, base = L.clean_commit(R), L.starting_point(R, args.since, checked) if args.changed else None
        all_ = checks(jobs, versions); chosen, why = choose(all_, args, base); hashes = L.Hashes(R)
        kept = {} if args.no_cache else {c.name: r for c in chosen if not c.quick and (r := passes.passed(c.name, hashes.key(c.name, c.keyed, c.about)) or c.wider and passes.passed(c.name, hashes.key(c.name, c.keyed, c.wider)))}
        return commit, base, all_, chosen, why, kept, [c for c in chosen if c.name not in kept]
    commit, base, all_, chosen, why, kept, todo = plan()
    which = 'Every version of each program' if versions == 'all' else f'The {"newest version" if versions == "newest" else f"versions {versions}"} of each program only (--full or --all-versions: every one)'

    if args.list:
        for c in all_:
            state = 'not chosen' if c not in chosen else 'quick: always runs' if c.quick else f'passed {kept[c.name]["when"]} with the same files' if c.name in kept else 'to run'
            print(f'{c.name:46}{"" if c.quick else f"{L.width(c.starts, jobs)} at once":>10}{took(passes.seconds(c.name)) if passes.seconds(c.name) else "":>9}  {state}')
        print(f'\n{why}. {len(todo)} to run, at most {jobs} processors busy. {which}.')
        return 0

    # a full run, and any run with a check that starts several processes, waits for its turn on this computer
    # a run in the main folder, where git's own folder is, goes ahead of the worktrees' runs that wait: merges wait for it
    heavy, lock = [c for c in todo if not c.quick], None
    if heavy and (not (args.names or args.changed) or any(c.starts > 1 for c in heavy)):
        shared().mkdir(parents=True, exist_ok=True); lock = L.Lock(shared() / 'verify.lock', R, first=(R / '.git').is_dir())
        if not lock.take(wait=False):
            if args.no_wait: lock.release(); print(f'{lock.describe()}. Not waiting, as --no-wait was given: nothing was checked.'); return 2
            waited = time.time()
            lock.take(say=lambda line: print(f'{line}. Waiting for it to end; --no-wait stops here instead.', flush=True))
            print(f'Waited {took(time.time() - waited)}.', flush=True)
            # the files may have changed meanwhile, and the run before this one may have passed the same checks
            try: commit, base, all_, chosen, why, kept, todo = plan()
            except BaseException: lock.release(); raise

    load, started, failed, times, unsteady = os.getloadavg()[0], time.time(), [], [], []
    print(f'{why}. {len(todo)} to run, {len(kept)} passed before with the same files. At most {jobs} processors busy; load {load:.0f}. {which}.', flush=True)
    # print one finished check, and remember a pass
    def done(c, bad, seconds, key):
        times.append((seconds, c.name))
        print(f'{"FAILED" if bad else "ok":7}{c.name} ({seconds:.0f} s)', flush=True)
        for b in bad[:10]: print('         ', b)
        if len(bad) > 10: print(f'          and {len(bad) - 10} more')
        if bad: failed.append(c.name)
        elif key: passes.record(c.name, key, seconds)
        elif not c.quick: unsteady.append(c.name); print('          a file it reads changed while it ran: this pass is not remembered')
    try: run_checks(todo, jobs, passes.seconds, done)
    finally:
        if lock: lock.release()
    # This commit is now known to pass, if the files were its own all along and everything that differs from an earlier such
    # commit was checked. The first one comes from a run of every check, or from a commit the user names with --since
    whole = len(chosen) == len(all_)
    vouched = base and (base in checked.all() or not checked.all() and args.since != 'main')
    if commit and not failed and not unsteady and not args.names and (whole or args.changed and vouched) and L.clean_commit(R) == commit: checked.add(commit)

    slow = sorted((t for t in times if t[0] >= 1), reverse=True)
    if slow:
        print(f'\nTime in each check, slowest first (load at the start {load:.0f}, at the end {os.getloadavg()[0]:.0f}):')
        for seconds, name in slow: print(f'{took(seconds):>9}  {name}')
    names = {c.name for c in all_}
    if failed: print(f'\n{len(failed)} of {len(chosen)} checks failed, in {took(time.time() - started)}. If firmware is missing, see "Setup" in docs/tools.md.')
    else: print(f'\n{f"All {len(chosen)} checks" if len(chosen) > 1 else "The check"} passed, in {took(time.time() - started)}' + (f': {len(todo)} run now, {len(kept)} passed before with the same files (--no-cache runs those again)' if kept else ''))
    if len(chosen) < len(all_): print(f'{len(all_) - len(chosen)} checks were not chosen. Everything, with every version: --full.')
    if not any(n.startswith('Simulator engine') for n in names): print('The simulator engine was skipped: Node.js is not installed')
    if 'Rebuilding' not in names: print('Rebuilding was skipped: the Arm toolchain is not in .tools/arm-gnu')
    if 'TLA+ models' not in names: print('The TLA+ models were skipped: tla2tools.jar is not in .tools/tla')
    return 1 if failed else 0


if __name__ == '__main__': sys.exit(main())
