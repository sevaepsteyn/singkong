"""Turn display 1.13 into assembly source that builds back to KingSong's exact file.

Usage: .venv/bin/python tools/reassemble.py [output.s]        default: rebuild/display/1.13/display.s
Refuses to overwrite an existing file, because the source is meant to be edited. Build it with tools/build_display.py.
Branches, constants, jump tables and pointers become labels, so code can be added or removed and everything still lines up.
Label names keep the original address: F_08004bd4 is FUN_08004bd4 in analysis/display/1.13/decompiled.c.
Stops with an error if any byte is not accounted for.
"""
import pathlib, re, struct, subprocess, sys, tempfile
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
from capstone.arm import *

R = pathlib.Path(__file__).resolve().parent.parent
AS = R / '.tools/arm-gnu/bin/arm-none-eabi-as'
OBJCOPY = R / '.tools/arm-gnu/bin/arm-none-eabi-objcopy'
IMAGE = R / 'firmware/display/KS-S16DIS_v113_id41.bin'
BASE, VECTORS_END, CODE_END = 0x8004000, 0x8004130, 0x800aade
SCATTER, PACKED = 0x800acf4, 0x800ad14          # start-up copy table, compressed starting values for RAM
HEADER, HEADER_END = 0x8004300, 0x8004320       # must stay at this address: the bootloader probably reads it

# Code nothing jumps to directly: copy routines named in the start-up table, unused library parts, exception stubs
UNREACHED = [0x800416c, 0x80041c8, 0x8004216, 0x8004222, 0x8004224, 0x80042f0, 0x80042f2, 0x80042f4, 0x8004764, 0x800a08c,
             0x800a29c, 0x800a634, 0x800a740, 0x800a854, 0x800a858, 0x800a914]
# Tables inside the code: start -> (end, bytes per item)
TABLES = {0x80044fe: (0x80045ee, 2), 0x8004fdc: (0x8004fe8, 1), 0x80058ec: (0x80058f0, 1), 0x8006010: (0x8006014, 1),
          0x800a2c0: (0x800a340, 1), 0x800a554: (0x800a584, 1)}
# Arm library routines that read a data word placed after the call (at the next multiple of 4) and return behind it
INLINE_WORD = {0x800a376, 0x800a87e}
# Instructions that point before a table and index into it from there: instruction -> table
BIASED = {0x800a0fc: 0x800a2c0, 0x800a44e: 0x800a554}

# Arm's compiler writes "add a small number" (0-7) in a form the GNU assembler never picks and cannot be asked for
MACROS = """
@ adds/subs with the encoding Arm's compiler uses for numbers 0-7. Plain adds/subs does the same thing; only the bytes differ.
.macro small_add code, rd, rn, number
    .set n_, 0
    .irp reg, r0, r1, r2, r3, r4, r5, r6, r7
        .ifc \\reg, \\rd
            .set d_, n_
        .endif
        .ifc \\reg, \\rn
            .set s_, n_
        .endif
        .set n_, n_ + 1
    .endr
    .inst.n \\code | (\\number) << 6 | s_ << 3 | d_
.endm
.macro adds_k rd, rn, number
    small_add 0x1c00, \\rd, \\rn, \\number
.endm
.macro subs_k rd, rn, number
    small_add 0x1e00, \\rd, \\rn, \\number
.endm
""".split('\n')

b = IMAGE.read_bytes()
END = BASE + len(b)
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS); md.detail = True
# address -> (instruction, IT condition or None); constants; data words after calls; tbb address -> targets
ins, literals, inline, jumps = {}, set(), set(), {}


def w32(a): return struct.unpack_from('<I', b, a - BASE)[0]


def group(a):
    """One instruction, or an IT instruction with everything it covers."""
    out, n = [], 1
    for i in md.disasm(b[a - BASE:a - BASE + 20], a):
        if not out and i.id == ARM_INS_IT: n = len(i.mnemonic)
        out.append(i)
        if len(out) == n: return out
    raise SystemExit(f'cannot decode {a:08x}')


def table_targets(i):
    """Targets of a tbb. The size comes from the compare in front of it: cmp/subs REG, #n then bhs."""
    reg = i.reg_name(i.operands[0].mem.index)
    for p in [ins[x][0] for x in range(i.address - 2, i.address - 40, -2) if x in ins]:
        if (p.id == ARM_INS_CMP and p.op_str.startswith(reg + ',')) or (p.id == ARM_INS_SUB and p.op_str.startswith(reg + ',')):
            n = p.operands[-1].imm; break
    else: raise SystemExit(f'jump table without a size at {i.address:08x}')
    t = i.address + 4
    return [t + 2 * b[t - BASE + k] for k in range(n)]


def trace(todo):
    while todo:
        a = todo.pop()
        while a not in ins:
            if not VECTORS_END <= a < CODE_END: raise SystemExit(f'code runs outside the program at {a:08x}')
            g, stop = group(a), False
            for k, i in enumerate(g):
                free = len(g) == 1; ins[i.address] = (i, None if free or k == 0 else ARM_CC_NAMES[i.cc])
                if i.id in (ARM_INS_B, ARM_INS_BL, ARM_INS_CBZ, ARM_INS_CBNZ):
                    todo.append(i.operands[-1].imm)
                    stop |= i.id == ARM_INS_B and i.cc == ARM_CC_AL and free
                elif i.id == ARM_INS_TBB:
                    jumps[i.address] = table_targets(i); todo += jumps[i.address]; stop = True
                elif i.id == ARM_INS_TBH: raise SystemExit('tbh is not supported')
                elif '[pc, #' in i.op_str:
                    literals.update(pc_target(i) + 4 * k for k in range(2 if i.id == ARM_INS_LDRD else 1))
                elif free and (i.id == ARM_INS_BX and i.cc == ARM_CC_AL or i.id in (ARM_INS_POP, ARM_INS_LDM) and '{' in i.op_str
                               and 'pc' in i.op_str.split('{')[1] or i.id == ARM_INS_LDR and i.op_str.startswith('pc')): stop = True
            a = g[-1].address + g[-1].size
            if g[-1].id == ARM_INS_BL and g[-1].operands[0].imm in INLINE_WORD:
                a = (a + 3) & ~3; inline.add(a); a += 4
            if stop: break


ARM_CC_NAMES = {ARM_CC_EQ: 'eq', ARM_CC_NE: 'ne', ARM_CC_HS: 'hs', ARM_CC_LO: 'lo', ARM_CC_MI: 'mi', ARM_CC_PL: 'pl', ARM_CC_VS: 'vs',
                ARM_CC_VC: 'vc', ARM_CC_HI: 'hi', ARM_CC_LS: 'ls', ARM_CC_GE: 'ge', ARM_CC_LT: 'lt', ARM_CC_GT: 'gt', ARM_CC_LE: 'le', ARM_CC_AL: 'al'}


def pc_target(i):
    """Address used by a load, adr, or add/sub from pc."""
    pc = (i.address + 4) & ~3
    mem = [o.mem.disp for o in i.operands if o.type == ARM_OP_MEM]
    d = mem[0] if mem else i.operands[-1].imm
    return pc - d if i.id in (ARM_INS_SUB, ARM_INS_SUBW) else pc + d


def is_adr(i): return i.id == ARM_INS_ADR or i.id in (ARM_INS_ADD, ARM_INS_ADDW, ARM_INS_SUB, ARM_INS_SUBW) and ', pc, #' in i.op_str


def choose_spelling(plain):
    """For each instruction, find the text the assembler turns into the same bytes. Some have two encodings."""
    result = {}
    options = lambda i: [f'{i.mnemonic} {i.op_str}', *(f'{i.mnemonic.split(".")[0]}{w} {i.op_str}' for w in ('.n', '.w')),
                         f'{i.mnemonic} {i.op_str}'.replace('apsr,', 'apsr_nzcvq,')]
    for k in range(4):
        left = [a for a in plain if a not in result]
        if not left: break
        text = {a: options(ins[a][0])[k] for a in left}
        bad = set()
        while True:                                  # drop spellings the assembler rejects, then compare the rest
            src, line = ['.syntax unified', '.cpu cortex-m3', '.thumb'], {}
            for n, a in enumerate(left):
                src.append(f'.org {n * 8}')
                if a in bad: continue
                if ins[a][1]: src.append(f'it {ins[a][1]}')
                src.append(text[a]); line[len(src)] = a
            with tempfile.TemporaryDirectory() as t:
                t = pathlib.Path(t); (t / 'a.s').write_text('\n'.join(src) + '\n')
                p = subprocess.run([AS, '-o', t / 'a.o', t / 'a.s'], capture_output=True, text=True)
                errors = {line[int(m)] for m in re.findall(r'a\.s:(\d+): Error', p.stderr) if int(m) in line}
                if p.returncode:
                    if not errors: raise SystemExit(p.stderr[:2000])
                    bad |= errors; continue
                subprocess.run([OBJCOPY, '-O', 'binary', t / 'a.o', t / 'a.bin'], check=True)
                out = (t / 'a.bin').read_bytes()
            break
        for n, a in enumerate(left):
            i = ins[a][0]; o = n * 8 + (2 if ins[a][1] else 0)
            if a not in bad and out[o:o + i.size] == bytes(i.bytes) and not any(out[o + i.size:n * 8 + 8]): result[a] = text[a]
    for a in plain:
        if a not in result:
            i = ins[a][0]; h = struct.unpack(f'<{i.size // 2}H', i.bytes)
            if i.size == 2 and h[0] >> 10 == 7:            # see MACROS
                rd, rn, number = i.op_str.split(', ')
                result[a] = f'{"subs_k" if h[0] >> 9 & 1 else "adds_k"} {rd}, {rn}, {number[1:]}' + (f'  @ {i.mnemonic}' if ins[a][1] else '')
                continue
            result[a] = f'.inst.{"n" if i.size == 2 else "w"} 0x' + ''.join(f'{x:04x}' for x in h) + f'  @ {i.mnemonic} {i.op_str}'
            print('kept as a number:', f'{a:08x}', i.mnemonic, i.op_str)
    return result


def main():
    out = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else R / 'rebuild/display/1.13/display.s'
    if out.exists(): raise SystemExit(f'{out} exists; it may have been edited. Delete it first, or give another name.')
    names = {}
    for l in (R / 'analysis/display/1.13/functions.tsv').read_text().splitlines():
        names[int(l[:8], 16)] = 'F_' + l[:8]
    vectors = [w32(BASE + 4 * k) for k in range(1, (VECTORS_END - BASE) // 4)]
    trace([v & ~1 for v in vectors if v] + list(names) + UNREACHED + [VECTORS_END])
    # A pointer kept in a constant can lead to code nothing else reaches
    trace([w32(l) & ~1 for l in literals if w32(l) & 1 and VECTORS_END <= w32(l) < CODE_END] + [w32(HEADER) & ~1])

    # Every byte must belong to exactly one thing
    owner = {}
    def claim(a, n, what):
        for x in range(a, a + n):
            if x in owner: raise SystemExit(f'{x:08x} is both {owner[x]} and {what}')
            owner[x] = what
    for a, (i, _) in ins.items(): claim(a, i.size, 'code')
    words = {l for l in literals if not any(s <= l < e for s, (e, _) in TABLES.items())}
    words |= inline
    for l in words: claim(l, 4, 'word')
    for a, t in jumps.items(): claim(a + 4, len(t), 'jump table')
    for s, (e, _) in TABLES.items(): claim(s, e - s, 'table')
    claim(BASE, VECTORS_END - BASE, 'vectors'); claim(HEADER, HEADER_END - HEADER, 'header')
    claim(0x8004164, 8, 'scatter offsets')

    # Give a label to everything that is pointed at
    labels = {}
    def label(a):
        if a not in labels:
            labels[a] = names.get(a) or ('C_' if a in words else 'L_' if a in ins else 'D_') + f'{a:08x}'
        return labels[a]
    for a in names: label(a)
    def pointer(v):
        """A 32-bit value as text: a label if it points into the program, otherwise a number."""
        if HEADER <= v < HEADER_END: return label(HEADER) + (f' + {v - HEADER}' if v > HEADER else '')
        if v & 1 and v & ~1 in ins: return label(v & ~1) + ' + 1'
        if CODE_END <= v < END: return label(v)
        if BASE <= v < END: raise SystemExit(f'unexplained pointer {v:08x}')
        return f'0x{v:08x}'

    plain, text = [], {}
    for a, (i, cond) in ins.items():
        if i.id in (ARM_INS_B, ARM_INS_BL, ARM_INS_CBZ, ARM_INS_CBNZ):
            t = i.operands[-1].imm; m = i.mnemonic.split('.')[0]; d = t - a - 4
            short = -2048 <= d <= 2046 if i.cc == ARM_CC_AL or cond else -256 <= d <= 254
            if i.id == ARM_INS_B and i.size == 4 and short: m += '.w'
            text[a] = f'{m} ' + (i.op_str.split(',')[0] + ', ' if i.id in (ARM_INS_CBZ, ARM_INS_CBNZ) else '') + label(t)
        elif i.id in (ARM_INS_TBB, ARM_INS_IT): text[a] = f'{i.mnemonic} {i.op_str}'
        elif is_adr(i) or '[pc, #' in i.op_str:
            t = pc_target(i); reg = i.op_str.split(',')[0]; adr = is_adr(i)
            m = 'adr' if adr else i.mnemonic.split('.')[0]
            low = reg in ('r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7')
            if i.id == ARM_INS_LDRD: reg = i.op_str.split(', [')[0]
            elif i.size == 4 and low and 0 <= t - ((a + 4) & ~3) <= 1020 and t % 4 == 0: m += '.w'
            elif i.size == 4 and adr: m += '.w'
            if a in BIASED: s = BIASED[a]; ref = f'{label(s)} - {s - t}'
            elif t & 1 and t & ~1 in ins: ref = label(t & ~1) + ' + 1'
            elif t in words or t in TABLES or t == 0x8004164: ref = label(t)
            else:
                s = [s for s, (e, _) in TABLES.items() if s <= t < e]
                if not s: raise SystemExit(f'{a:08x} points at {t:08x}, which is not a known constant')
                ref = f'{label(s[0])} + {t - s[0]}'
            text[a] = f'{m} {reg}, {ref}'
        else: plain.append(a)
    text.update(choose_spelling(plain))
    for a, t in jumps.items():
        for x in t: label(x)
    vec = [f'0x{w32(BASE):08x}'] + [pointer(v) if v else '0' for v in vectors]
    word = {l: pointer(w32(l)) for l in words}
    head = [pointer(w32(HEADER + k)) for k in range(0, HEADER_END - HEADER, 4)]
    scatter = [w32(SCATTER + k) for k in range(0, PACKED - SCATTER, 4)]
    handlers = [pointer(scatter[k] | 1).replace(' + 1', '') for k in (3, 7)]

    o = ['@ KingSong S16 Pro display 1.13, as source. Made by tools/reassemble.py; build with tools/build_display.py.',
         '@ F_ function, L_ jump target, C_ constant, D_ table. The number is the address in the original file.',
         '.syntax unified', '.cpu cortex-m3', '.thumb', *MACROS, '.section .text', '.balign 4', '', '@ Interrupt vectors', '.global image_start', 'image_start:']
    o += [f'    .word {v}' for v in vec]
    def data(a, e, size):
        for k in range(a, e, 16 // size * size):
            n = min(e, k + 16) - k
            v = [int.from_bytes(b[x - BASE:x - BASE + size], 'little') for x in range(k, k + n, size)]
            o.append(f'    .{ {1: "byte", 2: "short", 4: "word"}[size] } ' + ', '.join(f'0x{x:0{size * 2}x}' for x in v))
    def put_label(a):
        if a in names: o.append('')
        if a in labels: o.append(labels[a] + ':'); placed.add(a)
    placed, a, previous = set(), VECTORS_END, 'code'
    while a < CODE_END:
        kind = owner.get(a)
        if kind is None:                              # padding: must be filler up to the next aligned thing
            e = a
            while e < CODE_END and e not in owner: e += 1
            fill = b[a - BASE:e - BASE]; follows = owner.get(e)
            size = 4 if e % 4 == 0 and e - a >= 2 or e - a == 3 else 2
            if len(fill) >= size or fill not in (b'\0', b'\0\0', b'\0\xbf'): raise SystemExit(f'unexplained bytes at {a:08x}: {fill.hex()}')
            o.append(f'    .balign {size}' + (', 0' if fill != b'\0\xbf' else '')); previous = 'padding'; a = e; continue
        if kind in ('word', 'scatter offsets') or a in TABLES and TABLES[a][1] == 1:
            if previous not in ('word', 'padding'): o.append('    .balign 4')   # adds nothing here, but keeps edited code right
        if kind == 'header':
            o += ['', '@ Fixed address: the bootloader probably reads this. The build fails if the code above grows into it.',
                  f'    .org 0x{HEADER - BASE:x}', label(HEADER) + ':'] + [f'    .word {h}' for h in head]
            placed.add(HEADER); a = HEADER_END; previous = 'word'; continue
        put_label(a)
        if kind == 'code': o.append('    ' + text[a]); n = ins[a][0].size
        elif kind == 'word': o.append(f'    .word {word[a]}'); n = 4
        elif kind == 'scatter offsets':
            o += ['    .word copy_table - .', '    .word copy_table_end - . + 4']; n = 8
        elif kind == 'jump table':
            t = jumps[a - 4]; o += [f'1:  .byte (' + f' - 1b) / 2, ('.join(label(x) for x in t) + ' - 1b) / 2']; n = len(t)
        elif kind == 'table':
            e, size = TABLES[a]; data(a, e, size); n = e - a
        previous = kind; a += n
    o += ['', '@ Pictures, fonts and other tables']
    cuts = sorted({CODE_END, SCATTER} | {x for x in labels if CODE_END <= x < SCATTER})
    for s, e in zip(cuts, cuts[1:]):
        put_label(s); data(s, e, 1)
    o += ['', '@ Start-up copy table: from, to, bytes, routine', '    .balign 4', 'copy_table:',
          f'    .word ram_values, 0x{scatter[1]:08x}, 0x{scatter[2]:x}, {handlers[0]}',
          f'    .word image_end, 0x{scatter[5]:08x}, 0x{scatter[6]:x}, {handlers[1]}', 'copy_table_end:', '',
          '@ Starting values for RAM, compressed by the Arm linker. Contains no pointers into the program.', 'ram_values:']
    if (scatter[0], scatter[4]) != (PACKED, END): raise SystemExit('unexpected copy table')
    data(PACKED, END, 1); o += ['image_end:', '']
    lost = set(labels) - placed
    if lost: raise SystemExit('labels in the middle of something: ' + ', '.join(f'{x:08x}' for x in sorted(lost)))
    out.parent.mkdir(parents=True, exist_ok=True); out.write_text('\n'.join(o))
    print(f'{out}: {len(ins)} instructions, {len(words)} constants, {len(jumps)} jump tables, {len(labels)} labels')


if __name__ == '__main__':
    main()
