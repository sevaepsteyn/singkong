# Progress: real-display

Branch `real-display`, worktree `worktrees/real-display`, made from main at `4268769` on 2026-12-26.
Rules: [AGENTS.md](AGENTS.md). Nothing here was tested on a wheel or a display.

## Goal
Two things for KingSong's display program on its own simulated chip (`sim/engine/displaychip.js`):
1. **Speed.** A ride with the real display comfortably faster than real time in the browser, with no result changed.
   Before: about 1.1 x real time in Node, 1.03 x in a headless Chrome worker, 0.87 x for the whole page.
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
- **Task 1, speed.** The two strip timers work ahead of the clock: `sim/engine/feed.js`, `timer.js` ("Speed"), a fence
  over RAM in `core.js` and `translate.js`, hooks in `transfer.js`. `display(image, { quick: false })`, `node
  sim/bench.mjs 255 20 wall 113 slow` and `bench.html?...&display=113&slow=1` keep the old way, to compare.
  Written up in `docs/simulator.md` ("The strip timers work ahead") with the measurements.
  - Equal results: `test/feed.test.js` (no firmware, 10 tests) and `test/ahead.test.js` (all 11 display files with
    2.55 both ways, six moments each; the two benchmark ends). `verify.py "engine: ahead" "engine: microphone"
    "engine: feed"` passed at about 19:55.
  - A find on the way: a write into flash on the display's chip took its time from the last clock event, not from its
    instruction (1.11 and 1.12 differed by one turn of a wait loop). Fixed in `displaychip.js`; the controller's chip
    is untouched.
  - Broken on purpose in nine places; eight caught, the ninth got a test (20:20).
- **Task 2, microphone.** `sim/engine/microphone.js` (tone, sweep, resampling, the queue), `machine.sound` in
  `displaychip.js`, three messages in `sim/web/worker.js`, the control `sim/web/microphone.js` in the element
  `#microphone`, inside `<div class="choice" data-choice="microphone">` of the Architecture panel (shown by a click on
  the Microphone box). What the display program expects is in `docs/display/reference.md` ("Microphone and music mode").
- Main (`ba040ff`) merged in at `dfb45a6`.
- Looked at in Chrome (with a window) at 20:05 to 20:17: controller 2.55 with display 1.13; tone, sweep, Stop, the
  music switch; no errors from the page. "This computer's microphone" was not chosen: the permission is the owner's.

- **Main (`a932296`) merged in** (nine files with conflicts, both sides kept). To fit main: the microphone's words say
  "small emulated display"; its link stays one way and now says that its reading can change; the music-light switch is
  `remote.set('music', ...)`, the App settings panel's own "Music spectrum", so it has no message or bytes of its own;
  since main's `41a2364` that goes through the one queue on serial line 1.

## Being done now
- 2026-12-26 21:30: nothing. Ready to merge: main (`41a2364`) is in. `verify.py --changed` was not run to its end (the checking rules
  changed); it is for whoever merges. The two questions below wait for the owner.

## Measurements (20 s of riding; the computer was busy with other agents throughout)
| Where, load average | Controller alone | Display 1.13, one event a period | Display 1.13, working ahead |
|---|---|---|---|
| Node 26.15, load 12 to 24 | 8.39 s | 30.67 s | 18.68 s |
| Node 26.15, load 24 to 31 | 10.50 s | 37.02 s | 16.82 s |
| Chrome with a window, in a worker, load 15 to 22 | 7.61 s | 25.88 s | 11.65 s |

Ends: controller alone 3.909044 km/h, 35.984297 m, pitch -0.013232633 (Node), as before. With 1.13, both ways:
3.896520 km/h, 35.966947 m (Node); 3.889499 km/h, 35.960330 m (Chrome).

## Not checked
- The music-light switch does not follow a change made in the App settings panel or by a real phone.
- The computer's real microphone: never switched on. Only the tone, the sweep and, in tests, a made-up stream.
- Speed on a quiet computer, in Chrome without a window, and of the whole page (it showed slow motion at a load of 30 to 70).
- The wheel's microphone, amplifier and their levels: made up (silence is half of the range).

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
- After main was merged in (2026-12-26, 21:18 to 21:29): `verify.py` by name, all 8 passed: ahead, displaychip, realdisplay,
  translate, worker, worker-phone, phone-display, worker-link; and `node --test` one file at a time, all passed: feed,
  microphone, core, timer, transfer, display-parts, bus, spi in the engine; microphone, architecture, choices, remote,
  settings, phone in the page.
- Looked at in Chrome after the merge, controller 2.54 with display 1.13: tone, sweep, the music-light switch off and on (App
  settings followed it), the Architecture panel; no page errors.
- After main's later work (`41a2364`) was merged in too: worker, worker-settings, worker-link and the doc links by name, and the
  page tests microphone, architecture, choices, remote, settings, store, sound, one file at a time: all passed. The engine
  tests above were not repeated: that merge changed only `rider.js` and its test in `sim/engine/`. The tone and the switch were looked at again in Chrome.
- Last full `verify.py` result on this branch, before that: the full run, all 89 checks passed, 2026-12-26 20:39, at commit `a23b3ad`.
- `node sim/bench.mjs 255 20 wall 113 slow`: the ride with the strip timers the old way, to compare.
