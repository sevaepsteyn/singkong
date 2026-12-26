"""Reference trace: run a program in the boot probe and write down what the processor did, for the JavaScript core to repeat.

Usage: .venv/bin/python -m sim.trace <version> <steps> <output file> [instructions between states, default 1000]
       .venv/bin/python -m sim.trace all <steps> <output folder> [instructions between states]     one file for each controller file
One JSON list on each line:
  ["c", steps, [r0 .. r12, sp, lr, pc, flags]]   the processor's state before instruction number `steps`
  ["r", address, size, value]                    the program read a register and got this value
  ["w", address, size, value]                    the program wrote a register
  ["x", steps, number]                           the probe started this interrupt before instruction number `steps`
  ["m", address, hex bytes]                      an effect changed memory behind the program's back (a flash erase)
  ["end", steps, why]
The JavaScript core is given the same program, gets its register values and interrupts from this list, and must produce the same
states and the same register writes: sim/engine/lockstep.js.
"""
import json, multiprocessing, pathlib, sys
from unicorn.arm_const import *
from sim.probe import Probe, SVC, controller_image, R

STATE = [UC_ARM_REG_R0 + n for n in range(13)] + [UC_ARM_REG_SP, UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_XPSR]


class Tracer(Probe):
    """A boot probe that keeps a list of everything the JavaScript core must repeat. every: instructions between states."""
    def __init__(self, image, base, answers=None, effects=None, start=None, every=1000):
        self.events, self.every, self.due = [], every, 0
        super().__init__(image, base, answers, effects, start)

    # The processor's registers now
    def state(self): return [self.u.reg_read(r) for r in STATE]

    def read(self, u, offset, size, start):
        value = super().read(u, offset, size, start); self.events.append(['r', start + offset, size, value]); return value

    def write(self, u, offset, size, value, start):
        super().write(u, offset, size, value, start); self.events.append(['w', start + offset, size, value])

    def fill(self, address, data):
        super().fill(address, data); self.events.append(['m', address, bytes(data).hex()])

    def enter(self, number):
        if number != SVC: self.events.append(['x', self.steps, number])
        super().enter(number)

    # At the start of a block that is going to run, record the state if one is due
    def block(self, u, address, size, _):
        before = self.steps; super().block(u, address, size, _)
        if not self.stop and before >= self.due: self.events.append(['c', before, self.state()]); self.due = before + self.every

    def run(self, steps):
        r = super().run(steps); self.events.append(['end', r.steps, r.why]); return r


# Record one controller file's start and write it out. Returns a line of text about it
def record(image, steps, every, out):
    from sim.controller import ANSWERS, BASE, EFFECTS, START
    t = Tracer(pathlib.Path(image).read_bytes(), BASE, ANSWERS, EFFECTS, START, every); r = t.run(steps)
    with open(out, 'w') as f:
        for e in t.events: f.write(json.dumps(e, separators=(',', ':')) + '\n')
    return f'{pathlib.Path(out).name}: {len(t.events):,} entries, stopped: {r.why} after {r.steps:,} instructions'


if __name__ == '__main__':
    version, steps, out, every = sys.argv[1], int(sys.argv[2]), pathlib.Path(sys.argv[3]), int((sys.argv[4:] + [1000])[0])
    if version == 'all':
        files = sorted((R / 'firmware/controller').glob('*-decrypted.bin'))
        with multiprocessing.Pool(6) as pool:
            for line in pool.starmap(record, [(f, steps, every, out / (f.name[:-14] + '.jsonl')) for f in files]): print(line)
    else:
        files = sorted((R / 'firmware/controller').glob(f'*_v{version.replace(".", "")}-decrypted.bin'))
        if len(files) != 1: raise SystemExit(f'expected one decrypted controller file for {version}, found {len(files)}')
        print(record(files[0], steps, every, out))
