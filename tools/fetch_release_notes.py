"""Save KingSong's published controller release notes (the request its rider app makes; no login).

Usage: python3 tools/fetch_release_notes.py [output file, default firmware/controller/release-notes.json]
The file is replaced only after every request has returned notes. Otherwise it is left as it was.
"""
import json, os, pathlib, sys, time, urllib.parse, urllib.request

URL = 'https://www.kingsong.site/index.php/api/firmware/getVersionInfo'
NAMES = ['KS-S16P', 'KS-S16Pt', 'KS-S16Pdb', 'KS-S16PB', 'KS-S16Pdig', 'KS-S16']
DEFAULT = pathlib.Path(__file__).resolve().parent.parent / 'firmware/controller/release-notes.json'


# Get the notes for one firmware name; raises an error if there are none
def fetch(name):
    f = dict(firmwareName=name, firmwareVersion='0', apiversions='1.39', lang='en', key='')
    r = urllib.request.Request(URL, urllib.parse.urlencode(f).encode(), {'User-Agent': 'firmware-notes/1.0'})
    with urllib.request.urlopen(r, timeout=40) as h:
        d = json.load(h)
    notes = d.get('data') if isinstance(d, dict) else None
    if not isinstance(notes, list) or not notes:
        raise ValueError(f'no notes returned: {str(d)[:200]}')
    print(name, d.get('status'), d.get('msg'), len(notes), file=sys.stderr)
    return notes


# Get all of them first, then replace the saved file in one go
def main():
    dst = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else DEFAULT
    out = {}
    for n in NAMES:
        try:
            out[n] = fetch(n)
        except (OSError, ValueError) as e:
            sys.exit(f'{n}: {e}\n{dst} was not changed')
        time.sleep(1)
    tmp = dst.with_name(dst.name + '.tmp')
    tmp.write_text(json.dumps(out, ensure_ascii=False, indent=1), encoding='utf-8')
    os.replace(tmp, dst)


if __name__ == '__main__':
    main()
