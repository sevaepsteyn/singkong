# Progress: app-settings, three readings of the program's own

**Goal** (the owner, 2026-12-27): show in the page the speed limit in force and why it is lower, how hard the motor is driven, and the fault and
warning bits in plain words.

**State on 2026-12-27, after the last merge of main:** finished, nothing in hand, ready to merge. `verify.py --changed`: all 32 checks passed. The branch's
earlier work (the odometer, the "Wheel settings" panel) is in main.

## Done
- `sim/web/dials.js` (the words), `store.js` `dials()` (from memory, all 20 versions), `worker.js` `state()`, `app.js` `READINGS` and `showReadings()`, a line under the rows in `index.html`.
- Tests: `dials.test.js` (all 20 versions with `KS_VERSIONS=all`: 22 of 22), `dials-ride.test.js` (2.55).
- `docs/controller/reference.md`, "The limit now, the motor drive and the warning bits"; `docs/simulator.md`, "The program's own readings".

## Open
- What warning 33 means (2.37 to 2.49). Sounds of some warnings in versions before 2.55.
- Whether a real S16 Pro's serial number has a 3 or 4 as its sixth character; the energy counter's unit.
