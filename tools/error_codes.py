"""Cause every fault we can in the real controller program (2.55) and see which error number the real display program (1.13) shows.

Usage: .venv/bin/python tools/error_codes.py
Both programs run in an emulator, without hardware. For each fault, the readings the controller sees are set to a bad value, KingSong's own
check runs for some seconds, KingSong's own code builds the message for the display, and the display draws it.
Where the cause cannot be made this way, only its warning flag is set. That shows the number belongs to the flag, not what sets the flag.
Exits with 1 if a number differs from docs/troubleshooting.md.
"""
import sys
from battery_link import Battery, Controller, FAULTS, P
from display_model import Display, make_frame
from unicorn.arm_const import UC_ARM_REG_R0

FONT = 0x800ABE6
# KingSong's functions in controller 2.55
FAULT_CHECK, MOTOR_TEMP, POLL, SERIAL, CHARGING, RIDING, LIFT, LIMITS = 0x801A754, 0x800EEB4, 0x8009030, 0x800DFCC, 0x8015C60, 0x800C580, 0x800B57C, 0x8012BD8
COLLECT, MESSAGE, SEND = 0x801A38C, 0x801A178, 0x8016B60    # gather the flags; choose a number and build the message; send it
BEEP, USE_BEEPS = 0x801A0B8, 0x20003218                      # ask for a number of beeps; setting: 1 = beeps, 0 = voice messages
FLAGS = {0: 0x200032D8, 16: 0x200030F2, 32: 0x200030F4}     # 36 warning flags: error 1 is the first bit

SPEED_BEEPS, SPEED_ALARMS, RED_LIGHTS = 0x8019D3C, (0x2000320A, 0x2000320C, 0x2000320E), 0x2000319A


# A controller that keeps the messages it would send to the display
class Wheel(Controller):
    def __init__(self):
        super().__init__(); self.shown, self.beeps = [], set()
        self.replace(SEND, lambda: self.shown.append(bytes(self.u.mem_read(self.reg(UC_ARM_REG_R0), 15))))
        self.replace(BEEP, lambda: self.beeps.add(self.reg(UC_ARM_REG_R0)))

    # A healthy wheel, standing upright and switched on
    def healthy(self, use_beeps=True):
        self.reset(); self.shown.clear(); self.beeps.clear(); self.put(USE_BEEPS, use_beeps, 'H'); self.put(0x20000238, 4); self.put(0x20000174, 100, 'i'); self.put(0x2000325E, 1, 'H')
        self.put(P['motionstep'], 4); self.put(P['cartstep'], 3); self.put(P['HallState'], 1); self.volts(80)

    def volts(self, v): self.put(0x200032EC, int(v * 100), 'i'); self.put(P['TotalVoltage'], int(v * 100), 'i')

    # Repeat: set the readings, run one check. Then return every message the display would get in about 6 seconds
    def messages(self, readings, check, args=(), times=300):
        for _ in range(times): readings(self); self.call(check, *args)
        self.call(COLLECT)
        for _ in range(300): self.call(MESSAGE)
        return [m for m in self.shown if m[0] == 1]


# Settings for the charging check: a charger is connected and the current sensor is ready
def charger(w):
    w.put(P['BatState'], 1); w.put(0x20000301, 1); w.volts(80)
    if not w.get(0x20000302): w.put(0x20000302, 2)


# The drive asked for stays above what the current limits allow
def too_much_drive(w):
    w.put(0x2000066A, 20000, 'h'); w.put(P['buscurlmt_vq'], 10000, 'i'); w.put(P['PhcurrLimit_Vq_P'], 10000, 'i')


# Both batteries answered the last question
def answered(w): w.put(0x200057F9, 0); w.put(0x20005B2A, 0)


# One battery fault flag, reported in the battery's own words and read by the controller
def battery_fault(w):
    if not w.shown and not w.get(0x20005AED): w.put(0x200057F7, 0x44); w.u.mem_write(0x2001E000, w.report); w.call(0x8011A0C, 0x2001E000, len(w.report))
    answered(w)


# Error number: (what is wrong, how to set the readings, which check to run, its arguments)
CAUSES = {
    1: ('Hall sensors give an impossible signal', lambda w: w.put(P['HallState'], 7), FAULT_CHECK),
    2: ('more drive than the current limit allows', too_much_drive, LIMITS),
    3: ('the same for longer: current limit lowered', too_much_drive, LIMITS),
    5: ('current sensors wrong at start', lambda w: w.put(0x2000029C, 1), RIDING),
    6: ('motor driver protection tripped', lambda w: w.put(0x20000269, 1), RIDING),
    17: ('Hall sensors give an impossible signal', lambda w: w.put(P['HallState'], 7), FAULT_CHECK),
    18: ('motor driven above 90%', lambda w: w.put(P['VectorVol'], 27500, 'i'), FAULT_CHECK),
    19: ('50 km/h, full drive, hardly any current', lambda w: (w.put(P['VehicleSpeed'], 50000, 'i'), w.put(P['VectorVol'], 31600, 'i')), FAULT_CHECK),
    20: ('60 A from the batteries', lambda w: w.put(P['TotalCurrent'], 6000, 'i'), FAULT_CHECK),
    21: ('motor at 145 C', lambda w: w.put(P['MotorTemp'], 145, 'H'), MOTOR_TEMP),
    22: ('motor electronics at 85 C', lambda w: w.put(P['MosTemp'], 85, 'H'), FAULT_CHECK),
    23: ('charging with 14 A', lambda w: (charger(w), w.put(0x2000335E, 14000 // 17 << 4, 'H')), CHARGING),
    24: ('charge limit reached', lambda w: (charger(w), w.put(0x20000350, 7500, 'i')), CHARGING),
    25: ('battery says a cell is too high', lambda w: (charger(w), w.put(0x2000317B, 20)), CHARGING),
    26: ('battery reports a hot pack', battery_fault, POLL),
    27: ('a battery does not answer', lambda w: (answered(w), w.put(0x200057F9, 0x60)), POLL),
    28: ('serial number does not start with KSSE6', lambda w: w.u.mem_write(0x2000321E, b'XXSE69'), SERIAL, (0x2000321E,)),
    29: ('59 V while riding', lambda w: w.volts(59), FAULT_CHECK),
    31: ('96 V', lambda w: w.volts(96), FAULT_CHECK),
    32: ('lift switch active since switching on', lambda w: w.put(0x4221012C, w.lift, 'i'), LIFT),
}
HEALTHY = [('healthy', lambda w: (answered(w), w.put(0x4221012C, 1 - w.lift, 'i')), check) for check in (FAULT_CHECK, MOTOR_TEMP, POLL, LIFT)]
FLAG_ONLY = (7, 8, 35)                                 # these numbers were only checked by setting the flag
MORE = {1: {17}, 17: {1}, 19: {18}, 3: {2}, 2: {3}}    # other numbers the same cause also gives


# Read the error number from the dots on the screen, using the display's own font
def read_number(d, rows):
    font = [bytes(d.u.mem_read(FONT + 8 * g, 8)) for g in range(12)]
    digit = lambda x: next((g for g in range(12) if all(rows[4 + r] >> x & 15 == font[g][r] & 15 for r in range(7))), None)
    a, b = digit(4), digit(8)
    return None if a is None or b in (None, 11) else (0 if a == 11 else a) * 10 + b


# Show one controller message on the display for a while and collect the numbers that appear. The speed is set to 0, because the
# display shows no error while riding
def displayed(message):
    message = message[:2] + b'\0' + message[3:]
    d = Display(); d.show(message, 300)
    return {read_number(d, d.show(message, 20)) for _ in range(6)} - {None}


# The beeps and the voice message number that come with a cause: once with beeps chosen in the app, once with voice
def sounds(w, readings, check, args):
    w.healthy(); w.messages(readings, check, *args); beeps = w.beeps - {0}
    w.healthy(use_beeps=False); return beeps, {m[7] & 0x7F for m in w.messages(readings, check, *args)} - {0}


def main():
    w, ok = Wheel(), True; w.lift = 1
    w.report = Battery().status(next(k for k, n in FAULTS.items() if n == 'hot while discharging'))
    print(f'  {"error":>5}  {"cause":46}{"controller sends":>18}{"display shows":>15}{"beeps":>8}{"voice":>8}')
    for name, readings, check in HEALTHY:
        w.healthy(); sent = {m[6] for m in w.messages(readings, check)}; ok &= sent == {0}
        if sent != {0}: print(f'  a healthy wheel gives {sent}')
    for n, (name, readings, check, *args) in CAUSES.items():
        w.healthy(); messages = w.messages(readings, check, *args); sent = {m[6] for m in messages} - {0}
        shown = displayed(next(m for m in messages if m[6] == n)) if n in sent else set()
        beeps, voice = sounds(w, readings, check, args); listed = lambda x: ", ".join(map(str, sorted(x))) or "-"
        good = n in sent and sent <= {n} | MORE.get(n, set()) and shown == {n}; ok &= good
        print(f'  {n:>5}  {name:46}{", ".join(map(str, sorted(sent))):>18}{", ".join(map(str, sorted(shown))):>15}{listed(beeps):>8}{listed(voice):>8}{"" if good else "   DIFFERENT"}')
    for n in range(1, 41):                             # every flag gives its own number, and there are no more than 36
        w.healthy(); base = max(b for b in FLAGS if b < n)
        readings = lambda w: w.put(FLAGS[base], 1 << n - 1 - base, 'H')
        sent = {m[6] for m in w.messages(readings, 0x801A0B8, times=1)} - {0}; ok &= sent == ({n} if n <= 36 else set())
        if n in FLAG_ONLY: print(f'  {n:>5}  {"(only the flag was set)":46}{", ".join(map(str, sent)):>18}')
    red = {}
    for speed in (28, 32, 42, 52):                     # speed alarms at 30, 40 and 50 km/h: which one turns the lights red?
        w.healthy(); w.put(0x200031AE, 1); w.put(P['g_winespeed_lv'], 99000, 'i'); w.put(P['VehicleSpeed'], speed * 1000, 'i')
        for a, v in zip(SPEED_ALARMS, (30, 40, 50)): w.put(a, v, 'H')
        for _ in range(100): w.call(SPEED_BEEPS)
        red[speed] = w.get(RED_LIGHTS)
    print('\n  speed alarms at 30, 40 and 50 km/h; red lights at: ' + ', '.join(f'{s} km/h' for s in red if red[s])); ok &= red == {28: 0, 32: 0, 42: 0, 52: 1}
    print('\nAs documented' if ok else '\nDIFFERENT from what is documented')
    return not ok


if __name__ == '__main__':
    sys.exit(main())
