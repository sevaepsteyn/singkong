"""The replies of KingSong's battery program (2.19) to the controller's four requests, for the simulator's battery pack.

Usage: .venv/bin/python -m sim.pack_frames [--check]
Runs the battery program in the emulator (tools/battery_link.py) with its memory as at power-on, so every reading is zero,
and writes what it sends to sim/engine/test/pack-frames.json. The simulator's own pack (sim/engine/pack.js) must build the
same bytes. With --check nothing is written: exits with 1 if the file differs from what the program sends now.
"""
import json, pathlib, sys

R = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(R / 'tools'))
import battery_link                                  # noqa: E402

OUT = R / 'sim/engine/test/pack-frames.json'


# One request in the battery's message format: command 46 and a sub-command, no data
def request(command):
    body = '250146%02XE00201' % command
    return ('~%s%04X\r' % (body, -sum(body.encode()) & 0xFFFF)).encode()


# What the battery program sends: {'requests': {command: [request, reply as pack 2]}, 'status': {fault or 'healthy': message as pack 1}}
def frames():
    battery = battery_link.Battery()
    out = {'requests': {}, 'status': {'healthy': battery.status().decode()}}
    for command in (0x42, 0x44, 0xC1, 0xC2):
        battery.sent = []; battery.receive(request(command))
        out['requests']['%02X' % command] = [request(command).decode(), battery.sent[-1].decode()]
    for flag, name in battery_link.FAULTS.items(): out['status'][name] = battery.status(flag).decode()
    return out


if __name__ == '__main__':
    now = frames()
    if '--check' in sys.argv:
        same = OUT.exists() and json.loads(OUT.read_text()) == now
        print('the same' if same else 'DIFFERENT'); sys.exit(0 if same else 1)
    OUT.write_text(json.dumps(now, indent=1) + '\n'); print('wrote', OUT.relative_to(R))
