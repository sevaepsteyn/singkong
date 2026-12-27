"""Does controller 2.55 limit your wheel to 22 km/h? It depends on the serial number.

Usage: python3 tools/check_serial.py SERIAL      check one serial number (nothing is sent anywhere)
       .venv/bin/python tools/check_serial.py --test      compare this check with KingSong's own code in an emulator
Exits with 0 if the wheel is not limited, 1 if it is, 2 if the serial number cannot be checked, 3 if it was not started as above.
"""
import sys, unicodedata


def limited(serial):
    """The check in 2.55 (address 08018e88): 8th character 2, 9th 6 to 9, 14th W. Capital W only."""
    return serial[7:8] == '2' and serial[8:9] in ('6', '7', '8', '9') and serial[13:14] == 'W'


# The answer to what somebody typed or pasted: the exit code, and what to print. Wide letters and digits, as a Chinese or Japanese
# keyboard types them, are read as the plain ones they stand for. Anything else that is not a plain letter or digit is refused:
# a letter that only looks like a W would give "not limited" for a limited wheel
def answer(typed):
    s = unicodedata.normalize('NFKC', typed).strip()
    strange = sorted({c for c in s if not (c.isascii() and c.isalnum())})
    if strange:
        names = ', '.join('a space' if c == ' ' else f'"{c}" ({unicodedata.name(c, "no name")})' for c in strange)
        return 2, f'Not checked: a serial number has only the letters A to Z and the digits 0 to 9, but this has {names}. Type it by hand.'
    s = s.upper()
    if len(s) < 14: return 2, f'Not checked: that does not look complete. The check needs at least 14 letters and digits, and this has {len(s)}.'
    seen = f'8th character {s[7]}, 9th {s[8]}, 14th {s[13]}.\n'
    if limited(s): return 1, seen + 'LIMITED: controller 2.55 would hold this wheel to 22 km/h.'
    return 0, seen + 'Not limited: 2.55 does not apply its 22 km/h limit to this serial number. Other versions were not found to have one.'


# What the script is started with, and the exit code it must end with. Made-up serial numbers
ASKED = [
    (['KSSE610260000W001'], 1), (['KSSE610250000W001'], 0), ([' ksse610260000w001 '], 1),
    (['KSSE610\uff12\uff160000W001'], 1), (['KSSE610260000\uff37001'], 1),        # full-width 2, 6 and W
    (['KSSE610\u0662\u06660000W001'], 2), (['KSSE610260000\u0428001'], 2),        # Arabic digits; a Cyrillic letter
    (['KSSE61026\u200b0000W001'], 2), (['KSSE610 260000W001'], 2), (['KSSE61026'], 2), ([''], 2),        # a mark that cannot be seen; a space; too short
    ([], 3), (['KSSE610', '260000W001'], 3), (['--help'], 3),
]


# Start the script as a person would, and count the wrong exit codes
def asked():
    import subprocess
    wrong = 0
    for args, code in ASKED:
        got = subprocess.run([sys.executable, __file__, *args], capture_output=True).returncode
        if got != code: print(f'{args} ends with {got}, not {code}'); wrong += 1
    return wrong


# Give KingSong's settings loader the same serial numbers and compare
def test():
    import random
    from battery_link import Controller, UC_ARM_REG_R0
    c, rnd, wrong, hits = Controller(), random.Random(1), 0, 0
    c.replace(0x80186B8, lambda: c.u.reg_write(UC_ARM_REG_R0, 1))    # "settings read correctly", so ours are kept
    serials = [''.join(rnd.choice('0123456789WKSX') for _ in range(17)) for _ in range(1500)]
    serials += [s[:7] + a + b + s[9:13] + w + s[14:] for s in serials[:15] for a in '123' for b in '0456789:' for w in 'WwV']
    for s in serials:
        c.reset(); c.put(0x200032C0, 0x20220430, 'I'); c.put(0x200032BC, 0x203, 'I')
        c.put(0x20003210, 50, 'H'); c.u.mem_write(0x2000321E, s.encode())      # 50 km/h limit, and the serial number
        if not c.call(0x8018E88): sys.exit("KingSong's code did not finish")
        theirs = c.get(0x200002D3)                                             # the speed limit it will use
        wrong += theirs != (22 if limited(s) else 50); hits += theirs == 22
    print(f'{len(serials)} serial numbers, {hits} limited to 22 km/h by KingSong\'s code, {wrong} differ from this check')
    return wrong or not hits


if __name__ == '__main__':
    args = sys.argv[1:]
    if args == ['--test']: sys.exit(1 if asked() + test() else 0)
    if len(args) != 1 or args[0].startswith('-'): print(__doc__, file=sys.stderr); sys.exit(3)
    code, text = answer(args[0]); print(text); sys.exit(code)
