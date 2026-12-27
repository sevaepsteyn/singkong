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
- Stage 1, the engine: `sim/engine/linkage.js` (`Linkage`, `POUND_INCH`, `PUBLISHED`, `DAMPING`, `suspended(mass)`), and
  `Suspension` takes an optional `spring`. `sim/engine/test/linkage.test.js`: 12 tests, expected values worked by hand.
  Broken on purpose in six places, each caught. `SPRUNG` and `RIDDEN` are not changed, so the test rides are not either.
- Stage 1, the page (commit `783c0d7`): `sim/web/worker.js` and `app.js` make the suspension with `suspended()`; the
  Suspension panel has the spring in lb/in, the preload in mm of spring, and shows the stiffness at the wheel and the
  shock's movement; the panel's and the Architecture panel's words; `REST` in `sim/web/model.js` is 0.063 and the model
  file was made again (`node sim/web/models/build.mjs`); `sim/web/test/worker.test.js` sends the settings to a running ride.
- Docs: a "Suspension" section in `docs/simulator.md`, the wheel's weight corrected there, two "Not known" entries.
- Main merged in at `ba040ff` (the panels that pop out). The Road choice had not moved on main yet.

## Being done now (2026-12-26 19:54 PST)
`verify.py --changed` after the merge, waiting its turn behind other branches' runs (the computer's load is about 100).
Then the page in Chrome, the benchmark, the full verify. The Road choice (`<select id="road">`) is left alone: the
coordinator moves it to the Scene panel on main.

## Next three steps
1. Finish the checks above; merge main again if the Road choice has moved; report stage 1.
2. Stage 2: two weights (the tyre as a spring, the weight below the suspension), a bump stop and top-out that push
   back, rail friction, damping at the shock for slow and fast movement. Tests first, in a new `sim/engine/test/` file.
3. Stage 3: the display of travel over time and force against travel, in its own module under `sim/web/`.

## Open or not checked
- **No `verify.py` run has finished on stage 1 yet.** Run by hand and passing: `linkage.test.js`, `suspension.test.js`,
  `rider.test.js`, and the page's `model`, `view`, `architecture` and `scene` tests. The bench was not run again.
- **In Chrome** the panel was seen with its new sliders and readouts, and they follow the sliders (550 lb/in and 4 mm
  gave 32.4 N/mm and 27 mm of sag, as worked by hand). **A ride was not seen there:** with the computer's load above 100
  Chrome gave the page's worker a twenty-seventh of the page's own speed, and the new chip was still being made after
  eight minutes. The same start in Node rode, resting at 24.57 mm.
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
