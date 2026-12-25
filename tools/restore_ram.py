"""Rebuild the RAM an image sets up at startup, and list its named parameters (controller only).

Usage: .venv/bin/python tools/restore_ram.py <image.bin> <output_dir> [base address, default 0x8008000]
Runs only the image's own data-copy routines in an emulator (unicorn). No hardware access.
Writes ram.bin and params.json.
"""
import json, pathlib, re, struct, sys
from unicorn import Uc, UcError, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS
from unicorn.arm_const import *

BASE = int(sys.argv[3], 16) if len(sys.argv) > 3 else 0x8008000
RAM, RAMSZ = 0x20000000, 0x20000


def scatter(b):
    """Find the ARM linker's region table: (source, dest, size, handler) entries."""
    best = []
    for o in range(0, len(b) - 15, 4):
        rows = []
        p = o
        while p + 16 <= len(b):
            s, d, n, f = struct.unpack_from('<4I', b, p)
            if not (BASE <= s <= BASE + len(b) and RAM <= d < RAM + RAMSZ and 0 < n < RAMSZ
                    and BASE <= f < BASE + 0x2000):
                break
            rows.append((s, d, n, f)); p += 16
        if len(rows) > len(best):
            best = rows
    return best


# Run the program's own start-up copy routines and return the memory they fill in
def restore(b):
    rows = scatter(b)
    if not rows:
        raise SystemExit('no startup data table found')
    u = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    u.mem_map(0x8000000, 0x80000); u.mem_write(BASE, b); u.mem_map(RAM, RAMSZ)
    for s, d, n, f in rows:
        for r, v in ((UC_ARM_REG_SP, RAM + RAMSZ - 0x100), (UC_ARM_REG_LR, 0x8070001),
                     (UC_ARM_REG_R0, s), (UC_ARM_REG_R1, d), (UC_ARM_REG_R2, n)):
            u.reg_write(r, v)
        u.emu_start(f | 1, 0x8070000, count=2000000)
        assert u.reg_read(UC_ARM_REG_PC) == 0x8070000, 'copy routine did not return'
    return rows, bytes(u.mem_read(RAM, RAMSZ))


def params(b, ram):
    """Named parameter table: value address, metadata (width in byte 1), name pointer, name length/flags."""
    out = []
    for o in range(0, len(b) - 15, 4):
        a, m, p, q = struct.unpack_from('<4I', b, o)
        n = q & 255
        if 1 < n < 40 and BASE <= p < BASE + len(b) - n and (RAM <= a < RAM + RAMSZ or 0x8000000 <= a < 0x8080000):
            t = b[p - BASE:p - BASE + n]
            w = (m >> 8) & 255
            if re.fullmatch(rb'[A-Za-z_][\w\[\]\.]*', t) and w in (1, 2, 4, 8, 12, 16):
                v = None
                if a >= RAM and w <= 4:
                    v = int.from_bytes(ram[a - RAM:a - RAM + w], 'little', signed=True)
                out.append(dict(record=hex(BASE + o), name=t.decode(), address=hex(a), width=w,
                                meta=hex(m), flags=hex(q), writable=bool(q >> 8 & 255), startup_value=v))
    return out


if __name__ == '__main__':
    b = pathlib.Path(sys.argv[1]).read_bytes(); out = pathlib.Path(sys.argv[2]); out.mkdir(parents=True, exist_ok=True)
    rows, ram = restore(b); p = params(b, ram)
    (out / 'ram.bin').write_bytes(ram); (out / 'params.json').write_text(json.dumps(p, indent=1) + '\n')
    print([tuple(map(hex, r)) for r in rows], len(p), 'parameters')
