# Progress: suspension

Branch `suspension`, worktree `worktrees/suspension`, made from main at `66102a1` on 2026-12-26.

## Goal
Fuller suspension in the simulator (the owner: "full suspension support", "suspension with its adjustments", "suspension
should move, maybe we'll have a suspension display widget as well"): a model nearer the S16 Pro's real suspension, its
adjusters in the page, a display of what it does, and bumps that reach the ride.

## Plan
Not written yet. It will be `docs/suspension-plan.md`.

## Done
Nothing yet.

## Being done now (2026-12-26 18:20 PST)
Reading the existing suspension code and the page, and looking up what public sources say about the S16 Pro's suspension,
to write the plan.

## Next
Commit the plan, then build the stages that do not wait for the owner's answers.

## Open or not checked
Everything. Nothing was tested on a wheel.

## Where things are
- `sim/engine/suspension.js`, `sim/engine/test/suspension.test.js`: the simple model this branch starts from.
- `sim/engine/rider.js`, `sim/engine/wheel.js`: the rider and the balancing physics.
- `sim/web/`: the page; `gauge.js` is the travel bar, `worker.js` steps the suspension.
- Last `verify.py`: not run on this branch yet. Main's last full run: 82 checks passed on 2026-12-26.
