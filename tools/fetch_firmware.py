"""Download the firmware files listed in firmware/<part>/manifest.csv from KingSong's server and check them.

Usage: python3 tools/fetch_firmware.py [--check | --new [--add]] [--to DIR] [controller] [bms] [display]
Default: all three parts, into firmware/. Files that are already there and correct are skipped.
--check   only compare the files on disk with the manifests; download nothing
--new     ask KingSong's server which S16 Pro versions exist, and show those that are not in the manifests
--add     with --new: also download them to firmware/ and add them to the manifests
--to DIR  use DIR/<part>/ instead of firmware/<part>/
A file is saved only if its SHA-256 matches the manifest. An existing file that does not match is reported, never replaced.
Exits with 1 if anything is missing or wrong. New versions are not an error.
The requests are those of KingSong's SoftTuner app in its visitor mode: see docs/tools.md.
"""
import argparse, csv, hashlib, json, os, pathlib, re, sys, time, urllib.parse, urllib.request

ROOT = pathlib.Path(__file__).resolve().parent.parent / 'firmware'
PARTS = ['controller', 'bms', 'display']
API = 'https://www.kingsong.site/index.php/api/'
VISITOR = '5f55e6639dda1'                             # fixed ID the app uses for everyone who does not log in
OTHER_MODEL = {'KS-S16PMT', 'KS-S14DISdb'}            # listed with the S16 Pro's files, but appear to be for other wheels


# Get one file, only from KingSong's server over HTTPS
def download(url):
    p = urllib.parse.urlparse(url)
    if (p.scheme, p.hostname) != ('https', 'www.kingsong.site'): raise ValueError(f'unexpected address {url}')
    u = urllib.parse.quote(url, safe=':/$+%')
    r = urllib.request.Request(u, headers={'User-Agent': 'firmware-fetch/1.0'})
    with urllib.request.urlopen(r, timeout=40) as h:
        return h.read()


def ask(request, **extra):
    """Send one request the way the app does: the token is the MD5 of the other values, sorted by name.
    A request without a group (such as 'update') is in the group 'swap'. sid=None leaves the ID out, as the app does when logging in."""
    p = dict(sid=VISITOR, apiversions='1.3.9', lang='en_US', temptime=str(int(time.time())), key='') | extra
    p = {k: v for k, v in sorted(p.items()) if v is not None}
    p['token'] = hashlib.md5('&'.join(f'{k}={v}' for k, v in p.items()).encode()).hexdigest()
    r = urllib.request.Request(API + (request if '/' in request else 'swap/' + request), urllib.parse.urlencode(p).encode(), {'User-Agent': 'firmware-fetch/1.0'})
    with urllib.request.urlopen(r, timeout=40) as h: d = json.load(h)
    time.sleep(.3)
    if not isinstance(d, dict) or str(d.get('status')) != '1' or not d.get('data'):
        raise ValueError(f'{request}: unexpected answer {str(d)[:200]}')
    return d['data']


# Make a name from the server safe to use as a file name
def safe(text): return re.sub(r'[^A-Za-z0-9+_-]', '_', str(text))


def find_new(part, rows):
    """Return manifest rows (without a hash) for versions on the server that the manifest does not have."""
    out = []
    if part == 'controller':
        known = {(r['name'], r['version']) for r in rows}
        for x in ask('updateFail'):
            k = (x['firmwareName'], str(x['versionNumber']))
            if not k[0].startswith('KS-S16P') or k[0] in OTHER_MODEL or k in known: continue
            known.add(k)
            out.append(dict(name=k[0], version=k[1], file=f'{safe(k[0])}_v{safe(k[1])}.bin',
                            url=ask('update', firmwareName=k[0], firmwareVersion=k[1])['url']))
        return out
    request, name = ('getBMSList', 'bmsName') if part == 'bms' else ('getInstrumentList', 'instrument_name')
    known = {r['id']: r for r in rows}
    for x in ask(request):
        if x.get('carModel') not in ('KS-S16', 'KS-S16PRO') or not x.get('url') or x[name] in OTHER_MODEL: continue
        i = str(x['id'])
        if i in known:
            if known[i]['url'] != x['url']: print(f'{part}/{known[i]["file"]}: the server now has another file for this entry: {x["url"]}')
            continue
        out.append(dict(kind=part, name=x[name], version=str(x['versionNumber']), id=i, model=x['carModel'],
                        compiled=x.get('compiled_version') or '', created=x.get('createtime') or '', intro=x.get('introduction') or '',
                        file=f'{safe(x[name])}_v{safe(x["versionNumber"])}_id{safe(i)}.bin', url=x['url']))
    return out


def add(part, row, fields):
    """Download one new file and append it to the manifest."""
    dst = ROOT / part / row['file']
    if dst.exists(): raise ValueError(f'{dst} already exists; left as it is')
    data = download(row['url'])
    row.update(bytes=len(data), sha256=hashlib.sha256(data).hexdigest())
    m = ROOT / part / 'manifest.csv'; end = '\r\n' if b'\r\n' in m.read_bytes() else '\n'
    dst.write_bytes(data)
    with open(m, 'a', newline='', encoding='utf-8') as f:
        csv.DictWriter(f, fields, extrasaction='ignore', lineterminator=end).writerow(row)
    time.sleep(.3)


def look_for_new(part, rows, fields, adding):
    """Return True unless something failed."""
    ok = True
    try: new = find_new(part, rows)
    except (OSError, ValueError, KeyError, TypeError) as e: print(f'{part}: FAILED: {e!r}'); return False
    print(f'{part}: {len(new)} new')
    for r in new:
        print(f'  {r["name"]} {r["version"]}  {r.get("created", "")}  {" ".join(r.get("intro", "").split())}\n    {r["url"]}')
        if not adding: continue
        try: add(part, r, fields); print('    added as', r['file'])
        except (OSError, ValueError) as e: print(f'    FAILED: {e}'); ok = False
    return ok


def get(row, dst, check):
    """Return (ok, what happened)."""
    if dst.exists():
        good = hashlib.sha256(dst.read_bytes()).hexdigest() == row['sha256']
        return good, 'ok' if good else 'WRONG HASH on disk; left as it is'
    if check:
        return False, 'MISSING'
    try:
        data = download(row['url'])
    except (OSError, ValueError) as e:
        return False, f'FAILED: {e}'
    finally:
        time.sleep(.3)                                # go easy on the server
    if hashlib.sha256(data).hexdigest() != row['sha256']:
        return False, f'WRONG HASH from server ({len(data)} bytes); not saved'
    dst.parent.mkdir(parents=True, exist_ok=True)
    tmp = dst.with_name(dst.name + '.tmp')
    tmp.write_bytes(data); os.replace(tmp, dst)
    return True, 'downloaded'


# Go through the chosen parts: look for new versions, or check and download the listed files
def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('parts', nargs='*', metavar='part', help='controller, bms or display')
    p.add_argument('--check', action='store_true'); p.add_argument('--to', type=pathlib.Path, default=ROOT)
    p.add_argument('--new', action='store_true'); p.add_argument('--add', action='store_true')
    a = p.parse_args()
    if a.add and not a.new: p.error('--add needs --new')
    if a.new and (a.check or a.to != ROOT): p.error('--new cannot be used with --check or --to')
    if set(a.parts) - set(PARTS): p.error('parts are: ' + ', '.join(PARTS))
    bad = 0
    for part in a.parts or PARTS:
        with open(ROOT / part / 'manifest.csv', newline='', encoding='utf-8') as f: reader = csv.DictReader(f); rows = list(reader)
        if a.new:
            bad += not look_for_new(part, rows, reader.fieldnames, a.add); continue
        good = 0
        for row in rows:
            ok, what = get(row, a.to / part / row['file'], a.check); good += ok
            if what != 'ok': print(f'{part}/{row["file"]}: {what}')
        print(f'{part}: {good} of {len(rows)} files correct'); bad += len(rows) - good
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
