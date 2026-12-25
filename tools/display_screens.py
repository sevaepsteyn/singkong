"""Make the pictures in docs/display/img: every stage of the display's start, and every message it can show. No hardware access.

Usage: .venv/bin/python tools/display_screens.py [--check]
Boots display 1.13 in the emulator (see boot_display.py), sends one message after another and saves what the pins light up.
--check changes nothing: it compares with the pictures already there and exits with 1 if one differs.
The messages are made up from the format in docs/display/reference.md. White dots: the screen's real colour is not known.
"""
import concurrent.futures, struct, sys, zlib
from boot_display import Board, Canvas, png
from display_model import status
from images import R

OUT = R / 'docs/display/img'
SIZE, WIDTH, HEIGHT = 8, 144, 160                      # one dot; the whole picture


# The message with update progress: battery 1, battery 2, controller, "buP" number
def update(battery_1=0, battery_2=0, controller=None, bms=0):
    return [2, 3, 0, battery_1 | 0x80, battery_2 | 0x80, 0 if controller is None else controller | 0x80, bms, 0, 0, 0, 0, 0, 0, 0, 0]


# A live status message with the lights on. 85% battery and standing still, unless told otherwise
def live(**o): return status(**(dict(screen=3, battery=(86, 84), options=0) | o))


# Which screen to keep, out of all those seen while a message was repeated
def most(shots): return ranked(shots)[0]
def second(shots): return ranked(shots)[1]
def ranked(shots):
    seen = {}
    for s in shots: seen.setdefault(tuple(s[0]), []).append(s)
    return [brightest(v) for v in sorted(seen.values(), key=len, reverse=True)]
def brightest(shots): return max(shots, key=lambda s: sum(map(sum, s[1])))
def fewest(shots): return brightest([s for s in shots if s[0] == min((x[0] for x in shots), key=lambda r: sum(v.bit_count() for v in r))])
def fullest(shots): return brightest([s for s in shots if s[0] == max((x[0] for x in shots), key=lambda r: sum(v.bit_count() for v in r))])


# The scenes of each run: (message, seconds, {picture name: which screen to keep})
SCENES = [
    [(live(), 1.5, dict(standing=most)), (live(percent=False, volts=76), 1.5, {'standing-volts': most}),
     (live(speed=25), 1.5, dict(riding=most)), (live(speed=25, page=1, volts=76), 1.5, {'riding-volts': most}),
     (live(speed=25, page=2, amps=12), 1.5, {'riding-amps': most}), (live(speed=45, icons=0x10), 2, {'speed-warning': brightest}),
     (live(speed=25, icons=0x02), 1.5, dict(braking=brightest))],
    [(live(icons=0x80), 5, {'battery-warning-1': fullest, 'battery-warning-2': fewest}),
     (live(error=26), 6.5, {'error-26': most, 'error-er': second}), (live(error=17), 1.5, {'error-17': most})],
    [(live(icons=0x40), 5, {'stop': lambda shots: next(s for s in ranked(shots) if not s[0][12])}),
     (live(screen=4, icons=0x20), 1.5, dict(locked=most)),
     (live(charging=True), 3, {'charging-1': most}), (live(screen=0, charging=True), 3, {'charging-2': fullest})],
    [(update(battery_1=40, battery_2=40), 1.5, {'update-battery-progress': most}), (update(bms=40), 1.5, dict(bup=most)),
     (update(controller=0), 1.5, dict(aup=most))],
]


# One picture: the screen, and the four light strips under it
def draw(shot):
    rows, strips = shot; c = Canvas(WIDTH, HEIGHT); c.dots(8, 6, rows, size=SIZE)
    for s, strip in enumerate(strips):
        for k in range(80):
            g, r, b = strip[3 * k:3 * k + 3]
            c.dot(8 + 128 * (k + .5) / 80, 140 + 5 * s, 1.2, [min(255, 30 + v) for v in (r, g, b)])
    return c.data


# What is lit now. Nothing, if the display switched off the supply
def lit(board): return (board.screen(), board.strips()) if board.power() else ([0] * 16, [bytes(240)] * 4)


# Start the display and go through the scenes of one run
def play(number):
    scenes, start, starts, pictures = SCENES[number], 3.5, [], {}
    for _, seconds, _ in scenes: starts.append(start); start += seconds
    def controller(t):
        if t < .3: return None
        if t < .52: return live(screen=0 if t < .5 else 1)
        return next((m for (m, _, _), s in zip(reversed(scenes), reversed(starts)) if t >= s), live())
    kept = [[] for _ in scenes]
    for now, board in run(start, controller):
        for k, s in enumerate(starts):
            if s + .4 <= now < s + scenes[k][1]: kept[k].append(lit(board))
    for shots, (_, _, names) in zip(kept, scenes):
        for name, choose in names.items(): pictures[name] = [draw(choose(shots))]
    return pictures


# Run a freshly booted display; gives the time and the board every 10 ms
def run(seconds, controller):
    board = Board()
    for t in board.run(seconds, controller): yield t, board


# The first 4.5 seconds: single stages, and a moving picture
def boot(_):
    stages, pictures, frames = {'boot-1-dark': .4, 'boot-2-first': .8, 'boot-3-ks': 1.5, 'boot-4-16': 2.6, 'boot-5-ready': 4}, {}, []
    controller = lambda t: None if t < .3 else live(screen=0 if t < .5 else 1) if t < .52 else live()
    for k, (t, board) in enumerate(run(4.5, controller)):
        for name, when in stages.items():
            if name not in pictures and t >= when: pictures[name] = [draw(lit(board))]
        if k % 6 == 0: frames.append(draw(lit(board)))
    return pictures | {'boot': frames}


# The pixels of a PNG made by png(), so that a different zlib version does not count as a difference
def pixels(path):
    data, i, out = path.read_bytes(), 8, []
    while i < len(data):
        n, kind = struct.unpack('>I4s', data[i:i + 8]); body = data[i + 8:i + 8 + n]; i += 12 + n
        if kind == b'IDAT': out.append(zlib.decompress(body))
        if kind == b'fdAT': out.append(zlib.decompress(body[4:]))
    return out


def main():
    check, bad, pictures = '--check' in sys.argv, [], {}
    with concurrent.futures.ProcessPoolExecutor(5) as pool:
        for job in [pool.submit(boot, 0)] + [pool.submit(play, n) for n in range(len(SCENES))]: pictures |= job.result()
    for name, frames in pictures.items():
        path = OUT / f'{name}.png'
        if not check: OUT.mkdir(exist_ok=True); png(path, frames, WIDTH, HEIGHT, 60); continue
        want = [b''.join(b'\0' + bytes(f[y * WIDTH * 3:(y + 1) * WIDTH * 3]) for y in range(HEIGHT)) for f in frames]
        if not path.exists() or pixels(path) != want: bad.append(name)
    if check: bad += [p.stem + ' (not made by this script)' for p in OUT.glob('*.png') if p.stem not in pictures]
    print(f'{len(pictures)} pictures ' + ('checked' if check else f'written to {OUT.relative_to(R)}') + (': different: ' + ', '.join(bad) if bad else ''))
    return bool(bad)


if __name__ == '__main__':
    sys.exit(main())
