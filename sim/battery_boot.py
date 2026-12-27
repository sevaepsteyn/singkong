"""What KingSong's battery program 2.19 does from power-on in the boot probe, for the simulator's battery chip to be compared with.

Usage: .venv/bin/python -m sim.battery_boot [--check]
Runs the program in Unicorn on the probe's chip (sim/battery.py), with every device around the chip silent, and writes
sim/engine/test/battery-boot.json: the pins as the program sets them up, which it drives and reads, its serial lines' speeds, the
converter's inputs, its settings in the data flash after 1.5 s (length and SHA-256 only), the pages of flash it writes at a
first and at a second start, its replies to
the controller's four requests, as pack 1 on the fast line and as pack 2 on the slow one, and what the bootloader sends when it runs alone.
With --check nothing is written: exits with 1 if the file differs from what the probe gives now. About a minute.
"""
import collections, hashlib, json, sys
from unicorn import UC_HOOK_MEM_WRITE
from sim.battery import R, probe_of
from sim.pack_frames import request

OUT = R / 'sim/engine/test/battery-boot.json'
COMMANDS = (0x42, 0x44, 0xC1, 0xC2)
START, GAP = 36_000_000, 12_000_000                   # instructions before the first request (1.5 s) and after each (0.5 s)
SECOND = b'\xa5'                                     # stands before every frame on the slow line


# A request as pack 2 gets it on the slow line
def second(command):
    body = '250246%02XE00201' % command
    return SECOND + ('~%s%04X\r' % (body, -sum(body.encode()) & 0xFFFF)).encode()


# The replies on one serial unit to the four requests, each as hexadecimal text, and the probe as it stood before the first
def replies(unit, ask):
    p = probe_of('2.19'); p.run(START); out, settings = {}, bytes(p.u.mem_read(0x8500000, 0x1000))
    for command in COMMANDS:
        p.sent[unit].clear(); p.receive(unit, ask(command)); p.run(GAP); out['%02X' % command] = bytes(p.sent[unit]).hex()
    return out, settings, p


# How often the program writes to each 512-byte page of its flash in 1.5 s, an erase counted as one write: at its first start, and at a
# second one with both flashes as the first left them
def lives():
    out, kept = [], []
    for _ in range(2):
        p, pages = probe_of('2.19'), collections.Counter()
        for at, held in kept: p.fill(at, held)
        p.u.hook_add(UC_HOOK_MEM_WRITE, lambda u, access, at, size, value, _: pages.update(['%08x' % (at & ~0x1FF)]), begin=0x8000000, end=0x8500FFF)
        p.run(START); out.append(dict(sorted(pages.items())))
        kept = [(at, bytes(p.u.mem_read(at, size))) for at, size in ((0x8000000, 0x40000), (0x8500000, 0x1000))]
    return out


# Everything the file holds
def record():
    fast, settings, p = replies(1, request); slow, _, _ = replies(0, second)
    boot = probe_of('boot'); boot.run(24_000_000)
    return {'pins': p.modes(), 'driven': sorted(p.driven), 'read': sorted(p.looked), 'speeds': [round(p.speed(n)) for n in (0, 1)],
            'inputs': sorted(p.inputs), 'settings': {'bytes': sum(b != 0xFF for b in settings), 'sha256': hashlib.sha256(settings).hexdigest()},
            'lives': lives(), 'fast': fast, 'slow': slow, 'boot': bytes(boot.sent[1]).hex()}


if __name__ == '__main__':
    now = record()
    if '--check' in sys.argv:
        same = OUT.exists() and json.loads(OUT.read_text()) == now
        print('the same' if same else 'DIFFERENT'); sys.exit(0 if same else 1)
    OUT.write_text(json.dumps(now, indent=1) + '\n'); print('wrote', OUT.relative_to(R))
