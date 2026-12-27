# Progress: 3d-models, the wheel's drawing brought closer to the S16 Pro

**Goal.** Bring our 3D model of the wheel closer to the drawings in KingSong's S16 Pro manual (six pictures the owner supplied; only looked at,
not copied, not in the repository). The earlier work of this branch (riding with the keys, stopping, switching off) is in main.

## Being done now (2026-12-27)
Nothing in hand: ready to merge. `verify.py --changed` passed with main merged in (17 checks).

## Done
- The new drawing (`sim/web/wheel.js`, 66 parts, was 46), the slanted shock and the pedals folded on the stand (`sim/web/model.js`), two shape helpers.
- Tests: `model.test.js` and `scene.test.js`, 32 pass. Seen in Chrome: Front, Top, Rear, Side and 3D parked, a ride with 2.55 and the average female.
- Written up in `docs/simulator.md` ("The models", "Parked on its stand"); source [160].

## Open
- The manual's parked wheel leans back about 64°, not 45°. The physics stays at 45° until the owner says.
- `crash-physics` builds the groups' places itself: its spring must use `stretched()` from `model.js`, and its list of corners is from the old outline.
