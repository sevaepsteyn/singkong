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
- 2026-12-26, about 18:10: measured. With display 1.13 nearly all the extra time was the two strip timers' clock events
  (2.9 million a second on the display's clock, against 0.1 million now), which also cut the processor's runs into
  pieces of about 22 instructions.
- 2026-12-26, about 18:20: the strip timers work ahead of the clock: `sim/engine/feed.js`, `timer.js` ("Speed"), a fence over
  RAM in `core.js` and `translate.js`, hooks in `transfer.js`. `display(image, { quick: false })` keeps the old way.
  `node sim/bench.mjs 255 20 wall 113` took 10.5 s where it took 18 to 25 s (the computer was busy both times), and ends
  on the same numbers; `... 113 slow` runs the old way.
- Tests written: `sim/engine/test/feed.test.js` (no firmware: hand-worked times, 200 made-up programs both ways, the
  fence) passes; `sim/engine/test/ahead.test.js` (all 11 display files with 2.55 both ways, the two benchmark ends).

## Being done now
- 2026-12-26 20:00: `verify.py --changed` is running (nearly every engine test, since `core.js` changed). Then the
  docs for both tasks, a look in Chrome, the measurements, the full verify.

## Done since the pause
- Main (`ba040ff`) merged in.
- **The equality test passes on all 11 display files** (`verify.py ahead`, 99 s). It first failed on 1.11 and 1.12, and
  that was a find: a write into flash took its time from the last clock event, not from its instruction, so the wait
  for it depended on how often the clock had events. Fixed in `displaychip.js` for the display's chip only (the
  controller's is untouched).
- **Microphone, built:** `sim/engine/microphone.js` (tone, sweep, resampling, the queue; tests first in
  `test/microphone.test.js`), `machine.sound` in `displaychip.js`, the worker's three messages, the page's control
  `sim/web/microphone.js` in the Architecture panel's `.choice` div of the microphone's box, with its tests.
  Run with 2.55 and 1.13: music mode is on as the wheel comes (message byte 13 bit 1); a tone of 1 % of the range
  starts it; the 16 columns are the bands of 156 Hz from 156 to 2,500 Hz; phone command `7D` with 0 switches it off.

## Where it stood at the pause of 18:31
- **Task 1 (speed) is built but not fully checked.** Committed: `sim/engine/feed.js` (new), `timer.js`, `transfer.js`,
  `core.js`, `translate.js`, `displaychip.js`, `sim/bench.js`, `sim/bench.mjs`, the tests `feed.test.js` and
  `ahead.test.js`, and the job `aheadOrNot` in `test/display-jobs.js`.
  - `feed.test.js`: all 9 tests passed when run on their own (`node --test sim/engine/test/feed.test.js`).
  - `ahead.test.js`: its benchmark test passed in an earlier form (both rides ended on the old numbers, and the ride with
    1.13 ended the same with and without working ahead). **Its first test, all 11 display files both ways, has not yet
    run to the end**: the first try failed on a slip in the job's arguments, which is fixed, and the second run was
    stopped for the pause. A scratch run of the same comparison for 1.13 alone (60 moments over 5.6 s) agreed.
  - No `verify.py` run of any kind has passed on this branch yet. The other engine tests were not run after the
    change to `core.js`, `translate.js`, `timer.js` and `transfer.js`.
  - Not done: breaking the new code on purpose to see that the tests catch it; the docs (`docs/simulator.md`
    "The display on its own chip" and "Speed of a ride", `docs/real-parts-plan.md`); a headless Chrome measurement.
- **Task 2 (microphone) is only read into, nothing written.** Read in display 1.13's decompiled code, not yet in docs:
  timer 2's handler `0x080065DC` takes the converter's reading from `0x2000010E`, shifts it right by 4 (0 to 4,095) and
  keeps 64 of them, 9,997 a second, in one of two blocks at `0x200025C8`; `0x08008120` (called from the main task
  `0x08004BD4`) runs a 64-point transform on a block (`0x08004320`), then 16 bands from a start band (at most 15) with
  an automatic gain at `0x20000124` (40 to 1,200); `0x08009934` keeps a slow average of the level at `0x20000160`. No
  bias is taken off before the transform. Message `01` byte 13 bit 1 is "music spectrum on" (already in
  `docs/display/reference.md`). Not yet found: what the controller needs to set that bit (a phone setting?), and what
  levels make the bands move. No page code, no module, no test was written.

## Measurements so far (Node 26.15, the computer busy with other agents: load average 5 to 35)
| | 20 s of ride took | Ends at |
|---|---|---|
| Controller 2.55 alone | 5.57 s (load 5) | 3.909044 km/h, 35.984297 m, pitch -0.013232633 |
| With display 1.13, before | 18.1 s (load 5), 25.5 s (load 5 to 30) | 3.896520 km/h, 35.966947 m, pitch -0.013231594 |
| With display 1.13, strip timers working ahead | 12.9 s, then 10.5 s with the plain-period path (load about 33) | the same |

Clock events on the display's chip fell from 2.9 million a second to 0.1 million; the processor's runs from 1.5 million
a second to 0.1 million. About 33,000 writes a second meet the fence. What is left of the display's cost is mostly its
own instructions: 32 million a second, of which nearly half is the program's idle loop going through its scheduler
(there is no "wait for interrupt" in it to skip). Not measured: a quiet computer, headless Chrome, the page.

## Next three steps
1. `.venv/bin/python tools/verify.py ahead feed`, then `tools/verify.py --changed` (it will run nearly every engine
   test, since `core.js` changed). Fix what fails. Then break `feed.js` and the new parts of `timer.js` on purpose.
2. Measure before and after side by side (`node sim/bench.mjs 255 20 wall 113 slow` is the old way) and in headless
   Chrome (`sim/web/bench.html?version=255&seconds=20&display=113`); write Task 1 up in `docs/simulator.md` and
   `docs/real-parts-plan.md`.
3. Task 2: find how music mode is switched on from the controller's side; pure modules with tests first (resampling to
   9,997 or 42,328 readings a second, scaling to the converter's 0 to 1, a test tone); the worker's input; a small
   self-contained control (its own module, one element with an id, not tied to the Firmware panel's layout: another
   agent is moving that panel's selectors onto the Architecture diagram); the Architecture panel's microphone box.

## Questions for the owner
- The fence adds one test to every store of the display's translated code and a null test to every interpreted RAM
  write on both chips. The controller's translated code is the same text as before. Is that acceptable in `core.js`?
- Is about 2 x real time in Node enough, or should the display's idle loop be looked at next (harder to prove exact)?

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
- `node sim/bench.mjs 255 20 wall 113 slow`: the ride with the strip timers the old way, to compare.
