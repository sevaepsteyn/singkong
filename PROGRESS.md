# Progress: 3d-models, parking the wheel on its stand

**Goal.** The owner, who rides this wheel: it has a sort of stand and leans back about 45 degrees to rest on it, for example
when the lift switch is pressed and the program stops balancing. Simulate that: KingSong's program must decide, the rider
is off the wheel while it is parked. Find and write down what the program does with the lift switch.

## Being done now (2026-12-26 21:35)
Main merged in. Reading the program: who reads the lift switch (pin A11), and under which conditions it stops the motor.

## Plan
1. Read 2.55 and 2.54, then run them: lift switch at a standstill, rolling, tilted; the cut-off angle; at rest at 45 degrees; starting again. All 20 versions where cheap.
2. The physics: tipping back with nobody on it and coming to rest on the stand (`sim/engine/wheel.js`), test first.
3. The worker, test first, with KingSong's program: **no new buttons, by the owner's word**. The lift switch (button, L) parks; Space and "Stand it up" bring it upright, without a restart if the program allows it. The rider is off while it is parked and back when the program balances.
4. The picture in both 3D views, the page's words, the readings.
5. Docs: `docs/controller/reference.md`, `overview.md`, `docs/simulator.md`, the Architecture panel's texts. A look in a browser.

## Done
Nothing yet.

## Checks
Only the tests of the touched files, one at a time, by the owner's word. No `--changed` and no full run on this branch.

## Not checked, open
Nothing was tested on a wheel. The stand's angle is the owner's "about 45 degrees".
