"""The replies of KingSong's display program (1.13) to the controller's messages, for the simulator's display.

Usage: .venv/bin/python -m sim.display_frames [--check]
Runs the display program in the emulator (tools/display_model.py): one message in, one pass of its main loop, then reads
the reply it has queued for the next transfer. Writes them to sim/engine/test/display-frames.json. The simulator's own
display (sim/engine/display.js) must build the same bytes. With --check nothing is written: exits with 1 if the file
differs from what the program queues now.
"""
import json, pathlib, sys

R = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(R / 'tools'))
import display_model                                 # noqa: E402

OUT = R / 'sim/engine/test/display-frames.json'
QUEUE = 0x200000A4                                   # four replies of 21 bytes; the first 15 are filled in (function 08008028)
# One message of each type the simulator's display answers: live status, update progress, light settings, version query
MESSAGES = {'01': [1, 2, 25, 80, 80], '02': [2, 0, 0x81, 0x82], '09': [9, 0, 1, 2, 3], '23': [0x23]}


# What the display program queues: {type: [the controller's 21 bytes, the 15 bytes of the reply], ...}, all in hexadecimal
def frames():
    out = {}
    for kind, data in MESSAGES.items():
        display = display_model.Display()
        message = display_model.make_frame(data) + b'\0\0'
        display.receive(message); display.call(display_model.MAIN_PASS)
        out[kind] = [message.hex(), bytes(display.u.mem_read(QUEUE, 15)).hex()]
    return out


if __name__ == '__main__':
    now = frames()
    if '--check' in sys.argv:
        same = OUT.exists() and json.loads(OUT.read_text()) == now
        print('the same' if same else 'DIFFERENT'); sys.exit(0 if same else 1)
    OUT.write_text(json.dumps(now, indent=1) + '\n'); print('wrote', OUT.relative_to(R))
