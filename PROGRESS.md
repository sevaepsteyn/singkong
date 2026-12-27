# Progress: crash-physics

Worktree `worktrees/crash-physics`, branch `crash-physics`, made from main at `a6a1a58`.

**Goal (the owner's words):** "improve the crash physics, the rider should fall relatively realistically and the unicycle should do
the same, sometime i've seen unicycles flip before they stop for example".

## Plan
1. `sim/engine/crash.js`: from the moment the wheel goes over, a rigid body that tips, bounces, slides, may go end over end, and comes to rest on a side; the tyre's
   spin and the motor (or its cut) act on it. The controller program's sensors read it. Tests first, with results worked by hand.
2. The rider: runs it out when slow; goes down, slides and stops when fast.
3. The page: draws both, the camera follows, the banner says what happened when it is over.
4. Docs: `docs/simulator.md`, sources from 150 on.

## State
- 2026-12-27 02:30: **ready to merge.** Steps 1 to 4 are built and written up, with main as of bba418c (the new wheel drawing) merged in. `verify.py --changed` passed: 53 checks. Nothing is being done now. Main as of 0db7756 (Shift-lean, Readings, Memory cards) was merged in after that; only the touched web tests were run on it, so `--changed` is due once more at the merge.

## Where things are
- Engine: `sim/engine/crash.js` (wheel), `sim/engine/faller.js` (rider); hooks in `wheel.js` (`crash`: `speed`, `step`, `#down`, `sensor`).
- Page: `sim/web/fallen.js`; small edits in `worker.js` (`state`, `handle`, `step`, `begin`, the words), `scene.js` (`draw`: groups, view, shades), `app.js` (`dress`, `frame`, one reading).
- Tests: `sim/engine/test/crash.test.js`, `crashride.test.js` (with `crash-jobs.js`), `sim/web/test/crash.test.js`.
- Docs: `docs/simulator.md` "A crash", `docs/controller/reference.md` "What simulated rides showed", sources [150] to [152].

## Open
- Only 2.55 was run through a crash. Nothing was compared with a real fall; the number of flips hangs on a made-up figure.
