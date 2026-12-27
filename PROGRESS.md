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

- Main merged in twice, last at `9f39c91` (the Road choice now in the Scene panel; this branch's own Road row was dropped).
- **Stage 1 is finished and checked.** The full `verify.py --jobs 8` on `7484839`: all 86 checks passed on 2026-12-26
  (26 run, 60 passed before with the same files), after 22 minutes' wait for other branches' runs.

## Being done now (2026-12-26 20:32 PST)
Nothing is running. Stage 1 was reported to the coordinator. Stage 2 has a draft that is not on the branch: see below.

## Next three steps
1. **Stage 2, two weights.** A draft of the engine and its tests is in `scratch/stage2-draft/` (ignored by git, so on
   this computer only): `chassis.js` (`Chassis`, `Damper`, `chassis(mass)`: the wheel on its tyre below the suspension,
   bumpers at both ends, dry friction, a damper at the shock with a knee) and `chassis.test.js`, 12 tests with hand-worked
   values, all passing in a scratch copy; broken on purpose in 11 places, all caught after two tests were added. To go
   on: copy them to `sim/engine/chassis.js` and `sim/engine/test/chassis.test.js`, run `verify.py --changed`, then put
   the page's worker on `chassis()` (it has `used`, `rise`, `hits`, `sag`, `settle()`, `step()` as `Suspension` has, and
   `axle`, `squash`, `load`, `airborne` besides), draw the wheel at `axle`, and write it up in `docs/simulator.md`.
   Everything in it but KingSong's three figures is made up: the tyre (180 N/mm), 8 kg below the spring, the bumpers,
   30 N of friction, the damper's knee.
2. Stage 3: the display of travel over time and force against travel, in its own module under `sim/web/`.
3. Stage 5, roads (a kerb, a speed bump, washboard), which needs no answer from the owner either.

## Open or not checked
- The 51 mm of shock travel is from KingSong's page for the S16, not the Pro. The unit of "750 lb" is likely lb/in, not known.
- No public page we opened names an adjuster on the shock. A manual was not found.
- The controller's code was read in 2.55 only, not run.
- In Chrome the page was looked at before the second merge of main: the panel, a ride over the bumps, the drawing fully
  out. Not looked at since the Road choice moved to the Scene panel, and not with a popped-out panel.
- The drawn spring still changes length by the wheel's whole movement, not the shock's 51 mm (stage 7).
- Nothing was tested on a wheel.

## Questions for the owner
The six in [the plan](docs/suspension-plan.md#questions-for-the-owner). The first three matter most: which adjusters
your shock has, what is printed on the spring, and your sag in mm with your weight.

## Where things are
- `sim/engine/linkage.js`, `sim/engine/suspension.js`, `sim/engine/test/linkage.test.js`.
- `scratch/suspension-pages/` (ignored): copies of KingSong's two product pages, as fetched.
- Run the tests: `node --test sim/engine/test/linkage.test.js sim/engine/test/suspension.test.js`.
