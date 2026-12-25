"""Pack and unpack the starting values of RAM the way Arm's linker does.

Usage: .venv/bin/python tools/ram_values.py        packs the values of every file again and compares: must be identical
The packed data is a list of steps: some plain bytes, then either a run of zeros or a repeat of earlier bytes.
"""
import struct, sys
from images import R


def unpack(p, size):
    """Return the values, and how many packed bytes were used."""
    i, out = 0, bytearray()
    while len(out) < size:
        head = p[i]; i += 1
        plain, run = head & 7, head >> 4
        if plain == 0: plain = p[i]; i += 1
        if run == 0: run = p[i]; i += 1
        out += p[i:i + plain - 1]; i += plain - 1
        if head & 8:
            back = p[i]; i += 1
            for _ in range(run + 2): out.append(out[-back])
        else: out += bytes(run)
    return bytes(out), i


def pack(d):
    """Greedy: a repeat of 3 or more bytes if that is longer than the run of zeros here, else the zeros, else a plain byte."""
    out, p, start = bytearray(), 0, 0
    # Write one step: the plain bytes waiting since `start`, then a run of zeros, or a repeat from `back` bytes ago
    def step(run, back):
        plain, n = p - start + 1, run - 2 if back else run
        out.append((plain if plain < 8 else 0) | (8 if back else 0) | (n if n < 16 else 0) << 4)
        if plain >= 8: out.append(plain)
        if not 0 < n < 16: out.append(n)
        out.extend(d[start:p])
        if back: out.append(back)
    while p < len(d):
        zeros = 0
        while p + zeros < len(d) and zeros < 255 and d[p + zeros] == 0: zeros += 1
        length = back = 0
        for b in range(1, min(p, 255) + 1):
            k = 0
            while p + k < len(d) and k < 255 and d[p + k - b] == d[p + k]: k += 1
            if k > length: length, back = k, b
        if length >= 3 and length > zeros: step(length, back); p += length; start = p
        elif zeros: step(zeros, 0); p += zeros; start = p
        else:
            p += 1
            if p - start == 254: step(0, 0); start = p
    if start < p: step(0, 0)
    return bytes(out)


def copy_table(b, base):
    """The linker's start-up table, just before the packed values: from, to, size, routine; twice (values, then zeros)."""
    for o in range(len(b) - 32, -1, -4):
        w = struct.unpack_from('<8I', b, o)
        if w[0] == base + o + 32 and w[1] >> 16 == w[5] >> 16 == 0x2000 and base < w[3] < base + 0x1000 and w[0] < w[4] <= base + len(b) \
                and 0 < w[2] < 0x8000: return w


if __name__ == '__main__':
    same = other = wrong = 0
    for part, base, pattern in (('controller', 0x8008000, '*-decrypted.bin'), ('bms', 0x8003000, '*.bin'), ('display', 0x8004000, '*.bin')):
        for f in sorted((R / 'firmware' / part).glob(pattern)):
            b = f.read_bytes(); w = copy_table(b, base)
            if not w: other += 1; continue
            packed = b[w[0] - base:w[4] - base]; values, used = unpack(packed, w[2])
            if pack(values) == packed[:used] and not any(packed[used:]) and len(packed) - used < 4: same += 1
            else: wrong += 1; print('differs:', f.name)
    print(f'{same} files identical after unpacking and packing, {wrong} different; {other} do not have this table')
    sys.exit(1 if wrong or not same else 0)
