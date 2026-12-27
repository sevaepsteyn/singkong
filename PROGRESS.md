# Progress: display-speed

**Goal** (the owner's words): "speeding up display firmware 10x". What KingSong's display program, on its own simulated chip,
adds to the cost of a ride is to fall to a tenth, with nothing that it shows or answers changed.

## Where it stands, 2026-12-27 03:13
- **Not a tenth: about a quarter to a fifth.** Figures, what was done and what stands in the way: `docs/simulator.md`, "Several times cheaper".
- **Being done now:** nothing. Ready to merge, with main merged in at `3e0bb1d`.
- **Next, if more is wanted:** timer 2's handler in one go (likely 10 to 20 % of what is left); WebAssembly for the regions (not tried, a larger piece of work).

## Done
- Measured before any change ("What the display's chip costs").
- Regions, strip loops and idle loop in one go; the converter put off; pins, strips' bits and timers cheaper; no beats without a serial line; numbers past 32 bits.
- Tests: `region.test.js` (new), `ahead.test.js` with a tone and switching off for every display file, a rig test without beats.

## For whoever adds a line between machines (the battery's branch)
- `Rig` has beats only when `rig.beats` is true. `SerialWire` sets it. Anything else that uses `rig.post()` must set it, or post() complains.

## Where things are
- The engine: `sim/engine/`: region.js and strips.js (new); core, translate, machine, clock, bus, system, timer, converter, pins, rig (shared); feed, leds, displaychip (the display's).
- To measure: `/usr/bin/time -l node sim/bench.mjs 255 20 cpu` against the same with `113` after it, in turn, "instructions retired". They must end at
  3.885876 km/h, 35.944176 m, pitch -0.013271735 and 3.893531 km/h, 35.959417 m, pitch -0.013263277. `slow` after `113` is the old way.
- Last `verify.py` result: `--changed` with main merged in, 2026-12-27: all 93 checks passed. `ahead` with all 11 display files passed before the merge.
