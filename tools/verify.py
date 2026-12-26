"""Check the whole project: files, documentation links, and every result that can be re-run. Takes about two minutes.

Usage: .venv/bin/python tools/verify.py
Works offline and changes nothing in the project. Exits with 1 if any check fails.
Setup, including how to get the firmware, is in docs/tools.md.
"""
import concurrent.futures, csv, filecmp, hashlib, importlib.metadata, pathlib, re, shutil, subprocess, sys, tempfile, time

R = pathlib.Path(__file__).resolve().parent.parent
PARTS = ('controller', 'bms', 'display')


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
    pages, bad = [R / 'README.md', R / 'AGENTS.md', *(R / 'docs').glob('**/*.md')], []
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


# Run one of the tools; it passes if it exits with 0
def run(script, *args):
    r = subprocess.run([sys.executable, str(R / 'tools' / script), *args], capture_output=True, text=True)
    return [] if r.returncode == 0 else (r.stdout + r.stderr).strip().split('\n')[-6:]


def boot_probe():
    """The probe's own tests pass, and all 20 controller programs start in it as docs/controller/reference.md says."""
    r = subprocess.run([sys.executable, '-m', 'unittest', 'discover', '-s', 'sim/tests', '-t', '.'], capture_output=True, text=True, cwd=R)
    return [] if r.returncode == 0 else r.stderr.strip().split('\n')[-12:]


def engine():
    """The tests of the simulator's JavaScript engine and of its 3D view pass. Three test files at a time: several start a thread for each processor."""
    r = subprocess.run(['node', '--test', '--test-concurrency=3', 'sim/engine/test/', 'sim/web/test/'], capture_output=True, text=True, cwd=R)
    return [] if r.returncode == 0 else [l for l in r.stdout.split('\n') if l.startswith(('✖', 'not ok'))][:12] or r.stderr.strip().split('\n')[-6:]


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


CHECKS = {
    'Python packages': python_packages, 'Firmware files': firmware_files, 'App files': app_files, 'Decryption': decryption,
    'Starting memory rebuilds': starting_memory, 'Documentation links': doc_links,
    'Controller model': lambda: run('controller_model.py'), 'Battery model': lambda: run('bms_model.py'),
    'Display model': lambda: run('display_model.py'), 'Display from power-on': display_boot,
    'Pictures of the display': display_pictures, 'Error numbers': lambda: run('error_codes.py'), 'Texts in the app': lambda: run('app_texts.py'), 'Tilt-back, 20 versions': lambda: run('emulate_tiltback.py'),
    'Serial number check': lambda: run('check_serial.py', '--test'), 'Phone, controller and battery': lambda: run('battery_link.py'),
    'Starting values of RAM': lambda: run('ram_values.py'), 'Controller from power-on, 20 versions': boot_probe,
}


# This needs a copy of KingSong's app, which is not needed for anything else
if (R / 'app/SoftTuner_1.4.173.apk').exists(): CHECKS['Commands in the newer app'] = lambda: run('app_commands.py')


# This needs Node.js, which nothing else uses
if shutil.which('node'): CHECKS['Simulator engine'] = engine


# These need a 1 GB toolchain that nothing else uses
if (R / '.tools/arm-gnu/bin').exists():
    CHECKS |= {'Rebuilding': rebuilding, 'Rebuilding with moved code': lambda: run('test_rebuild.py', '--fresh')}


# Time one check and turn a crash into a failure
def timed(check):
    t = time.time()
    try: bad = check()
    except Exception as e: bad = [repr(e)]
    return bad, time.time() - t


if __name__ == '__main__':
    failed = 0
    with concurrent.futures.ThreadPoolExecutor(5) as pool:
        jobs = {pool.submit(timed, c): n for n, c in CHECKS.items()}
        for j in concurrent.futures.as_completed(jobs):
            bad, took = j.result(); failed += bool(bad)
            print(f'{"FAILED" if bad else "ok":7}{jobs[j]} ({took:.0f} s)', flush=True)
            for b in bad[:10]: print('         ', b)
            if len(bad) > 10: print(f'          and {len(bad) - 10} more')
    if failed: print(f'\n{failed} of {len(CHECKS)} checks failed. If firmware is missing, see "Setup" in docs/tools.md.')
    else: print(f'\nAll {len(CHECKS)} checks passed')
    if 'Simulator engine' not in CHECKS: print('The simulator engine was skipped: Node.js is not installed')
    if 'Rebuilding' not in CHECKS: print('Rebuilding was skipped: the Arm toolchain is not in .tools/arm-gnu')
    sys.exit(1 if failed else 0)
