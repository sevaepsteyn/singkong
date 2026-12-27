# Progress: 3d-models, the stand at 64 degrees, the lift switch at the back, a larger display

**Goal.** The owner's word (2026-12-27): on a real S16 Pro the parked wheel leans back 64°, the chargers and the power button are at the front, the
lift switch is at the back. Take the parked angle from 45° to 64° everywhere, draw the switch at the back, and draw the display larger than
real, over most of the flat top. The new drawing itself is in main.

## Being done now (2026-12-27)
Nothing in hand: ready to merge. `verify.py --changed` passed with main at `97eca3f` merged in (57 checks); only wording in the docs changed after it.

## Done
- `STAND` (64°) in `sim/engine/wheel.js` is the only place that holds the angle; the drawing's stand is where the manual has it.
- KingSong's program at 64° (2.37 to 2.50, 2.54, 2.55): the switch, the rest and the raising as at 45°. One difference: a first power-on there waits and does
  not calibrate (60° is its limit). `docs/controller/reference.md`, "The lift switch and the stand".
- The lift switch at the back, the display 12 cm square on the roof. Mended: the pedals stayed folded after the wheel was stood up, until the rider was on.
- Ride tests: park, pause, found, stand, swap, charging with 2.55; park also with 2.40 and 2.50.

## Open
- `crash-physics` has its own copy of the "gone over" rule in `wheel.js` (`#down`): a loose wheel must get past `ground` (45°) on its way back to the stand.
- The enlarged display cannot be read from the main view's starting camera: it lies flat and is seen from 13° above.
