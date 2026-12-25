"""Build the display source and compare the result with KingSong's file.

Usage: .venv/bin/python tools/build_display.py [source.s] [output.bin]
Default: rebuild/display/1.13/display.s to rebuild/display/1.13/build/display.bin. Needs .tools/arm-gnu: see docs/tools.md.
Exits with 0 if the source built; says whether the result is identical. With --same, exits with 1 if it is not.
"""
import hashlib, pathlib, subprocess, sys

R = pathlib.Path(__file__).resolve().parent.parent
BIN = R / '.tools/arm-gnu/bin'
ORIGINAL = R / 'firmware/display/KS-S16DIS_v113_id41.bin'
BASE, LIMIT = 0x8004000, 0x803D000          # the update flag is at LIMIT


def build(src, out):
    out.parent.mkdir(parents=True, exist_ok=True); obj, elf = out.with_suffix('.o'), out.with_suffix('.elf')
    subprocess.run([BIN / 'arm-none-eabi-as', '-mcpu=cortex-m3', '-o', obj, src], check=True)
    subprocess.run([BIN / 'arm-none-eabi-ld', '-Ttext', hex(BASE), '-e', 'image_start', '--fatal-warnings', '-o', elf, obj], check=True)
    subprocess.run([BIN / 'arm-none-eabi-objcopy', '-O', 'binary', '-j', '.text', elf, out], check=True)
    data = out.read_bytes()
    if BASE + len(data) > LIMIT: raise SystemExit('too big: runs into the update flag')
    return data


if __name__ == '__main__':
    args = [a for a in sys.argv[1:] if a != '--same']
    src = pathlib.Path(args[0]) if args else R / 'rebuild/display/1.13/display.s'
    out = pathlib.Path(args[1]) if len(args) > 1 else R / 'rebuild/display/1.13/build/display.bin'
    new, old = build(src, out), ORIGINAL.read_bytes()
    print(f'built  {len(new)} bytes, sha256 {hashlib.sha256(new).hexdigest()}')
    print(f'theirs {len(old)} bytes, sha256 {hashlib.sha256(old).hexdigest()}')
    if new == old: print('IDENTICAL')
    else:
        first = next((k for k, (x, y) in enumerate(zip(new, old)) if x != y), min(len(new), len(old)))
        print(f'DIFFERENT, first at 0x{BASE + first:08x}')
        if '--same' in sys.argv: sys.exit(1)
