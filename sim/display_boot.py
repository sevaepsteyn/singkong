"""A reference recording of KingSong's display program (1.13) from power-on, for the simulator's LED decoders and display chip.

Usage: .venv/bin/python -m sim.display_boot [--check]
Runs the program in the emulator with the made-up story of tools/boot_display.py (16 seconds: start, standing, riding to
25 km/h, the third alarm, switching off) and writes sim/engine/test/display-boot.json:
  power        the supply pin PB1: [seconds, on] at each change
  first_light  seconds until the first lit dot
  passes, differ   how many 10 ms passes were looked at, and in how many the pins' picture was not the program's own copy
  moments      one entry for each moment in MOMENTS, taken at the end of the pass nearest to it:
    time       seconds after power-on
    pins       every pin change of that pass, one byte each, in base64: port (0 = A, 1 = B) x 32 + pin x 2 + level
    rows       the 16 rows of the screen as the Python decoder in boot_display.py reads them from the pins; bit 0 is the left dot
    own        the program's own copy of the screen (20001A54): not made by any decoder
    lit, brightness   what each of the four LED driver chips was last told: on or off, and 0 to 7
    pulses     the compare values of the latest round sent to the strips, in base64: "three" is timer 1's (strips 2 to 4,
               one value for each in turn), "one" is timer 3's (strip 1); with the zeros before and after
    strips     the four strips' 80 x 3 bytes as boot_display.py reads them from the pulses
    colours    the program's own memory for the four strips (2000025C, 2000034C, 2000043C, 2000052C)
With --check nothing is written: exits with 1 if the file differs from what the program does now.
Unicorn's timing is not the chip's (interrupts arrive only when the program is idle), so the times are good to a pass or two.
"""
import base64, json, pathlib, struct, sys

R = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(R / 'tools'))
import boot_display                                  # noqa: E402

OUT = R / 'sim/engine/test/display-boot.json'
SECONDS = 16
# The moments kept, with what the screen shows then: "KS 16" being drawn, "KS 16", the battery level (85 %), 25 km/h,
# the third alarm with red strips, and "16" at switching off
MOMENTS = (1.5, 2.3, 4, 8, 10, 11.8)
COLOURS = (0x2000025C, 0x2000034C, 0x2000043C, 0x2000052C)           # the program's memory for strips 1 to 4
ROUNDS = {2: (0x200027C8, 6363), 6: (0x20001ABE, 2121)}              # transfer channel -> where its compare values are, and how many
PORTS = {boot_display.PORT_A: 0, boot_display.PORT_B: 1}


class Recorder(boot_display.Board):
    """The display's board, keeping the pin changes of the present pass and the whole of each round sent to the strips."""
    def __init__(self): self.changed, self.rounds = bytearray(), {n: bytes(size) for n, (_, size) in ROUNDS.items()}; super().__init__()

    # A pin changes: note it, then let the LED chips have it
    def pin(self, u, a, *rest):
        port, mask = u.reg_read(boot_display.UC_ARM_REG_R0), u.reg_read(boot_display.UC_ARM_REG_R1)
        for bit in range(16):
            if mask >> bit & 1: self.changed.append(PORTS[port] << 5 | bit << 1 | (a == boot_display.SET_PIN))
        super().pin(u, a, *rest)

    # A round to the strips ends: keep the values that were sent, zeros and all
    def transfer(self, channel, number):
        if channel in ROUNDS: self.rounds[channel] = bytes(self.u.mem_read(*ROUNDS[channel]))
        super().transfer(channel, number)


# Run the story and return what goes into the file
def record():
    board, passes, differ, power, first, kept = Recorder(), 0, 0, [], None, {}
    b64 = lambda data: base64.b64encode(bytes(data)).decode()
    for t in board.run(SECONDS, boot_display.controller):
        own = list(struct.unpack('<16H', board.u.mem_read(boot_display.SCREEN, 32))); rows = board.screen(); on = board.power()
        passes += 1; differ += rows != own
        if on != (power[-1][1] if power else False): power.append([round(t, 2), on])
        if first is None and on and any(rows): first = round(t, 2)
        for m in MOMENTS:
            if m not in kept or abs(t - m) < abs(kept[m]['time'] - m):
                chips = [board.chips[c] for c in boot_display.CHIPS]
                kept[m] = dict(time=round(t, 2), pins=b64(board.changed), rows=rows, own=own, lit=[c.on for c in chips],
                               brightness=[c.brightness for c in chips], pulses=dict(three=b64(board.rounds[2]), one=b64(board.rounds[6])),
                               strips=[s.hex() for s in board.strips()], colours=[bytes(board.u.mem_read(a, 240)).hex() for a in COLOURS])
        board.changed.clear()
    return dict(program='display 1.13', made_by='python -m sim.display_boot', power=power, first_light=first, passes=passes, differ=differ,
                moments=[kept[m] for m in MOMENTS])


if __name__ == '__main__':
    now = record()
    if '--check' in sys.argv:
        same = OUT.exists() and json.loads(OUT.read_text()) == now
        print('the same' if same else 'DIFFERENT'); sys.exit(0 if same else 1)
    OUT.write_text(json.dumps(now, indent=1) + '\n'); print('wrote', OUT.relative_to(R))
