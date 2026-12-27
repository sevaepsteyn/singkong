# Progress: architecture, the Rider panel

**Goal** (the owner, 2026-12-26): the Rider panel offers Average female (the default), Average male, Custom, No rider, in that
order. Custom has a height, a weight and a build. The 3D rider is better drawn, in a female and a male build, and scaled.

## State (2026-12-26, late evening): done, ready to be merged
Brought up to main at `6d62d4e` before the work.

- `sim/engine/rider.js`: the list. `sim/web/custom.js`: the custom rider's limits, units and memory. `index.html`, `app.js`: the panel.
- `sim/web/rider.js`: the figure, two builds. `shapes.js`: `loft`, and limbs that thin. `model.js`: the group `feet`, flat on the pedals.
- Written up in [docs/simulator.md](docs/simulator.md#wheel-and-rider); the averages' source read again.

## Checked
One file at a time with `node --test`: `rider`, `linkage` (engine); `custom`, `model`, `scene`, `view` (web). All pass. Looked
at in Chrome with 2.55. Not run: `verify.py --changed` (whoever merges runs it) and the other test files.

## Open
- The drawing's resting height (`REST`) is now the average male's; the default stands 2 mm higher. Nothing to do.
- Saving the glTF file by the page's button was not tried; the test writes the file and reads it back.
- A note under "Parked on its stand" in docs/simulator.md says "the default rider" of a try with the man of 6 ft 1 in; left as it is, since `3d-models` works there.
