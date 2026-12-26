# Progress: sim-performance

Branch `sim-performance`, cut from main at `0f67d48`. This file says where the work stands; findings go in `docs/`.

## Goal
Make the JavaScript simulator (`sim/engine/`) fast enough that a live ride in the browser page (`sim/web/`) runs in real
time with margin. The user saw about 0.7 of real time in Chrome on an M4 MacBook Pro. Results of rides must stay
bit-identical: the engine's tests are the guard.

## Plan
1. Measure: a benchmark with the worker's set-up (`sim/bench.js`), for Node (`sim/bench.mjs`) and a browser (`sim/web/bench.html`).
2. Speed up the processor core: hot code in flash is turned into JavaScript functions (`sim/engine/translate.js`),
   `step()` stays as the description and runs everything else.
3. Speed up the machine's loop: do not stop the processor for a change of interrupt mask that changes nothing.
4. Tests for each new mechanism; whole engine test folder; `tools/verify.py` once.
5. Write it up in `docs/simulator.md` and `docs/tools.md`.

## Done
- Benchmark: `sim/bench.js`, for Node (`sim/bench.mjs`) and a browser (`sim/web/bench.html`).
- Hot code in flash is translated to JavaScript functions (`sim/engine/translate.js`); `step()` runs the rest.
- The machine no longer stops the processor for a change of interrupt mask that changes nothing (`core.masked`).
- A shorter search for the next interrupt (`system.js`).
- Result: the benchmark ride of 2.55 ends exactly as before. Node: 1.9 x real time before (quiet computer), 2.8 to 3.2 x
  after (busier computer); side by side about 1.9 times as fast. Headless Chrome 159: 1.6 x before, 3.1 to 3.4 x after.
- Tests added: `test/translate.test.js` (9), one in `machine.test.js`, and the Unicorn cases run through the translator
  in `fuzz.test.js`.
- Tests run, **each file on its own**: all 39 files of `sim/engine/test/` and `sim/web/test/`: 360 tests, none failed.
  (`controller`, `fuzz` and `lockstep` were run again with `.venv` linked in, so nothing was skipped.)
- Written up in `docs/simulator.md` ("Speed of a ride", "Not known") and `docs/tools.md`.

## Doing (2026-12-26 14:16)
- Nothing: the work is finished except for what is owed below. Waiting for the main session.

## Owed
- **The full `tools/verify.py`, and the whole `node --test sim/engine/test/` folder in one run.** The owner asked that
  nobody runs them for now; the main session will say when. Until then this branch is not verified as AGENTS.md asks.

## Open, not checked
- Speed in a real Chrome window with the 3D view was not measured, and nothing was measured on a quiet computer after
  the change. The computer's load average was between 8 and 250 during the work.
- The same benchmark ride ends at a slightly different speed in Chrome 159 (headless) than in Node 26, before and after
  this work: 3.902616 against 3.909044 km/h after 20 s. Cause not looked for.
- A browser that forbids making functions from text falls back to `step()`; not tried in such a browser.
- Ideas not done: most of the remaining time is the call of each translated function (about 3.6 million a second of the
  ride) and the machine's work around interrupts and clock events.

## Where things are
- `sim/bench.js`, `sim/bench.mjs`, `sim/web/bench.html`, `sim/web/bench-worker.js`: the measurement.
- `sim/engine/translate.js`: instructions to JavaScript. `sim/engine/core.js`: `run()` uses it; `translating`, `hot`, `masked`.
- `sim/engine/machine.js`: `core.masked`. `sim/engine/system.js`, `sim/engine/clock.js`: small shortcuts.
- Tests: one file at a time, `node --test sim/engine/test/translate.test.js` and so on.
- The firmware files in `firmware/controller/` and `.venv` are links to the main folder's; git ignores them.
- Last `tools/verify.py`: not run on this branch (see Owed).
