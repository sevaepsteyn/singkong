# Progress: real-display

Branch `real-display`, worktree `worktrees/real-display`, made from main at `4268769` on 2026-12-26.
Rules: [AGENTS.md](AGENTS.md). Nothing here was tested on a wheel or a display.

## Goal
Two things for KingSong's display program on its own simulated chip (`sim/engine/displaychip.js`):
1. **Speed.** A ride with the real display comfortably faster than real time in the browser, with no result changed.
   Today: about 1.1 x real time in Node, 1.03 x in a headless Chrome worker, 0.87 x for the whole page.
2. **Microphone.** The page may feed the computer's microphone (or a built-in test tone) to the display chip's
   microphone input, so that the display program's music mode reacts. Off by default; asked for only when switched on.

## Plan
1. Measure where the time goes with the real display (Node; headless Chrome worker if it can be started).
2. Strip timers 1 and 3: work a strip frame out when it is needed in place of an event for every round; fall back to
   event by event for anything the shortcut does not cover. Then the next largest cost, if any.
3. Prove equality as `translate.test.js` does: the same ride with and without each shortcut, byte for byte, on all 11
   display files with 2.55; `node sim/bench.mjs 255 20` must still end at 3.909044 km/h, 35.984297 m, pitch -0.013232633.
4. Microphone: read and run the display program to find what it expects (input, bias, range, rate) and how music mode
   is switched on; write it in `docs/display/reference.md`.
5. Pure modules with tests first (resampling, scaling to converter counts, test tone); the page's control, indicator
   and stop; the worker's input; the Architecture panel's microphone box ("yours" when listening, "fixed" otherwise).
6. Docs, full `verify.py --jobs 8`, a look in Chrome, report.

## Done
- 2026-12-26 18:02: this file replaced with the branch's own notes.
- 2026-12-26 18:20: measured. With display 1.13 nearly all the extra time was the two strip timers' clock events
  (2.9 million a second on the display's clock, against 0.1 million now), which also cut the processor's runs into
  pieces of about 22 instructions.
- 2026-12-26 18:25: the strip timers work ahead of the clock: `sim/engine/feed.js`, `timer.js` ("Speed"), a fence over
  RAM in `core.js` and `translate.js`, hooks in `transfer.js`. `display(image, { quick: false })` keeps the old way.
  `node sim/bench.mjs 255 20 wall 113` took 10.5 s where it took 18 to 25 s (the computer was busy both times), and ends
  on the same numbers; `... 113 slow` runs the old way.
- Tests written: `sim/engine/test/feed.test.js` (no firmware: hand-worked times, 200 made-up programs both ways, the
  fence) passes; `sim/engine/test/ahead.test.js` (all 11 display files with 2.55 both ways, the two benchmark ends).

## Being done now
- 2026-12-26 18:30: `verify.py ahead feed` is running (it waits its turn). Meanwhile: reading the display program for
  what it expects of the microphone and how music mode is switched on (step 4).

## Next
Steps 2 to 6 above.

## Open, or not checked
- Where the four strips sit on the wheel: not known; the 3D wheel shows their average colour. To be left unless
  something better can be shown and marked as our own layout.
- `sim/engine/display.js`'s reply timing is not to be changed (the owner has not decided). No battery work here.

## Where things are
- Display chip: `sim/engine/displaychip.js`, `rig.js`, `leds.js`, `timer.js`, `transfer.js`, `converter.js`, `spi.js`.
- Page: `sim/web/` (`worker.js`, `real.js`, `app.js`, `architecture.js`, `counters.js`).
- Benchmarks: `node sim/bench.mjs 255 20` (controller alone), `node sim/bench.mjs 255 20 wall 113` (with display 1.13),
  `sim/web/bench.html?version=255&seconds=20&display=113` (a browser worker).
- Checks: `.venv/bin/python tools/verify.py --changed`; the full run `.venv/bin/python tools/verify.py --jobs 8`.
- Last `verify.py` result on this branch: none yet (main's last full run passed, 82 checks, 2026-12-26).
