# Progress: 3d-models, parking the wheel on its stand

**Goal.** The owner, who rides this wheel: it has a sort of stand and leans back about 45 degrees to rest on it, for example
when the lift switch is pressed and the program stops balancing. Simulate that: KingSong's program must decide, the rider
is off the wheel while it is parked. Find and write down what the program does with the lift switch.

## Being done now (2026-12-26 21:51)
A new wish of the owner: the page starts with the wheel parked on its stand, switched off, with the firmware loaded and
the chip made ready. A run of the lift-switch cases on all 20 versions goes on in the background.

## Plan
1. Read 2.55 and 2.54, then run them: lift switch at a standstill, rolling, tilted; the cut-off angle; at rest at 45 degrees; starting again. All 20 versions where cheap.
2. The physics: tipping back with nobody on it and coming to rest on the stand (`sim/engine/wheel.js`), test first.
3. The worker, test first, with KingSong's program: **no new buttons, by the owner's word**. The lift switch (button, L) parks; Space and "Stand it up" bring it upright, without a restart if the program allows it. The rider is off while it is parked and back when the program balances.
4. The picture in both 3D views, the page's words, the readings.
5. Docs: `docs/controller/reference.md`, `overview.md`, `docs/simulator.md`, the Architecture panel's texts. A look in a browser.

6. The page starts parked and switched off; the power button, then Space, start the ride. Main merged in again (2.55 by default).

## Done
- Read in 2.55 and 2.54 and run: the lift switch stops the motor after 0.41 s, below 0.3 km/h, whatever the tilt; pressed while rolling it is refused until let go; at 45 degrees with the motor running the program does **not** cut (it does at 48).
- The physics (`loose`, `parked`, `raise`, `carry` in `sim/engine/wheel.js`), the worker (`handle`, `upright`, `mount`), Space, the readings, the shadow.
- Tests that passed: engine `wheel.test.js`, web `park.test.js`, `model.test.js`, `scene.test.js`.

## Checks
Only the tests of the touched files, one at a time, by the owner's word. No `--changed` and no full run on this branch.

## Not checked, open
Nothing was tested on a wheel. The stand's angle is the owner's "about 45 degrees".
