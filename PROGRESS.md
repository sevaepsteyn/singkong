# Progress: web-performance

**Goal:** find out what limits the drawing of the simulator's page (`sim/web/`) with panels open, each cause alone, and mend what is
worth mending while the page keeps its look. A review saw the frame rate fall from 120 to 51 with eight panels open while the
script took 1.4 ms a picture.

**State (2026-12-26, 23:20):** main merged in. Next: measure in a Chrome window in front (pixel ratio, blur, second 3D view, charts).

## Plan
1. Measure each cause alone. 2. Mend. 3. Measure again, look at screenshots. 4. "Work the page saves" in
[docs/simulator.md](docs/simulator.md), this page, commit. Not pushed, not merged.

## Checks
Only the tests of the files touched, one at a time (`node --test <file>`).
