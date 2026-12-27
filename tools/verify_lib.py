"""The parts of verify.py that decide what to run. Not a check itself: verify_tests.py tests it.

- which files a check needs: a script, every script it imports or names (python_needs, js_needs), and the other files those
  name (named, Named); what a list of them stands for (expand, covers)
- which checks a change calls for (changed, starting_point, Checked, select)
- when an earlier pass may be used again: a key made from the bytes of everything the check needs (Hashes, source_mark, Passes)
- how many checks run at once (limit, width, fitting)
- the lock that keeps two heavy runs on one computer apart (Lock)

Paths are given from the top of the project, with '/'. A path that ends in '/' means every file in that folder, and a '*' in a path stands for any part of one name.
"""
import ast, fcntl, functools, hashlib, inspect, json, os, pathlib, re, subprocess, textwrap, time

SKIP = {'__pycache__', '.DS_Store'}


# The names a Python file imports, as written: 'b', 'sim.probe', and for "from sim import frames" also 'sim.frames'
@functools.lru_cache(maxsize=None)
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
    return frozenset(names)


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
# './' or '../', which covers imports, worker threads and modules loaded by address, or by the name of a file next to it
def js_needs(root, entries):
    root, found, todo = pathlib.Path(root), set(), list(entries)
    while todo:
        name = todo.pop()
        if name in found or not (root / name).is_file(): continue
        found.add(name)
        for other in re.findall(r'''['"](\.{1,2}/[^'"]+\.m?js|[\w.-]+\.m?js)['"]''', (root / name).read_text(errors='replace')):
            p = ((root / name).parent / other).resolve()
            if p.is_file() and p.is_relative_to(root): todo.append(p.relative_to(root).as_posix())
    return found


# A path as Python code builds it: 'a/b' for R / 'a' / 'b', with '*' for each part that is only known when it runs.
# None if the expression is not a text or a path
def built(node):
    if isinstance(node, ast.Constant): return node.value if isinstance(node.value, str) else None
    if isinstance(node, ast.JoinedStr): return ''.join(v.value if isinstance(v, ast.Constant) else '*' for v in node.values)
    if isinstance(node, ast.BinOp) and isinstance(node.op, ast.Div):
        left, right = built(node.left), built(node.right)
        return f'{left}/{right or "*"}' if left else right
    return None


# The texts in a script that may be paths: what stands between quotes and has no spaces, so not a sentence that mentions a
# file, nor a comment. '*' stands for a part that is only known when it runs, as in `docs/${part}/x.md`
@functools.lru_cache(maxsize=None)
def named(suffix, text):
    if suffix == '.py':
        try: found = {b for n in ast.walk(ast.parse(text)) if (b := built(n))}
        except SyntaxError: found = set(re.findall(r'''(?<=['"])[^\s'"]+(?=['"])''', text))
    else:
        lines = [l for l in text.split('\n') if not l.lstrip().startswith(('//', '*', '/*'))]
        found = set(re.findall(r'''(?<=['"`])[^\s'"`]+(?=['"`])''', re.sub(r'\$\{[^{}]*\}', '*', '\n'.join(lines))))
    return frozenset(w for f in found if re.fullmatch(r'[\w.+*/-]+', f) and (w := f.lstrip('/')))


# Finds the files, other than scripts, that scripts name: the ones they read. `data` are the folders with many files that
# scripts read by names made up as they run: such a folder counts as a whole if a script names it. In the folders of `sorts`,
# {folder: how deep its files are}, only the files count whose own names a script gives, such as every ram.bin in analysis/.
# Folders named in `skip` hold what is made on each computer: nothing in them counts
class Named:
    def __init__(self, root, data=(), sorts=None, skip=()):
        self.skip = set(skip); self.root, self.data, self.sorts, self.places = pathlib.Path(root).resolve(), data, sorts or {}, {}
        self.known = {s: {f.rsplit('/', 1)[-1] for f in expand(self.root, [s + '/'])} for s in self.sorts}

    # Where a word leads, from the top of the project and from the script's own folder: paths from the top, with their kind
    def find(self, folder, word):
        if (folder, word) in self.places: return self.places[folder, word]
        found = set()
        for base in ('', folder):
            p = re.sub(r'\*+', '*', os.path.normpath(os.path.join(base, word)))
            if p.startswith(('.', '/')) or self.skip & set(p.split('/')): continue             # outside the project, or a program in .venv/ or .tools/
            fixed = p.split('*')[0]; fixed = p if fixed == p else fixed.rpartition('/')[0]      # the folder before a '*'
            top = p.split('/')[0]
            if '*' not in p and (self.root / p).is_file(): found.add(('file', p))
            elif (top in self.data or top in self.sorts) and (self.root / fixed).is_dir(): found.add(('folder', fixed))
            elif p.endswith('/*') and '*' not in p[:-1] and (self.root / fixed).is_dir(): found.add(('from', fixed))
            elif '*' in p and fixed and re.search(r'/.*\.\w+$', word) and (self.root / fixed).is_dir(): found.add(('file', p))
        if re.fullmatch(r'(\.\./)+\*', word) and os.path.normpath(os.path.join(folder, word)) == '*': found.add(('from', ''))
        self.places[folder, word] = found
        return found

    # The inputs that these scripts name, and that the functions in `code` do (as text from a script in tools/)
    def inputs(self, scripts, code=()):
        texts = [(str(pathlib.PurePosixPath(s).parent), named(pathlib.PurePosixPath(s).suffix, (self.root / s).read_text(errors='replace')))
                 for s in scripts if (self.root / s).is_file()] + [('tools', named('.py', source(f))) for f in code]
        words = {w for _, ws in texts for w in ws}; ends = {w.rsplit('/', 1)[-1] for w in words}; found = set()
        for folder, ws in texts:
            for kind, p in {hit for w in ws for hit in self.find(folder, w)}:
                top = p.split('/')[0]
                if kind == 'file': found.add(p)
                elif kind == 'from': found |= {f for w in words if '*' not in w and (self.root / (f := os.path.normpath(os.path.join(p, w)))).is_file() and not f.startswith('..') and not self.skip & set(f.split('/'))}
                elif top in self.data: found.add(p + '/')
                else:
                    names = ends & self.known[top]        # none: which files it reads is not known, so all of them count
                    found |= {p + '/*' * (self.sorts[top] - p.count('/') - 1) + '/' + n for n in names} if names else {p + '/'}
        return {f for f in found if pathlib.PurePosixPath(f).suffix not in ('.py', '.js', '.mjs')}


# The files that a list of inputs stands for now, in order. Links are followed; a file that is not there is left out
def expand(root, inputs):
    root, files = pathlib.Path(root), set()
    for name in inputs:
        if '*' in name:
            files |= {p.relative_to(root).as_posix() for p in root.glob(name) if p.is_file()}; continue
        if not name.endswith('/'):
            if (root / name).is_file(): files.add(name)
            continue
        for folder, folders, names in os.walk(root / name, followlinks=True):
            folders[:] = [f for f in folders if f not in SKIP]
            files |= {(pathlib.Path(folder) / n).relative_to(root).as_posix() for n in names if n not in SKIP}
    return sorted(files)


# Whether a path is one of the inputs, or is in a folder that is
def covers(inputs, path):
    return any(path.startswith(i) if i.endswith('/') else path == i or '*' in i and re.fullmatch(re.escape(i).replace(r'\*', '[^/]*'), path) for i in inputs)


# The checks that a list of changed files calls for, given each check's inputs as {name: inputs}. Also returns the changed
# files that are an input of no check: the caller cannot tell what they affect, and should run everything
def select(inputs, paths):
    names, unknown = set(), []
    for path in paths:
        hit = {name for name, needs in inputs.items() if covers(needs, path)}
        names |= hit
        if not hit: unknown.append(path)
    return names, unknown


# What a git command prints, or None if it fails
def git(root, *args):
    r = subprocess.run(['git', *args], cwd=root, capture_output=True, text=True)
    return r.stdout if r.returncode == 0 else None


# The commit where this branch left `since`, or None if git cannot tell, for example when there is no such branch
def left(root, since='main'):
    base = git(root, 'merge-base', 'HEAD', since)
    return base and base.strip()


# The files that differ from the commit `base`, or from the point where this branch left `since`: committed, changed and
# not committed, deleted, and new files that git does not ignore. None if git cannot tell
def changed(root, since='main', base=None):
    base = base or left(root, since)
    if base is None: return None
    differ, new = git(root, 'diff', '--name-only', '-z', base), git(root, 'ls-files', '-z', '--others', '--exclude-standard')
    if differ is None or new is None: return None
    return sorted({p for p in (differ + new).split('\0') if p})


# The commits whose files passed every check that was called for: an empty file for each, named by the commit, in a folder
# that all worktrees share. On main, `--changed` compares with the last of them
class Checked:
    def __init__(self, folder):
        self.folder = pathlib.Path(folder)

    # All of them
    def all(self):
        return {f.name for f in self.folder.iterdir()} if self.folder.is_dir() else set()

    def add(self, commit):
        self.folder.mkdir(parents=True, exist_ok=True); (self.folder / commit).touch()

    # The newest one in the history of the commit that is checked out, or None. Commits come before those they were made from
    def last(self, root):
        marked = self.all()
        return next((c for c in (git(root, 'rev-list', '--topo-order', 'HEAD') or '').split() if c in marked), None) if marked else None


# The commit that `--changed` compares with, None if there is none to trust. On a branch: where it left `since`. On `since`
# itself that would be the commit that is checked out, and what was just committed would not be seen: there it is the last
# commit that is known to have passed
def starting_point(root, since, checked):
    on = (git(root, 'symbolic-ref', '--short', '-q', 'HEAD') or '').strip()
    return checked.last(root) if on == since else left(root, since)


# The commit that is checked out if the files are exactly that commit's, else None
def clean_commit(root):
    status, head = git(root, 'status', '--porcelain'), git(root, 'rev-parse', 'HEAD')
    return head.strip() if status == '' and head else None


# Reads each file once and makes keys from what it read
class Hashes:
    def __init__(self, root):
        self.root, self.seen, self.folders = pathlib.Path(root), {}, {}

    # The SHA-256 of one file
    def of(self, name):
        if name not in self.seen: self.seen[name] = hashlib.sha256((self.root / name).read_bytes()).hexdigest()
        return self.seen[name]

    # The files that a list of inputs stands for, looking into each folder once
    def files(self, inputs):
        for i in inputs:
            if i not in self.folders: self.folders[i] = expand(self.root, [i])
        return sorted({f for i in inputs for f in self.folders[i]})

    # A key for one check: it changes when the check's name, the programs it runs with (`about`), the list of files its
    # inputs stand for, or any byte in one of them changes
    def key(self, name, inputs, about=''):
        h = hashlib.sha256(json.dumps([name, about]).encode())
        for f in self.files(inputs): h.update(json.dumps([f, self.of(f)]).encode())
        return h.hexdigest()


# When the files a check reads were last written. With the key it shows a file that changed and was changed back
def written(root, inputs):
    return [(f, os.stat(pathlib.Path(root) / f).st_mtime_ns) for f in expand(root, inputs)]


# The text of a function, as it was when it was first asked for: the script's file may be edited while this run goes on
@functools.lru_cache(maxsize=None)
def source(function):
    return textwrap.dedent(inspect.getsource(function))


# The text of some functions as one short mark. It is part of a check's key, so that a change to the function that runs
# a check makes the check run again, while a change elsewhere in the same script does not
def source_mark(functions):
    return hashlib.sha256(json.dumps([source(f) for f in functions]).encode()).hexdigest()[:16]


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

    # Say that this run goes first, until it has the lock or gives up: with a shared lock on a second file, which two such runs
    # can both have. The system drops it if the run ends, so a run that is killed holds nobody back. Another run has that
    # file only for the moment of its own try, so this waits no longer than that
    def announce(self):
        if self.mark: return
        f = open(self.ahead, 'a+'); fcntl.flock(f, fcntl.LOCK_SH); self.mark = f

    # Try once: true if the lock is now ours. A run that goes first says so before it tries. Any other tries only while it has
    # the second file for itself: so not while a first one waits, and none can come in between its look and its try
    def attempt(self):
        if self.first: self.announce(); return self.grab()
        with open(self.ahead, 'a+') as f:
            try: fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB)
            except OSError: return False
            return self.grab()

    # Take the lock itself, if it is free, and write down who has it
    def grab(self):
        f = open(self.path, 'a+')
        try: fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError: f.close(); return False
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
            if not wait: return False                # a run that goes first keeps its place, until release()
            who = self.holder()
            if who and who['pid'] != told: told = who['pid']; say(self.describe(who))
            time.sleep(every)
        return True

    # A line about the holder, for the one who waits
    def describe(self, who=None):
        who = who or self.holder()
        if not who: return 'Another verify run holds the lock'
        return f'Another verify run holds the lock: process {who["pid"]} in {who["where"]}, started at {time.strftime("%H:%M:%S", time.localtime(who["started"]))}'

    # Give the lock back, or the place ahead of the others
    def release(self):
        if self.mark: self.mark.close(); self.mark = None
        if self.file: self.file.close(); self.file = None
