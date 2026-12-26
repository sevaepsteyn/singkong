"""Single-instruction cases: run made-up instructions in Unicorn with random register values, for the JavaScript core to repeat.

Usage: .venv/bin/python -m sim.fuzz <cases of each kind of instruction> <seed> <output file>
Each line is one case, a JSON list:
  [text, code as hex, instructions to run, before, after, memory changes]
  before: r0-r12, stack pointer, link register, flags.   after: r0-r15, flags.   memory changes: [address, byte] pairs.
The instruction bytes are random, not taken from any program. A case is kept only if Capstone reads the bytes as one instruction
of a kind the Cortex-M3 has, and Unicorn runs it without a fault. Half of the cases that allow it run inside a conditional group.
Left out: instructions that need a handler or special registers (supervisor call, breakpoint, mrs, msr, cps); the lock-step run
of KingSong's programs covers those. Also left out: uses of the program counter and stack pointer that ARM calls unpredictable,
and the exclusive stores, whose result depends on an earlier case in Unicorn (the core has its own test for them).

The code sits at CODE in flash. Flash around it and the start of RAM hold a fixed pattern, so that loads have something to read.
"""
import json, random, struct, sys
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
from unicorn import Uc, UcError, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS
from unicorn.arm_const import *

FLASH, RAM, SIZE = 0x8000000, 0x20000000, 0x20000
CODE, POINTER = 0x8001000, 0x20002000                 # where the instruction sits; the middle of the patterned RAM
WINDOW = 0x4000                                       # bytes of RAM, and of flash, that hold the pattern
REGS = [UC_ARM_REG_R0 + n for n in range(13)] + [UC_ARM_REG_SP, UC_ARM_REG_LR]
# The kinds of instruction a Cortex-M3 has, by the name Capstone gives them, less the ones listed above as left out
KINDS = set('''adc adcs add adds addw adr and ands asr asrs b bl blx bx cbz cbnz bfc bfi bic bics clz cmn cmp eor eors ldm ldmdb ldr ldrb ldrd ldrh
    ldrsb ldrsh ldrex ldrexb ldrexh lsl lsls lsr lsrs mla mls mov movs movt movw mul muls mvn mvns nop orn orns orr orrs pop push rbit rev rev16
    revsh ror rors rrx rrxs rsb rsbs sbc sbcs sbfx sdiv smlal smull ssat stm stmdb str strb strd strh sub subs subw sxtb sxth
    sxtab sxtah tbb tbh teq tst ubfx udiv umlal umull usat uxtb uxth uxtab uxtah pld pli
    beq bne bhs blo bmi bpl bvs bvc bhi bls bge blt bgt ble'''.split())
# First halves of the long instructions, by group, so that each group gets its share of the random tries
# The last four are narrow kinds that random bytes rarely hit (divide, table branch, multiply, count and reverse bits): for those,
# some bits of the second half are cleared and set as well
LONG = ((0xE800, 0xEA00, 0, 0), (0xEA00, 0xEC00, 0, 0), (0xF000, 0xF800, 0, 0), (0xF800, 0xFA00, 0, 0), (0xFA00, 0xFB00, 0, 0), (0xFB00, 0xFC00, 0, 0),
        (0xFB90, 0xFBC0, 0, 0xF0F0), (0xE8D0, 0xE8E0, 0x0FE0, 0xF000), (0xFB00, 0xFB10, 0x00F0, 0xF000), (0xFA90, 0xFAC0, 0x0070, 0xF080))
NOT_IN_GROUP = ('b', 'cb', 'tb', 'pop', 'ldm')        # these can jump; a case in a conditional group must end right after its code


# The fixed pattern: byte number i of a window
def pattern(i): return (i * 31 + (i >> 8) * 17 + 5) & 0xFF


PATTERN = bytes(pattern(i) for i in range(WINDOW))


class Reference:
    """Unicorn as a Cortex-M3 with patterned memory, ready to run one case after another."""
    def __init__(self):
        u = self.u = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS); u.ctl_set_cpu_model(UC_CPU_ARM_CORTEX_M3)
        u.mem_map(FLASH, SIZE); u.mem_map(RAM, SIZE)
        u.mem_write(FLASH, b'\xff' * SIZE); u.mem_write(FLASH, PATTERN)

    # Run code from the given state: `count` instructions, or with count 0 until the end of the code is reached.
    # Returns (registers r0-r15 and flags, memory changes), or None on a fault
    def run(self, code, before, count):
        u = self.u; u.mem_write(RAM, PATTERN); u.mem_write(CODE, PATTERN[CODE - FLASH:CODE - FLASH + 16]); u.mem_write(CODE, code)
        u.ctl_remove_cache(CODE, CODE + 16)            # or Unicorn runs its translation of the previous case's instruction
        for r, v in zip(REGS, before): u.reg_write(r, v)
        u.reg_write(UC_ARM_REG_XPSR, before[15] | 1 << 24)
        try: u.emu_start(CODE | 1, CODE + len(code) if count == 0 else 0, count=count)
        except UcError: return None
        after = [u.reg_read(r) for r in REGS] + [u.reg_read(UC_ARM_REG_PC), u.reg_read(UC_ARM_REG_XPSR) & 0xFE00FC00]
        now = u.mem_read(RAM, WINDOW)
        return after, [[RAM + i, now[i]] for i in range(WINDOW) if now[i] != PATTERN[i]]


# Random register values: a mix of anything, small numbers, edge values and addresses in the patterned RAM
def value(rnd):
    kind = rnd.randrange(8)
    if kind < 3: return rnd.getrandbits(32)
    if kind < 5: return POINTER + 4 * rnd.randrange(-64, 64)
    if kind == 5: return rnd.randrange(0, 40)
    return rnd.choice((0, 1, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF, 0xFFFF, 0x8000, 0xFF, 0x80, 31, 32, 33))


def cases(each, seed, tries=3_000_000):
    """Make up to `each` cases of every kind of instruction (by name) from a seed. The same seed always gives the same cases."""
    rnd, ref, decoder, out, made = random.Random(seed), Reference(), Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS), [], {}
    for _ in range(tries):
        if rnd.randrange(3) == 0: code = struct.pack('<H', rnd.randrange(0xE800))
        else:
            low, high, clear, force = rnd.choice(LONG); code = struct.pack('<2H', rnd.randrange(low, high), rnd.getrandbits(16) & ~clear | force)
        found = list(decoder.disasm(code, CODE))
        if len(found) != 1 or found[0].size != len(code): continue
        i = found[0]; name = i.mnemonic.removesuffix('.w'); text = f'{i.mnemonic} {i.op_str}'
        if name not in KINDS or made.get(name, 0) >= each: continue
        if 'pc' in i.op_str.split('[')[0] and name not in ('ldr', 'pop', 'mov', 'add'): continue      # the program counter as a result
        if 'sp' in i.op_str and not name.startswith(('add', 'sub', 'ldr', 'str', 'push', 'pop', 'mov', 'cmp')): continue
        before = [value(rnd) for _ in range(13)] + [POINTER + 4 * rnd.randrange(-64, 64), value(rnd), rnd.getrandbits(5) << 27]
        steps = 1
        if rnd.randrange(2) and not name.startswith(NOT_IN_GROUP) and 'pc' not in i.op_str and name not in ('cmp', 'cmn', 'tst', 'teq'):
            code, steps, text = struct.pack('<H', 0xBF08 | rnd.randrange(14) << 4) + code, 2, 'it; ' + text
        # Unicorn does not count the "it" as an instruction, so a case in a group runs to the end of its code instead
        result = ref.run(code, before, 0 if steps == 2 else 1)
        if result is None: continue
        made[name] = made.get(name, 0) + 1; out.append([text, code.hex(), steps, before, result[0], result[1]])
    return out


if __name__ == '__main__':
    made = cases(int(sys.argv[1]), int(sys.argv[2]))
    with open(sys.argv[3], 'w') as f:
        for c in made: f.write(json.dumps(c, separators=(',', ':')) + '\n')
    print(f'{len(made):,} cases')
