# Progress: web-performance

**Goal:** find out what limits the drawing of the simulator's page (`sim/web/`) with panels open, each cause alone, and mend what is
worth mending while the page keeps its look.

**State (2026-12-26, 23:45):** done, committed, not merged, not pushed. Nothing in hand.

## Found and done
All in [docs/simulator.md](docs/simulator.md#what-limits-the-drawing).

- The cause is the blur behind buttons and panels, not the sharpness. Eight panels open: 43 to 46 pictures a second before, 103 to 120 after.
- `sim/web/glass.js` (new): one blurred sheet under all panels. `style.css`: no other blur; a panel over another is nearly solid.
- `app.js`: one line to start the sheet; the charts are drawn only for a new point.
- `scene.js` and `worker.js` are not changed.

## Checks
Run: `node --test sim/web/test/glass.test.js` (5 pass). Not run, by the task: `verify.py --changed`, owed at merge time.

## Open
- Not tried: Firefox, Safari, a large outside screen (three times the dots gave 61 to 76 pictures a second).
- For the owner: is a dark, solid panel fine where one lies over another?
