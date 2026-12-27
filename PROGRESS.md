# Progress: 3d-models, parking the wheel on its stand

**Goal.** The owner, who rides this wheel: it has a sort of stand and leans back about 45 degrees to rest on it, for example
when the lift switch is pressed and the program stops balancing. Simulate that: KingSong's program must decide, the rider
is off the wheel while it is parked. Find and write down what the program does with the lift switch.

## Being done now (2026-12-26 22:12)
Nothing in hand: built, checked file by file, and ready to merge. `verify.py --changed` is left to whoever merges.

## Done
- **What the program does:** read in 2.55, run on all 20 versions, written in `docs/controller/reference.md`, "The lift switch and the
  stand". Test: `sim/engine/test/lift.test.js` (2.54 and 2.55).
- **The stand** in the physics (`sim/engine/wheel.js`), **the worker** (`handle`, `upright`, `mount` in `sim/web/worker.js`), the page's messages, the shadow.
- **No new buttons,** by the owner's word: L parks, Space or "Stand it up" picks up, without a restart.
- **The page starts parked and switched off** with the program loaded, as the owner asked. Tests about riding start with `on: true`.
- Docs: `docs/simulator.md`, "Parked on its stand"; overview, README, the page's own words.
- Main is merged in, up to `b8de3db`.

## Checks
Only the tests of the touched files, one at a time, by the owner's word; no `--changed`, no full run. Passed after the last merge of
main: web `park` 4, `stand` 4, `model` 23, `architecture` 25, `worker` 2, `worker-settings` 1; Bluetooth `worker-link` 1. Before it: engine `wheel` 14,
`lift` 8; web `scene` 3. Seen in Chrome with 2.55 (the list is in `docs/simulator.md`).

## Not checked, open
- Nothing was tested on a wheel. The angle is the owner's "about 45 degrees"; how the wheel gets there is made up.
- In the browser only 2.55 with the default rider was tried; not "No rider", the display's own program, or a charger on the stand.
- Two causes of a level calibration at the wrong lean: "No rider", and the wheel left on its stand. The page does not warn of it.
