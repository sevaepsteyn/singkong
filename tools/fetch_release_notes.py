"""Save KingSong's published controller release notes (the request its rider app makes; no login).

Usage: python3 tools/fetch_release_notes.py > firmware/controller/release-notes.json
"""
import json, sys, time, urllib.parse, urllib.request

URL = 'https://www.kingsong.site/index.php/api/firmware/getVersionInfo'
NAMES = ['KS-S16P', 'KS-S16Pt', 'KS-S16Pdb', 'KS-S16PB', 'KS-S16Pdig', 'KS-S16']

out = {}
for n in NAMES:
    f = dict(firmwareName=n, firmwareVersion='0', apiversions='1.39', lang='en', key='')
    r = urllib.request.Request(URL, urllib.parse.urlencode(f).encode(), {'User-Agent': 'firmware-notes/1.0'})
    with urllib.request.urlopen(r, timeout=40) as h:
        d = json.load(h)
    print(n, d.get('status'), d.get('msg'), len(d.get('data') or []), file=sys.stderr)
    out[n] = d.get('data') or []
    time.sleep(1)
json.dump(out, sys.stdout, ensure_ascii=False, indent=1)
