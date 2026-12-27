# Progress: display-speed

**Goal** (the owner's words): "speeding up display firmware 10x". What KingSong's display program, on its own simulated chip,
adds to the cost of a ride is to fall to a tenth, with nothing that it shows or answers changed.

## Where it stands, 2026-12-27 01:27
- **Being done now:** the plan below, first step.
- **Next:** the plan:
  1. Hot code of the display as whole loops in JavaScript, registers in local variables (`region.js`, new); the idle loop in one go.
  2. The strips' bits read a whole stretch at a time.
  3. The screen's pins: look only at pins that changed.
  4. The converter's measurements worked out when something reads them.
  5. Smaller: events, rig steps.

## Done
- Measured before any change; the breakdown is in `docs/simulator.md`, "What the display's chip costs": the display adds 3.25 thousand million
  of Node's instructions to each second of a ride. The goal is 0.33.

## Where things are
- The engine: `sim/engine/` (displaychip.js, feed.js, timer.js, transfer.js, leds.js, converter.js, translate.js, core.js, machine.js, rig.js).
- To measure: `node sim/bench.mjs 255 20 cpu` against `node sim/bench.mjs 255 20 cpu 113`, in turn. They must end at
  3.885876 km/h, 35.944176 m, pitch -0.013271735 and 3.893531 km/h, 35.959417 m, pitch -0.013263277.
- Last `verify.py` result: none on this branch yet.
