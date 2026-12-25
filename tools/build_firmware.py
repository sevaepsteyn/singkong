"""Build the source of one part and compare the result with KingSong's file.

Usage: .venv/bin/python tools/build_firmware.py display|controller|bms [source.s] [output.bin] [--same]
Default: rebuild/<part>/<version>/<part>.s to build/<part>.bin next to it. Needs .tools/arm-gnu: see docs/tools.md.
For the controller it also writes <output>-encrypted.bin, the form in which KingSong publishes it.
Exits with 0 if the source built, and says whether the result is identical. With --same, exits with 1 if it is not.
"""
import hashlib, pathlib, subprocess, sys
from images import IMAGES, R
from ram_values import copy_table, pack

BIN = R / '.tools/arm-gnu/bin'


# The assembler or linker refused the source, or the result does not fit
class BuildError(Exception): pass


# Run one of the Arm tools
def tool(name, *args):
    p = subprocess.run([BIN / f'arm-none-eabi-{name}', *map(str, args)], capture_output=True, text=True)
    if p.returncode: raise BuildError(p.stderr)
    return p.stdout


def build(image, src, out):
    """Assemble and link, then pack the starting values of RAM and put them at the end."""
    out.parent.mkdir(parents=True, exist_ok=True); obj, elf, ram = (out.with_suffix(x) for x in ('.o', '.elf', '.ram'))
    ram_start = copy_table(image.path.read_bytes(), image.base)[1]
    tool('as', '--fatal-warnings', f'-mcpu={image.cpu}', '-o', obj, src)
    size = 0
    for _ in range(3):                               # the copy table contains the packed size, so link again once it is known
        tool('ld', '-Ttext', hex(image.base), f'--section-start=.ram={ram_start:#x}', '-e', 'image_start', f'--defsym=image_end=ram_values+{size}', '-o', elf, obj)
        for section, f in (('.text', out), ('.ram', ram)): tool('objcopy', '-O', 'binary', '-j', section, elf, f)
        packed = pack(ram.read_bytes()); packed += bytes(-len(packed) % 4)
        if len(packed) == size: break
        size = len(packed)
    else: raise BuildError('the packed size does not settle')
    data = out.read_bytes() + packed
    if image.encrypted: data += bytes(-len(data) % 128)     # KingSong's controller files are filled up to a multiple of 128
    if image.base + len(data) > image.limit: raise BuildError(f'too big: runs past {image.limit:#x}')
    out.write_bytes(data); return data


# Build, compare with KingSong's file, and for the controller do the same with the encrypted form
def main():
    args = [a for a in sys.argv[1:] if a != '--same']
    if not args or args[0] not in IMAGES: raise SystemExit(__doc__)
    image = IMAGES[args[0]]; src = pathlib.Path(args[1]) if len(args) > 1 else image.source
    out = pathlib.Path(args[2]) if len(args) > 2 else src.parent / 'build' / f'{image.part}.bin'
    try: pairs = [('', build(image, src, out), image.path.read_bytes())]
    except BuildError as e: raise SystemExit(str(e))
    if image.encrypted:
        from decrypt_controller import encrypt
        locked = encrypt(pairs[0][1]); out.with_name(out.stem + '-encrypted.bin').write_bytes(locked)
        pairs.append((' encrypted', locked, image.encrypted.read_bytes()))
    for name, new, old in pairs:
        print(f'{image.part}{name}: built {len(new)} bytes, KingSong {len(old)}; sha256 {hashlib.sha256(new).hexdigest()}:',
              'IDENTICAL' if new == old else f'DIFFERENT, first at byte 0x{next((k for k, (x, y) in enumerate(zip(new, old)) if x != y), min(len(new), len(old))):x}')
    if '--same' in sys.argv and any(n != o for _, n, o in pairs): sys.exit(1)


if __name__ == '__main__':
    main()
