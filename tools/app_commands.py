"""List the Bluetooth commands KingSong's newer app (SoftTuner 1.4.173) can send, read from its machine code.

Usage: .venv/bin/python tools/app_commands.py [-v]
Needs app/SoftTuner_1.4.173.apk; docs/tools.md says where to get it. The app is only read, not run.
The app is written in Dart. One function adds AA 55 and 14 5A 5A to a command number and its data, so every call to it is a command.
-v also prints the address of each function with such a call. Exits with 1 if the commands differ from docs/app.md.
"""
import array, bisect, pathlib, sys, zipfile
from capstone import CS_ARCH_ARM64, CS_MODE_ARM, Cs

APK = pathlib.Path(__file__).resolve().parent.parent / 'app/SoftTuner_1.4.173.apk'
CODE, SIZE, BUILD = 0x370000, 9954528, 0x9A0388        # the program's code in libapp.so; the function that builds a message
ENTER = 0xA9BF79FD                                     # first instruction of a Dart function: save the frame
COMMANDS = bytes.fromhex('1b 1c 26 3f 40 41 42 44 45 47 48 50 51 53 54 56 57 59 5b 5d 5e 63 69 6c 6d 70 71 73 7c 7d 7e 80 85 87 88 89 8a 8b 95 96 97 98 99 9a 9b'
                         ' a5 e1 e2 e5 e6 eb fb')
UNKNOWN = 4                                            # calls where the number is not a fixed value


# The command number (in register x2) at each call to the function that builds messages: {number: [address of the caller]}
def commands(lib):
    code = array.array('I', lib[CODE:CODE + SIZE]); starts = [i for i, w in enumerate(code) if w == ENTER]
    dis, found = Cs(CS_ARCH_ARM64, CS_MODE_ARM), {}
    for i, w in enumerate(code):
        if w >> 26 != 0x25: continue                   # not a call
        jump = w & 0x3FFFFFF; jump -= jump >> 25 << 26
        if CODE + 4 * (i + jump) != BUILD: continue
        first, number = starts[bisect.bisect_right(starts, i) - 1], None
        for k in dis.disasm(lib[CODE + 4 * first:CODE + 4 * i], CODE + 4 * first):
            target, _, value = k.op_str.partition(', ')
            if k.mnemonic == 'bl': number = None       # a call can change the register
            elif target in ('x2', 'w2') and k.mnemonic[:2] not in ('st', 'cm', 'tb', 'cb'):
                number = int(value[1:], 0) if k.mnemonic in ('mov', 'movz') and value.startswith('#') else None
        found.setdefault(number, []).append(CODE + 4 * first)
    return found


def main():
    if not APK.exists(): sys.exit(f'{APK} is missing: see docs/tools.md')
    with zipfile.ZipFile(APK) as z: found = commands(z.read('lib/arm64-v8a/libapp.so'))
    unknown = found.pop(None, [])
    for n in sorted(found): print(f'  {n:02X}  {len(found[n]):2} calls' + (': ' + ', '.join(f'{a:x}' for a in found[n]) if '-v' in sys.argv else ''))
    print(f'  number not fixed: {len(unknown)} calls')
    ok = set(found) == set(COMMANDS) and len(unknown) == UNKNOWN
    print('\nAs documented' if ok else '\nDIFFERENT from what is documented')
    return not ok


if __name__ == '__main__':
    sys.exit(main())
