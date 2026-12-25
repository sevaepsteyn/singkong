"""Cause faults in the real controller program (2.55) and read its Bluetooth messages the way KingSong's app 1.3.9 does.

Usage: .venv/bin/python tools/app_texts.py
The app takes most error texts from a list on KingSong's server, which needs a login. But the controller also sends a few faults in fields of
their own, and for those the text is in the app. Causing the fault shows which error number goes with which text.
The rules in TEXTS were read in the app (BleDataParse and BleDataFactory). Works without the app, offline and without hardware.
It also gives the controller the commands with which the app locks and unlocks a wheel.
Last, each battery fault goes from the battery program (2.19) through the controller to the phone, and is read by the rules of the newer app
(1.4.173: 9cfaac, 5988bc and 596b20 in libapp.so).
Exits with 1 if a result differs from docs/app.md.
"""
import sys
from error_codes import CAUSES, FLAGS, HEALTHY, P, Wheel
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1

STATUS, QUEUE, WAITING, FAULT_CHECK = 0x800A0F8, 0x80181F8, 0x8018268, 0x801A754   # send status; put a message in the queue; read a queue; check faults
CONNECTED = 0x20000503                                 # set once the phone has logged in

# Message number, byte, and what the app shows for a value in it
TEXTS = [
    (0xF5, 6, lambda v: v and 'Control board phase line output short circuit'),
    (0xF5, 7, lambda v: v and 'Gyroscope error'),
    (0xF5, 8, lambda v: v and 'Motor Hall error'),
    (0xC9, 15, lambda v: v & 16 and 'High motor temperature'),
    (0xB9, 13, lambda v: {2: 'Low battery, please charge', 3: 'Over voltage, remove the charger', 4: 'Over voltage, no long descent'}.get(v)),
]
# Error number: the texts the app shows with it
EXPECTED = {1: {TEXTS[2][2](1)}, 17: {TEXTS[2][2](1)}, 5: {TEXTS[0][2](1)}, 6: {TEXTS[0][2](1)}, 7: {TEXTS[1][2](1)},
            21: {TEXTS[3][2](16)}, 29: {TEXTS[4][2](2)}, 31: {TEXTS[4][2](3)}}

# The newer app's texts for battery faults: byte (counted from the end of the lists of cells and temperatures), and the text for each bit
BATTERY_TEXTS = {
    4: ['Monomer overpressure', 'Monomer overdischarge', 'Total voltage overvoltage', 'Total voltage overdischarge', 'Charge overcurrent',
        'Discharge OverCurrent', 'Short Cut', 'Hardware Short Circuit'],
    5: ['High temperature charging', 'Discharge high temperature', 'Low temperature charging', 'Discharge low temperature', 'MOS High Temperature',
        'Ambient high temperature', 'Ambient low temperature', None],
    8: ['CFET Error', 'DFET Error', 'NTC Error', 'Working Power Failure', 'Batteries Error', 'Samping Error', 'Low Pressure State', 'Working Power Failure'],
}
# Battery fault: the text it gives on the phone. 2.55 removes the first; the app has no text for the last
BATTERY_EXPECTED = dict(zip(
    ['cell voltage high', 'cell voltage low', 'pack voltage high', 'pack voltage low', 'charge current', 'discharge current', 'battery chip cut-off 1',
     'battery chip cut-off 2', 'hot while charging', 'hot while discharging', 'cold while charging', 'cold while discharging', 'switches hot', 'room hot',
     'room cold', 'supply voltage out of range', 'full'],
    [None] + BATTERY_TEXTS[4][1:] + BATTERY_TEXTS[5][:7] + ['Working Power Failure', None]))


# A controller that also keeps the messages it would send to a phone
class PhoneWheel(Wheel):
    def __init__(self):
        super().__init__(); self.phone = {}
        self.replace(QUEUE, self._keep); self.replace(WAITING, lambda: self.u.reg_write(UC_ARM_REG_R0, 0))

    # Byte 0 is the length; the 20 bytes of the message follow
    def _keep(self):
        m = bytes(self.u.mem_read(self.reg(UC_ARM_REG_R1) + 1, 20)); self.phone[m[16]] = m

    # One full round of status messages
    def status(self):
        self.phone.clear(); self.put(CONNECTED, 1)
        for _ in range(24): self.call(STATUS)
        return self.phone


# What the app shows: its error number and texts
def read_as_app(phone):
    code = int.from_bytes(phone[0xF6][14:16], 'little')
    return code, {t for n, b, rule in TEXTS if (t := rule(phone[n][b]))}


# Run a cause and return the texts and all error numbers that take turns
def run(w, readings, check, args=(), times=300):
    w.healthy(); w.messages(readings, check, args, times); numbers, texts = set(), set()
    for _ in range(20):
        for _ in range(20): w.call(0x801A178)          # let the next number have its turn
        code, t = read_as_app(w.status()); numbers.add(code); texts |= t
    return numbers - {0}, texts


# Send a command in the app's own form, without a checksum
def command(w, number, data):
    w.u.mem_write(0x2001E000, b'\xAA\x55' + data.ljust(14, b'\0') + bytes([number, 0x14, 0x5A, 0x5A])); w.call(0x8010350, 0x2001E000, 20)


# What the app's lock and unlock commands do: (locked at the end, password, switched off)
def lock(stopped, unlock=False):
    w = PhoneWheel(); w.healthy(); w.put(0x200031AB, stopped)
    w.replace(0x800E1F4)                               # reply to the phone
    command(w, 0x41, b'1234'); command(w, 0x5D, b'\1')
    if unlock: command(w, 0x5D, b'\0')
    else: command(w, 0x40, b'')
    return bool(w.get(0x2000324C)), bytes(w.u.mem_read(0x2000324E, 4)), w.get(P['cartstep']) == 9


# Give the controller a status message from battery 1, and read what it passes on (message F1, page D1) as the newer app does
def battery_texts(w, report):
    w.healthy(); w.put(0x200057F7, 0x44); w.u.mem_write(0x2001E000, report); w.call(0x8011A0C, 0x2001E000, len(report))
    w.put(0x2000058B, 1); w.call(0x8013C78)            # build the second of the four battery messages
    m = bytes(w.u.mem_read(0x20003DEC, w.get(0x20000504)))
    assert m[16:18] == b'\xF1\xD1' and len(m) == 71 and m[20:22] == b'\x14\x08'        # 20 cells and 8 temperatures
    start = 21 + m[20] + m[21]
    return {t for b, texts in BATTERY_TEXTS.items() for i, t in enumerate(texts) if t and m[start + b] >> i & 1}


def main():
    w, ok = PhoneWheel(), True; w.lift = 1
    from battery_link import Battery, FAULTS
    w.report = Battery().status(next(k for k, n in FAULTS.items() if n == 'hot while discharging'))
    for _, readings, check in HEALTHY:
        got = run(w, readings, check); ok &= got == (set(), set())
        if got != (set(), set()): print('a healthy wheel gives', got)
    print(f'  {"error":>5}  {"cause":46}{"phone gets":>14}  text in the app')
    causes = {n: list(c) for n, c in CAUSES.items()}
    causes[7] = ['motion sensor (only the flag was set)', lambda w: w.put(FLAGS[0], 1 << 6, 'H'), FAULT_CHECK]
    for n, (name, readings, check, *args) in sorted(causes.items()):
        numbers, texts = run(w, readings, check, *args)
        if check != FAULT_CHECK and not texts:                        # the fault check turns the flags of other checks into the app's fields
            for _ in range(300): w.call(FAULT_CHECK)
            texts = read_as_app(w.status())[1]
        good = 200 + n in numbers and texts == EXPECTED.get(n, set()); ok &= good
        print(f'  {n:>5}  {name:46}{", ".join(map(str, sorted(numbers))):>14}  {", ".join(sorted(texts)) or "-"}{"" if good else "   DIFFERENT"}')
    print('\n  Battery text without an error number:')
    for name, volts, speed, amps, want in (('61.9 V', 61.9, 0, 0, 2), ('62.1 V', 62.1, 0, 0, None), ('86.6 V, standing', 86.6, 0, 0, 3), ('86.6 V, 20 km/h, braking', 86.6, 20, -5, 4), ('86.6 V, 20 km/h, not braking', 86.6, 20, 0, None)):
        w.healthy(); w.volts(volts); w.put(P['VehicleSpeed'], speed * 1000, 'i'); w.put(P['TotalCurrent'], amps * 100, 'i')
        for _ in range(3): w.call(0x801A178)
        _, texts = read_as_app(w.status()); good = texts == ({TEXTS[4][2](want)} if want else set()); ok &= good
        print(f'         {name:46}{", ".join(texts) or "-"}{"" if good else "   DIFFERENT"}')
    print('\n  Password, lock and switch-off as the app sends them:')
    for name, args, want in (('standing still', (True,), (True, b'1234', True)), ('moving', (False,), (False, b'1234', False)),
                             ('standing still, then unlock', (True, True), (True, b'1234', False))):
        got = lock(*args); good = got == want; ok &= good
        print(f'         {name:46}{"locked" if got[0] else "not locked"}, password {got[1].decode("latin1")}, {"switched off" if got[2] else "still on"}{"" if good else "   DIFFERENT"}')
    print('\n  Battery faults in the newer app:')
    battery = Battery()
    for flags, name, want in [((), 'none', None)] + [((k,), n, BATTERY_EXPECTED[n]) for k, n in FAULTS.items()]:
        got = battery_texts(w, battery.status(*flags)); good = got == ({want} if want else set()); ok &= good
        print(f'         {name:46}{", ".join(got) or "-"}{"" if good else "   DIFFERENT"}')
    print('\nAs documented' if ok else '\nDIFFERENT from what is documented')
    return not ok


if __name__ == '__main__':
    sys.exit(main())
