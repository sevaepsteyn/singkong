# Progress: suspension

Branch `suspension`, worktree `worktrees/suspension`, made from main at `66102a1` on 2026-12-26.

## Goal
Fuller suspension in the simulator (the owner: "full suspension support", "suspension with its adjustments", "suspension
should move, maybe we'll have a suspension display widget as well"): a model nearer the S16 Pro's real suspension, its
adjusters in the page, a display of what it does, and bumps that reach the ride.

## Plan
[docs/suspension-plan.md](docs/suspension-plan.md): what KingSong publishes, what follows from it, what the controller's
program does with up-and-down, seven stages, six questions for the owner.

## Done
- The plan, with sources [90] to [92] in `docs/sources.md` and the finding on the sensor's upright axis in
  `docs/controller/reference.md` (commit `dbaee66`).
- Stage 1, the engine half: `sim/engine/linkage.js` (`Linkage`, `POUND_INCH`, `PUBLISHED`, `DAMPING`,
  `suspended(mass)`), and `Suspension` takes an optional `spring`. `sim/engine/test/linkage.test.js`: 12 tests pass,
  expected values worked by hand; the existing `suspension.test.js` and `rider.test.js` pass. Broken on purpose in six
  places, each caught. `SPRUNG` and `RIDDEN` are not changed, so the test rides are not either.

## Being done now (2026-12-26 19:40 PST)
Resumed by the owner's word. Stage 1's page half: the page's suspension made with `suspended(mass)`, sliders in lb/in and
mm of spring, the readouts, the words in the panel and the Architecture panel, `REST` in `sim/web/model.js`. The Road
choice is being moved to the Scene panel on main by the coordinator: not touched here; main is merged in before the full verify.

## Next three steps
1. **The page on the new model.** `sim/web/worker.js` and `sim/web/app.js`: make the suspension with `suspended(mass)`
   in place of `new Suspension(SPRUNG)`; sliders for the spring in lb/in (sets `suspension.spring.rate`) and the preload
   in mm of spring (`suspension.spring.preload`), sent to the worker as their own message; damping defaults from
   `DAMPING`; readouts of stiffness at the wheel and the shock's movement; the panel's words in `index.html` and the
   suspension part's words in `architecture.js` (now "made-up values, not the S16 Pro's parts": no longer true).
   `sim/web/model.js`: `REST` 0.053 becomes 0.063 (88 mm less 24.6 mm of sag for the default rider), and the tests in
   `sim/web/test/model.test.js` and `view.test.js` that use 0.053 and a rise of 0.08 need 0.063 and 0.088. Not yet
   looked at: whether the stored model file in `sim/web/models/` must be made again when `REST` changes.
2. **Write it down**: a "Suspension" part in `docs/simulator.md` (the bullet under "Recordings and the 3D view" still
   says all values are made up and 80 mm), fix line 481 there ("KingSong does not give the S16 Pro's weight": its page
   now gives 31.8 kg), set stage 1 to "Built" in the plan, point `sources.md`'s suspension link at the new heading.
3. **Check**: `.venv/bin/python tools/verify.py --changed`, look at the page in Chrome, `node sim/bench.mjs 255 20 cpu`
   (before this work: `3.909044 km/h, 35.984297 m, pitch -0.013232633`, 15.1 ms of processor time for 20 ms of ride),
   then the full `verify.py --jobs 8`. Then stage 2 (two weights, the tyre as a spring).

## Open or not checked
- **No `verify.py` run includes the engine change yet**: only the three test files above were run by hand, and the quick
  checks passed on the plan's commit. The bench was not run again after the change to `Suspension.step`.
- The 51 mm of shock travel is from KingSong's page for the S16, not the Pro. The unit of "750 lb" is likely lb/in, not known.
- No public page we opened names an adjuster on the shock. A manual was not found.
- The controller's code was read in 2.55 only, not run.
- Nothing was tested on a wheel.

## Questions for the owner
The six in [the plan](docs/suspension-plan.md#questions-for-the-owner). The first three matter most: which adjusters
your shock has, what is printed on the spring, and your sag in mm with your weight.

## Where things are
- `sim/engine/linkage.js`, `sim/engine/suspension.js`, `sim/engine/test/linkage.test.js`.
- `scratch/suspension-pages/` (ignored): copies of KingSong's two product pages, as fetched.
- Run the tests: `node --test sim/engine/test/linkage.test.js sim/engine/test/suspension.test.js`.
