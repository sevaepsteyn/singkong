# Progress: code-reading (engine review, second job on this branch)

Branch `code-reading`, worktree `worktrees/code-reading`, at main `3fd777a` on 2026-12-26.
**State:** started; nothing changed yet.

## Goal
Five points a code review found in `sim/engine/` (the owner's word: "implement these, starting with verify fixes"):

1. Fault: the controller's flash write time is counted from a stale clock (`controller.js`); the display chip has the fix.
2. Fault: the motion sensor can mix bytes from two moments in one message (`sensor.js`).
3. Speed: the converter makes a clock event for every conversion, for results nobody reads (`converter.js`).
4. Speed: the chip goes on running when the wheel is off: model the power latch.
5. Speed: calling translated blocks (`core.js`): measure, keep only what is faster.

The benchmark `node sim/bench.mjs 255 20` ended `3.909044 km/h, 35.984297 m, pitch -0.013232633` before this job.
A speed-up must not change it; a fix of 1 or 2 may, and is then explained in `docs/simulator.md`.

## Now
Reading the code and confirming each point.
