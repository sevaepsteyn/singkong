"""Turn a firmware file into assembly source that builds back to exactly the same file.

Usage: .venv/bin/python tools/disassemble.py display|controller|bms [output.s]
Default output: rebuild/<part>/<version>/<part>.s. Refuses to overwrite a file, because the source is meant to be edited.
Build it with tools/build_firmware.py. The versions and what is known about them are in tools/images.py.
Branches, constants, jump tables and pointers become labels, so code can be added or removed and everything still lines up.
Label names keep the original address: F_08004bd4 is FUN_08004bd4 in decompiled.c. Stops if any byte is not accounted for.
"""
import pathlib, re, struct, subprocess, sys, tempfile
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
from capstone.arm import *
from images import IMAGES, R
from ram_values import unpack

AS = R / '.tools/arm-gnu/bin/arm-none-eabi-as'
OBJCOPY = R / '.tools/arm-gnu/bin/arm-none-eabi-objcopy'
if len(sys.argv) < 2 or sys.argv[1] not in IMAGES: raise SystemExit(__doc__)
I = IMAGES[sys.argv[1]]
BASE, CODE_END, SCATTER, PACKED = I.base, I.code_end, I.scatter, I.scatter + 32
HEADER, HEADER_END = I.header or (0, 0)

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
.macro nop_k
    .inst.n 0xbf00
.endm
""".split('\n')

b = I.path.read_bytes()
END = BASE + len(b)
# Arm library routines, found by their first instructions
def routine(code): return {BASE + m.start() for m in re.finditer(re.escape(bytes.fromhex(code)), b)}
INLINE_WORD = routine('0ef1020e2ef0030e')   # reads a data word placed after the call (at the next multiple of 4) and returns behind it
SWITCH = routine('30b47446641e2578')         # jumps by a table placed after the call: count, then one byte for each case and one for the rest
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS); md.detail = True
# address -> (instruction, IT condition or None); constants; data words after calls; tbb address -> targets
ins, literals, inline, jumps = {}, set(), set(), {}


# The 32-bit number at an address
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
    """Targets of a jump table, and the assembler text for one entry and for what comes before the entries."""
    a = i.address; t = a + 4
    if i.id == ARM_INS_BL:                           # call to SWITCH
        n = b[t - BASE] + 1; return [t + 2 * b[t + 1 - BASE + k] for k in range(n)], f'.byte {n - 1}, ', '({} - 1b) / 2', n + 1
    if i.id == ARM_INS_ADD:                          # adds up the address by itself: see trace()
        size = next(ins[x][0] for x in range(a - 2, a - 30, -2) if x in ins and ins[x][0].id == ARM_INS_CMP).operands[1].imm
        t = a + 2; return [t + 2 + 2 * struct.unpack_from('<H', b, t - BASE + 2 * k)[0] for k in range(size)], '.short ', '({} - 1b - 2) / 2', 2 * size
    wide = i.id == ARM_INS_TBH; n = I.jump_sizes.get(a) or table_size(i)
    v = struct.unpack_from(f'<{n}{"H" if wide else "B"}', b, t - BASE)
    return [t + 2 * x for x in v], '.short ' if wide else '.byte ', '({} - 1b) / 2', n * (1 + wide)


def table_size(i):
    """Entries of a tbb or tbh, from the compare in front of it: cmp/subs REG, #n then bhs."""
    reg = i.reg_name(i.operands[0].mem.index)
    for p in [ins[x][0] for x in range(i.address - 2, i.address - 40, -2) if x in ins]:
        if p.id in (ARM_INS_CMP, ARM_INS_SUB) and p.op_str.startswith(reg + ','): return p.operands[-1].imm
    raise SystemExit(f'jump table without a size at {i.address:08x}')


def trace(todo):
    """Follow the code from these addresses through every branch, and note its instructions, constants and jump tables."""
    while todo:
        a = todo.pop()
        while a not in ins:
            if not I.vectors_end <= a < CODE_END: raise SystemExit(f'code runs outside the program at {a:08x}')
            g, stop = group(a), False
            for k, i in enumerate(g):
                free = len(g) == 1; ins[i.address] = (i, None if free or k == 0 else ARM_CC_NAMES[i.cc])
                if i.id in (ARM_INS_B, ARM_INS_BL, ARM_INS_CBZ, ARM_INS_CBNZ):
                    todo.append(i.operands[-1].imm)
                    stop |= i.id == ARM_INS_B and i.cc == ARM_CC_AL and free
                if i.id in (ARM_INS_TBB, ARM_INS_TBH) or i.id == ARM_INS_BL and i.operands[0].imm in SWITCH \
                        or i.id == ARM_INS_ADD and i.op_str.startswith('pc, '):
                    jumps[i.address] = table_targets(i); todo += jumps[i.address][0]; stop = True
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
            src, line = ['.syntax unified', f'.cpu {I.cpu}', '.thumb'], {}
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
            if h == (0xbf00,): result[a] = 'nop_k'; continue
            if i.size == 2 and h[0] >> 10 == 7:            # see MACROS
                rd, rn, number = i.op_str.split(', ')
                result[a] = f'{"subs_k" if h[0] >> 9 & 1 else "adds_k"} {rd}, {rn}, {number[1:]}' + (f'  @ {i.mnemonic}' if ins[a][1] else '')
                continue
            result[a] = f'.inst.{"n" if i.size == 2 else "w"} 0x' + ''.join(f'{x:04x}' for x in h) + f'  @ {i.mnemonic} {i.op_str}'
            print('kept as a number:', f'{a:08x}', i.mnemonic, i.op_str)
    return result


# Trace the code, account for every byte, give names to what is pointed at, then write the source
def main():
    out = pathlib.Path(sys.argv[2]) if len(sys.argv) > 2 else I.source
    if out.exists(): raise SystemExit(f'{out} exists; it may have been edited. Delete it first, or give another name.')
    names = {int(l[:8], 16): 'F_' + l[:8] for l in (I.analysis / 'functions.tsv').read_text().splitlines()}
    vectors = [w32(a) for a in range(BASE + 4, I.vectors_end, 4)]
    code_pointer = lambda v: v & 1 and I.vectors_end <= v < CODE_END
    trace([v & ~1 for v in vectors if code_pointer(v)] + list(names) + I.unreached + [I.vectors_end])
    # Pointers in constants, tables and starting values can lead to code nothing else reaches
    scatter = struct.unpack_from('<8I', b, SCATTER - BASE)
    if scatter[0] != PACKED or any(b[scatter[4] - BASE:]): raise SystemExit('unexpected copy table')
    values = unpack(b[PACKED - BASE:], scatter[2])[0]
    found = [w32(a) for a in range(CODE_END + 3 & ~3, SCATTER, 4)] + ([w32(HEADER)] if HEADER else [])
    found += [v for v, in struct.iter_unpack('<I', values[:len(values) & ~3])]
    known = -1
    while known != len(ins):                         # new code can hold more pointers
        known = len(ins); trace([v & ~1 for v in found + [w32(l) for l in literals] if code_pointer(v)])

    # Every byte must belong to exactly one thing
    owner = {}
    # Note what these bytes are; stop if something else already has them
    def claim(a, n, what):
        for x in range(a, a + n):
            if x in owner: raise SystemExit(f'{x:08x} is both {owner[x]} and {what}')
            owner[x] = what
    for a, (i, _) in ins.items(): claim(a, i.size, 'code')
    offsets = next(pc_target(i) for a, (i, _) in sorted(ins.items()) if i.id == ARM_INS_ADR)     # used by the start-up code to find the copy table
    claim(offsets, 8, 'scatter offsets')
    claim(BASE, I.vectors_end - BASE, 'vectors'); claim(HEADER, HEADER_END - HEADER, 'header')
    for a, t in jumps.items(): claim(a + ins[a][0].size, t[3], 'jump table')
    words = literals | inline | I.unused_words
    # Tables and texts inside the code start where an adr points and end at the next known thing
    starts = {pc_target(i) for i, _ in ins.values() if is_adr(i) and i.address not in I.biased} | set(I.biased.values())
    starts = {s for s in starts if s not in owner and s - 1 not in ins and s % 4 in (0, 2)}
    for l in sorted(words):
        if l not in owner and l not in starts: claim(l, 4, 'word')
    tables = {}
    for s in sorted(starts):
        if s in owner: continue
        e = s
        while e < CODE_END and e not in owner and (e == s or e not in starts): e += 1
        tables[s] = e; claim(s, e - s, 'table')
    words = {l for l in words if owner[l] == 'word'}
    for l in literals - words:
        if owner[l] != 'table': raise SystemExit(f'{l:08x} is read as a constant but is {owner[l]}')

    # Give a label to everything that is pointed at
    labels = {}
    # The name for an address, made when first needed
    def label(a):
        if a not in labels:
            labels[a] = names.get(a) or ('C_' if a in words else 'L_' if a in ins else 'D_') + f'{a:08x}'
        return labels[a]
    for a in names: label(a)
    def pointer(v):
        """A 32-bit value as text: a label if it points into the program, otherwise a number."""
        if HEADER <= v < HEADER_END: return label(HEADER) + (f' + {v - HEADER}' if v > HEADER else '')
        if v & 1 and v & ~1 in ins: return label(v & ~1) + ' + 1'
        if CODE_END <= v < SCATTER: return label(v)
        if BASE <= v < END: raise SystemExit(f'unexplained pointer {v:08x}')
        return f'0x{v:08x}'

    plain, text = [], {}
    for a, (i, cond) in ins.items():
        if i.id in (ARM_INS_B, ARM_INS_BL, ARM_INS_CBZ, ARM_INS_CBNZ):
            t = i.operands[-1].imm; m = i.mnemonic.split('.')[0]; d = t - a - 4
            short = -2048 <= d <= 2046 if i.cc == ARM_CC_AL or cond else -256 <= d <= 254
            if i.id == ARM_INS_B and i.size == 4 and short: m += '.w'
            text[a] = f'{m} ' + (i.op_str.split(',')[0] + ', ' if i.id in (ARM_INS_CBZ, ARM_INS_CBNZ) else '') + label(t)
        elif i.id in (ARM_INS_TBB, ARM_INS_TBH, ARM_INS_IT): text[a] = f'{i.mnemonic} {i.op_str}'
        elif is_adr(i) or '[pc, #' in i.op_str:
            t = pc_target(i); reg = i.op_str.split(',')[0]; adr = is_adr(i)
            m = 'adr' if adr else i.mnemonic.split('.')[0]
            low = reg in ('r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7')
            if i.id == ARM_INS_LDRD: reg = i.op_str.split(', [')[0]
            elif i.size == 4 and low and 0 <= t - ((a + 4) & ~3) <= 1020 and t % 4 == 0: m += '.w'
            elif i.size == 4 and adr: m += '.w'
            if a in I.biased: s = I.biased[a]; ref = f'{label(s)} - {s - t}'
            elif t & 1 and t & ~1 in ins: ref = label(t & ~1) + ' + 1'
            elif t in words or t in tables or t == offsets: ref = label(t)
            else:
                s = [s for s, e in tables.items() if s <= t < e]
                if not s: raise SystemExit(f'{a:08x} points at {t:08x}, which is not a known constant')
                ref = f'{label(s[0])} + {t - s[0]}'
            text[a] = f'{m} {reg}, {ref}'
        else: plain.append(a)
    text.update(choose_spelling(plain))
    for a, t in jumps.items():
        for x in t[0]: label(x)
    vec = [f'0x{w32(BASE):08x}'] + [pointer(v) if v else '0' for v in vectors]
    tail = {a: pointer(w32(a)) for a in range(CODE_END + 3 & ~3, SCATTER, 4) if BASE <= w32(a) < END}      # pointers in the tables
    start_values = [pointer(v) for v, in struct.iter_unpack('<I', values[:len(values) & ~3])]
    if len(values) % 4: raise SystemExit('starting values do not end on a word')
    word = {l: pointer(w32(l)) for l in words}
    head = [pointer(w32(HEADER + k)) for k in range(0, HEADER_END - HEADER, 4)]
    handlers = [pointer(scatter[k] | 1).replace(' + 1', '') for k in (3, 7)]

    o = [f'@ KingSong S16 Pro {I.part} {I.version}, as source. Made by tools/disassemble.py; build with tools/build_firmware.py.',
         '@ This is KingSong\'s program in another form: do not publish it.',
         '@ F_ function, L_ jump target, C_ constant, D_ table. The number is the address in the original file.',
         '.syntax unified', f'.cpu {I.cpu}', '.thumb', *MACROS, '.section .text', '.balign 4', '', '@ Interrupt vectors', '.global image_start', 'image_start:']
    o += [f'    .word {v}' for v in vec]
    # Write the bytes from a to e as numbers
    def data(a, e, size):
        for k in range(a, e, 16 // size * size):
            n = min(e, k + 16) - k
            v = [int.from_bytes(b[x - BASE:x - BASE + size], 'little') for x in range(k, k + n, size)]
            o.append(f'    .{ {1: "byte", 2: "short", 4: "word"}[size] } ' + ', '.join(f'0x{x:0{size * 2}x}' for x in v))
    # Write the label for this address, if something points here
    def put_label(a):
        if a in names: o.append('')
        if a in labels: o.append(labels[a] + ':'); placed.add(a)
    unexplained = []
    placed, a, previous = set(), I.vectors_end, 'code'
    while a < CODE_END:
        kind = owner.get(a)
        if kind is None:                              # padding: must be filler up to the next aligned thing
            e = a
            while e < CODE_END and e not in owner: e += 1
            fill = b[a - BASE:e - BASE]; follows = owner.get(e)
            size = 4 if e % 4 == 0 and e - a >= 2 or e - a == 3 else 2
            if len(fill) >= size or fill not in (b'\0', b'\0\0', b'\0\xbf'): unexplained.append(f'{a:08x}: {fill[:40].hex()} ({len(fill)})')
            o.append(f'    .balign {size}, 0' if fill != b'\0\xbf' else f'    .balignw {size}, 0xbf00'); previous = 'padding'; a = e; continue
        if kind in ('word', 'scatter offsets') or a in tables and a % 4 == 0:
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
            t, before, entry, n = next(jumps[x] for x in (a - 4, a - 2) if x in jumps)
            lines = [t[k:k + 8] for k in range(0, len(t), 8)]
            o.append('1:')
            for k, x in enumerate(lines): o.append('    ' + (before if k == 0 else before.split()[0] + ' ') + ', '.join(entry.format(label(y)) for y in x))
        elif kind == 'table': e = tables[a]; data(a, e, 2 if e - a > 128 and a % 2 == 0 and (e - a) % 2 == 0 else 1); n = e - a
        previous = kind; a += n
    o += ['', '@ Pictures, fonts and other tables']
    cuts = sorted({CODE_END, SCATTER} | {x for x in labels if CODE_END <= x < SCATTER})
    for s, e in zip(cuts, cuts[1:]):
        put_label(s)
        for k in sorted(x for x in tail if s <= x < e):
            if k < s: raise SystemExit(f'pointer {k:08x} is cut by a label')
            data(s, k, 1); o += [] if previous == 'pointer' and k == s else ['    .balign 4']
            o.append(f'    .word {tail[k]}'); s = k + 4; previous = 'pointer'
        data(s, e, 1); previous = 'data'
    o += ['', '@ Start-up copy table: from, to, bytes, routine', '    .balign 4', 'copy_table:',
          f'    .word ram_values, ram_start, ram_size, {handlers[0]}',
          f'    .word image_end, 0x{scatter[5]:08x}, 0x{scatter[6]:x}, {handlers[1]}', 'copy_table_end:', '.global ram_values', 'ram_values:', '',
          '@ Starting values of RAM. build_firmware.py packs them and puts them behind the copy table.',
          f'@ They must keep their size: 0x{scatter[5]:08x} is where the variables that start at zero begin.',
          '.section .ram, "aw"', 'ram_start:']
    for k in range(0, len(start_values), 4): o.append(f'    .word {", ".join(start_values[k:k + 4])}   @ {scatter[1] + 4 * k:08x}')
    o += ['.equ ram_size, . - ram_start', '']
    if unexplained: raise SystemExit('unexplained bytes:\n' + '\n'.join(unexplained))
    lost = set(labels) - placed
    if lost: raise SystemExit('labels in the middle of something: ' + ', '.join(f'{x:08x}' for x in sorted(lost)))
    out.parent.mkdir(parents=True, exist_ok=True); out.write_text('\n'.join(o))
    print(f'{I.part} {I.version}: {len(ins)} instructions, {len(words)} constants, {len(jumps)} jump tables, {len(labels)} labels, '
          f'{sum("_" in v for v in start_values)} pointers in starting values')


if __name__ == '__main__':
    main()
