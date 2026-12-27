# Progress: code-reading

Branch `code-reading`, worktree `worktrees/code-reading`, main at `5a61f83` merged in on 2026-12-27.
**Finished (2026-12-27), ready to merge:** how fast the controller takes its tilt-back away again (the owner: "it feels a bit off now ... let's read
the code"). On the page 2.55's pedals were still about 8° back at a standstill and came level at about 0.5° a second.

## Plan
1. Read 2.55 `080183c0`: target, ramp in and out, what they depend on, which other tilts share it. Compare 2.37, 2.50, 2.54.
2. Run the function alone in the emulator, then compare with a simulated ride that stops.
3. Say whose doing the slow return is; fix only what is in the engine's sensor, board, controller or clock.
4. `docs/controller/reference.md`, `overview.md`, a repeatable check.

## Done (2026-12-27)
- Read `080183c0` and the same function in 2.37, 2.50, 2.54; the return run alone in all 20: the slow return is the program's own.
- Logged a page ride: the program's tilt fell at the table's rates with a true speed. Found on the way: it learns slow turning at a standstill as gyro drift
  and ends about 1.3° past level; the program's own too, `sim/engine/test/drift.test.js`.
- Nothing in the engine, the wheel, the rider or the worker needed a change. Docs: `reference.md`, `overview.md`, `tilt-back.md`, `simulator.md`.

## Now
Nothing in progress. `verify.py --changed` passed with main at `5a61f83` merged in: 13 checks, 6 of them remembered from the same files.
