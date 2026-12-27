# Progress: code-reading (engine review, second job on this branch)

Branch `code-reading`, worktree `worktrees/code-reading`, at main `3fd777a` on 2026-12-26.
**State (2026-12-26, 23:35):** 1, 2, 3 and 5 are done and committed; 4 is written, its test over all versions is running.

## Goal
Five points a code review found in `sim/engine/` (the owner's word: "implement these, starting with verify fixes"):

1. Fault: the controller's flash write time is counted from a stale clock (`controller.js`); the display chip has the fix.
2. Fault: the motion sensor can mix bytes from two moments in one message (`sensor.js`).
3. Speed: the converter makes a clock event for every conversion, for results nobody reads (`converter.js`).
4. Speed: the chip goes on running when the wheel is off: model the power latch.
5. Speed: calling translated blocks (`core.js`): measure, keep only what is faster.

The benchmark `node sim/bench.mjs 255 20` ended `3.909044 km/h, 35.984297 m, pitch -0.013232633` before this job.
A speed-up must not change it; a fix of 1 or 2 may, and is then explained in `docs/simulator.md`.

## Done
- 1 and 2: `test/latch.test.js` failed before and passes now. The benchmark's end moved with them:
  **new: `3.885876 km/h, 35.944176 m, pitch -0.013271735`**; with display 1.13: `3.893531 km/h, 35.959417 m, pitch -0.013263277`.
- 3: `converter.js`, "Speed" at its top. 5: `translate.js`, `idle()` and `rounds()`. Both leave the new figures as they are.

## Being done
- 4: `Board` knows what gives the chip power, `machine.cut()`, `clock.cut()`; `test/power.test.js` (`verify.py power`).

## Next
- The figures before and after, in turn on a busy computer; `docs/simulator.md`; `ahead.test.js` holds the old figures.
