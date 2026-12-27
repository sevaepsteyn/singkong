# Progress: app-settings, the odometer and the "Wheel settings" panel

**Goal** (the owner, 2026-12-27): the panel is called "Wheel settings"; it shows the odometer and lets the owner change it, so that the
speed limits can be raised; a list of what the wheel knows that the page does not use.

**State on 2026-12-27 01:28:** built and written up. Being done now: the new test over all 20 versions, a look in Chrome, then main merged in and
`verify.py --changed` once.

## Done
- What the odometer is, where it is kept, what it unlocks, the table of unused information: `docs/controller/reference.md`, "The odometer" and the section after it.
- `sim/web/odometer.js` (the record in flash), `store.js` counters() and speeds(), the panel's "Distance" group, the worker's odometer().
- The page's made-up serial number is now `KSSE63SIMULATED00`: with a 1 in place of the 3 the program takes no speed above 50 km/h at any distance.
- The rename. The page's ids stay `remote`.

## Open
- Whether a real S16 Pro has a 3 or 4 there; the energy's unit.
