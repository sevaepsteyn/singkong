"""Does controller 2.55 limit your wheel to 22 km/h? It depends on the serial number.

Usage: python3 tools/check_serial.py SERIAL      check one serial number (nothing is sent anywhere)
       .venv/bin/python tools/check_serial.py --test      compare this check with KingSong's own code in an emulator
Exits with 0 if the wheel is not limited, 1 if it is, 2 if the serial number cannot be checked.
"""
import sys


def limited(serial):
    """The check in 2.55 (address 08018e88): 8th character 2, 9th 6 to 9, 14th W. Capital W only."""
    return serial[7:8] == '2' and serial[8:9] in ('6', '7', '8', '9') and serial[13:14] == 'W'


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
    if len(sys.argv) != 2: sys.exit(__doc__)
    if sys.argv[1] == '--test': sys.exit(1 if test() else 0)
    s = sys.argv[1].strip().upper()
    if len(s) < 14 or not s.isalnum():
        print('That does not look complete: the check needs at least 14 letters and digits, without spaces.'); sys.exit(2)
    print(f'8th character {s[7]}, 9th {s[8]}, 14th {s[13]}.')
    if limited(s): print('LIMITED: controller 2.55 would hold this wheel to 22 km/h.'); sys.exit(1)
    print('Not limited: 2.55 does not apply its 22 km/h limit to this serial number. Other versions were not found to have one.')
