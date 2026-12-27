"""The parts of verify.py that decide what to run. Not a check itself: verify_tests.py tests it.

- which files a check needs: a script and every script it imports or names (python_needs, js_needs, expand, covers)
- which checks a change calls for (changed, select)
- when an earlier pass may be used again: a key made from the bytes of everything the check needs (Hashes, source_mark, Passes)
- how many checks run at once (limit, width, fitting)
- the lock that keeps two heavy runs on one computer apart (Lock)

Paths are given from the top of the project, with '/'. A path that ends in '/' means every file in that folder.
"""
import ast, fcntl, hashlib, inspect, json, os, pathlib, re, subprocess, time

SKIP = {'__pycache__', '.DS_Store'}


# The names a Python file imports, as written: 'b', 'sim.probe', and for "from sim import frames" also 'sim.frames'
def imported(text):
    names = set()
    try:
        for node in ast.walk(ast.parse(text)):
            if isinstance(node, ast.Import): names |= {a.name for a in node.names}
            elif isinstance(node, ast.ImportFrom) and node.module:
                names |= {node.module} | {f'{node.module}.{a.name}' for a in node.names}
    except SyntaxError:                               # read the import lines as text instead
        for module, what, plain in re.findall(r'^\s*(?:from\s+([\w.]+)\s+import\s+(.+)|import\s+(.+))$', text, re.M):
            listed = [w.split(' as ')[0].strip(' ()') for w in (what or plain).split('#')[0].split(',')]
            names |= {module} | {f'{module}.{w}' for w in listed} if module else set(listed)
    return names


# Every Python file that the files in `entries` need: themselves, what they import, and any script they name in a string
# (such as one they start as a program), and so on through those. Scripts are looked for next to the file, in tools/ and
# from the top of the project, which are the places this project's scripts import from
def python_needs(root, entries):
    root, found, todo = pathlib.Path(root), set(), list(entries)
    while todo:
        name = todo.pop()
        if name in found or not (root / name).is_file(): continue
        found.add(name)
        text, bases = (root / name).read_text(errors='replace'), [(root / name).parent, root / 'tools', root]
        wanted = set(re.findall(r'[\w./-]+\.py\b', text))
        for module in imported(text):
            parts = module.split('.')
            for n in range(1, len(parts) + 1):        # a module, and the folders it is in
                wanted |= {'/'.join(parts[:n]) + '.py', '/'.join(parts[:n]) + '/__init__.py'}
        for w in wanted:
            for base in bases:
                p = (base / w).resolve()
                if p.is_file() and p.is_relative_to(root): todo.append(p.relative_to(root).as_posix())
    return found


# Every JavaScript file that the files in `entries` need: themselves and each file they name by a path that starts with
# './' or '../', which covers imports, worker threads and modules loaded by address
def js_needs(root, entries):
    root, found, todo = pathlib.Path(root), set(), list(entries)
    while todo:
        name = todo.pop()
        if name in found or not (root / name).is_file(): continue
        found.add(name)
        for other in re.findall(r'''['"](\.{1,2}/[^'"]+\.m?js)['"]''', (root / name).read_text(errors='replace')):
            p = ((root / name).parent / other).resolve()
            if p.is_file() and p.is_relative_to(root): todo.append(p.relative_to(root).as_posix())
    return found


# The files that a list of inputs stands for now, in order. Links are followed; a file that is not there is left out
def expand(root, inputs):
    root, files = pathlib.Path(root), set()
    for name in inputs:
        if not name.endswith('/'):
            if (root / name).is_file(): files.add(name)
            continue
        for folder, folders, names in os.walk(root / name, followlinks=True):
            folders[:] = [f for f in folders if f not in SKIP]
            files |= {(pathlib.Path(folder) / n).relative_to(root).as_posix() for n in names if n not in SKIP}
    return sorted(files)


# Whether a path is one of the inputs, or is in a folder that is
def covers(inputs, path):
    return any(path.startswith(i) if i.endswith('/') else path == i for i in inputs)


# The checks that a list of changed files calls for, given each check's inputs as {name: inputs}. Also returns the changed
# files that are an input of no check: the caller cannot tell what they affect, and should run everything
def select(inputs, paths):
    names, unknown = set(), []
    for path in paths:
        hit = {name for name, needs in inputs.items() if covers(needs, path)}
        names |= hit
        if not hit: unknown.append(path)
    return names, unknown


# The files that differ from the point where this branch left `since`: committed, changed and not committed, deleted,
# and new files that git does not ignore. None if git cannot tell, for example when there is no such branch
def changed(root, since='main'):
    def git(*args):
        r = subprocess.run(['git', *args], cwd=root, capture_output=True, text=True)
        return r.stdout if r.returncode == 0 else None
    base = git('merge-base', 'HEAD', since)
    if base is None: return None
    differ, new = git('diff', '--name-only', '-z', base.strip()), git('ls-files', '-z', '--others', '--exclude-standard')
    if differ is None or new is None: return None
    return sorted({p for p in (differ + new).split('\0') if p})


# Reads each file once and makes keys from what it read
class Hashes:
    def __init__(self, root):
        self.root, self.seen = pathlib.Path(root), {}

    # The SHA-256 of one file
    def of(self, name):
        if name not in self.seen: self.seen[name] = hashlib.sha256((self.root / name).read_bytes()).hexdigest()
        return self.seen[name]

    # A key for one check: it changes when the check's name, the programs it runs with (`about`), the list of files its
    # inputs stand for, or any byte in one of them changes
    def key(self, name, inputs, about=''):
        h = hashlib.sha256(json.dumps([name, about]).encode())
        for f in expand(self.root, inputs): h.update(json.dumps([f, self.of(f)]).encode())
        return h.hexdigest()


# The text of some functions as one short mark. It is part of a check's key, so that a change to the function that runs
# a check makes the check run again, while a change elsewhere in the same script does not
def source_mark(functions):
    return hashlib.sha256(json.dumps([inspect.getsource(f) for f in functions]).encode()).hexdigest()[:16]


# The checks that passed, each with the key it passed with: one small file for each check, in a folder that git does not
# track. Runs in different worktrees may share the folder: a key is made from the bytes of files, not from where they are
class Passes:
    def __init__(self, folder):
        self.folder = pathlib.Path(folder)

    # The file for one check, named by a hash of the check's name, which may hold any characters
    def file(self, name):
        return self.folder / (hashlib.sha256(name.encode()).hexdigest()[:20] + '.json')

    # What is remembered of a check: {'name', 'key', 'seconds', 'when'}, or None if nothing, or if the file is damaged
    def read(self, name):
        try: r = json.loads(self.file(name).read_text())
        except (OSError, ValueError): return None
        return r if isinstance(r, dict) and r.get('name') == name else None

    # The record of the pass with this key, or None
    def passed(self, name, key):
        r = self.read(name)
        return r if r and r.get('key') == key else None

    # How long the check took when it last passed [s], 0 if it never did
    def seconds(self, name):
        return (self.read(name) or {}).get('seconds', 0)

    # Remember a pass. The file is written whole and then moved into place, so that a run that is stopped cannot leave half of it
    def record(self, name, key, seconds):
        self.folder.mkdir(parents=True, exist_ok=True)
        part = self.file(name).with_suffix(f'.{os.getpid()}.part')
        part.write_text(json.dumps({'name': name, 'key': key, 'seconds': round(seconds, 1), 'when': time.strftime('%Y-%m-%d %H:%M')}))
        os.replace(part, self.file(name))


# How many processors a run may keep busy: the option, else the KS_VERIFY_JOBS setting, else four fifths of them. At least 1
def limit(option, settings, processors):
    if option is None: option = settings.get('KS_VERIFY_JOBS') or processors * 4 // 5
    return max(1, int(option))


# The room a check takes while it runs: the processes or threads it starts, but no more than the limit
def width(wants, jobs):
    return max(1, min(wants, jobs))


# The checks to start now: `waiting` is [(name, processes it starts)] in the order wanted, `used` the room taken by those
# that are running. Each one that still fits is started, so a wide check waits until enough of the others have ended
def fitting(waiting, used, jobs):
    start = []
    for name, wants in waiting:
        if used + width(wants, jobs) <= jobs: start.append(name); used += width(wants, jobs)
    return start


# One lock for the whole computer, as a file that all worktrees share. The system drops the lock when the process that
# holds it ends, however it ends, so a run that is killed cannot leave it locked. The file's text says who holds it
class Lock:
    # `first` marks a run that goes ahead of the others that wait: the one on the main folder, which merges wait for
    def __init__(self, path, where='', first=False):
        self.path, self.where, self.file, self.first, self.mark = pathlib.Path(path), str(where), None, first, None
        self.ahead = self.path.with_name(self.path.name + '.first')

    # Whether a run that goes first is waiting. It holds a lock on a second file while it waits, which the system drops
    # if that run ends, so a run that is killed holds nobody back
    def passed_over(self):
        if self.first: return False
        try: f = open(self.ahead, 'a+')
        except OSError: return False
        try: fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB); return False
        except OSError: return True
        finally: f.close()

    # Say that this run goes first, for as long as it waits. If another such run already says so, the two take their chance
    def announce(self):
        if not self.first or self.mark: return
        f = open(self.ahead, 'a+')
        try: fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB); self.mark = f
        except OSError: f.close()

    # Try once: true if the lock is now ours
    def attempt(self):
        if self.passed_over(): return False
        f = open(self.path, 'a+')
        try: fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError: f.close(); self.announce(); return False
        f.seek(0); f.truncate(); f.write(json.dumps({'pid': os.getpid(), 'where': self.where, 'started': time.time()})); f.flush()
        self.file = f
        if self.mark: self.mark.close(); self.mark = None
        return True

    # Who wrote the file last: {'pid', 'where', 'started'}, or None if that cannot be read
    def holder(self):
        try: who = json.loads(self.path.read_text())
        except (OSError, ValueError): return None
        return who if isinstance(who, dict) and {'pid', 'where', 'started'} <= set(who) else None

    # Take the lock. If another process holds it: return false at once, or with `wait` say who holds it and try again
    # every `every` seconds until it is free
    def take(self, wait=True, say=print, every=1.0):
        told = None
        while not self.attempt():
            if not wait:
                if self.mark: self.mark.close(); self.mark = None
                return False
            who = self.holder()
            if who and who['pid'] != told: told = who['pid']; say(self.describe(who))
            time.sleep(every)
        return True

    # A line about the holder, for the one who waits
    def describe(self, who=None):
        who = who or self.holder()
        if not who: return 'Another verify run holds the lock'
        return f'Another verify run holds the lock: process {who["pid"]} in {who["where"]}, started at {time.strftime("%H:%M:%S", time.localtime(who["started"]))}'

    # Give the lock back
    def release(self):
        if self.file: self.file.close(); self.file = None
