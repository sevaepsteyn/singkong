# Progress: display-speed

**Goal** (the owner's words): "speeding up display firmware 10x". What KingSong's display program, on its own simulated chip,
adds to the cost of a ride is to fall to a tenth, with nothing that it shows or answers changed.

## Where it stands, 2026-12-27 01:27
- **Being done now:** measuring what the display chip costs before any change, and where that goes.
- **Next:** write the breakdown into `docs/simulator.md`, then take the biggest costs first.

## Done
- Nothing yet.

## Where things are
- The engine: `sim/engine/` (displaychip.js, feed.js, timer.js, transfer.js, leds.js, converter.js, translate.js, core.js, machine.js, rig.js).
- To measure: `node sim/bench.mjs 255 20 cpu` against `node sim/bench.mjs 255 20 cpu 113`, in turn. They must end at
  3.885876 km/h, 35.944176 m, pitch -0.013271735 and 3.893531 km/h, 35.959417 m, pitch -0.013263277.
- Last `verify.py` result: none on this branch yet.
