# Progress: app-settings, the odometer and the "Wheel settings" panel

**Goal** (the owner, 2026-12-27): the panel is called "Wheel settings"; it shows the odometer and lets the owner change it, so that the
speed limits can be raised; a list of what the wheel knows that the page does not use.

**State on 2026-12-27 01:46:** finished; main merged in. The last `verify.py --changed` is given in the report to the coordinator. The odometer's test passed on all 20 versions (`KS_VERSIONS=all`, 44 of 44). Nothing in hand; ready to merge.

## Done
- What the odometer is, where it is kept, what it unlocks, the table of unused information: `docs/controller/reference.md`, "The odometer" and the section after it.
- `sim/web/odometer.js` (the record in flash), `store.js` counters() and speeds(), the panel's "Distance" group, the worker's odometer().
- The page's made-up serial number is now `KSSE63SIMULATED00`: with a 1 in place of the 3 the program takes no speed above 50 km/h at any distance.
- The rename. The page's ids stay `remote`.

## Open
- Whether a real S16 Pro has a 3 or 4 there; the energy's unit.
