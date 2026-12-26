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
- Benchmark written. Baseline in Node 26 on this computer (Apple M4) when it was quiet: a 20 s ride of 2.55 took 10.3 to
  10.6 s, 1.9 x real time, 68 to 70 million instructions a second.
- Translation works and gives the same end state of the benchmark ride as before.

## Doing
- See the commit log: this section is brought up to date at each commit.

## Open, not checked
- The computer has been very busy with other work (load average over 100), so times taken on the wall clock mean little.
  `node sim/bench.mjs 255 20 cpu` counts processor time instead; compare it with the same run of the old code.
- The same benchmark ride ends at a slightly different speed in Chrome 159 (headless) than in Node 26, before any
  change here: 3.902616 against 3.909044 km/h after 20 s. Cause not found.

## Where things are
- `sim/bench.js`, `sim/bench.mjs`, `sim/web/bench.html`, `sim/web/bench-worker.js`: the measurement.
- `sim/engine/translate.js`: instructions to JavaScript. `sim/engine/core.js`: `run()` uses it.
- Tests: `node --test sim/engine/test/` (minutes), `node --test sim/web/test/`.
- Last `tools/verify.py`: not run yet on this branch.
