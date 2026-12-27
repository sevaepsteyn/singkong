# Progress: 3d-models, the stand at 64 degrees, the lift switch at the back, a larger display

**Goal.** The owner's word (2026-12-27): on a real S16 Pro the parked wheel leans back 64°, the chargers and the power button are at the front, the
lift switch is at the back. Take the parked angle from 45° to 64° everywhere, draw the switch at the back, and draw the display larger than
real, over most of the flat top. The new drawing itself is in main.

## Being done now (2026-12-27)
The change as one batch: `STAND` in `sim/engine/wheel.js` is the one place that holds the angle.

## Next
KingSong's program at 64° (2.55 and older ones), tests as one batch, a look in Chrome, docs, `verify.py --changed`.

## Open
- `crash-physics` has its own copy of the "gone over" rule in `wheel.js` (`#down`): a loose wheel must get past `ground` (45°) on its way back to the stand.
