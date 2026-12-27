# Progress: external-flash

**Goal:** find out what the separate flash chip on the controller board is and what it stores (part 1), model it in the
engine (part 2), and let the page look inside it (part 3). The page calls it "External flash".

Branch `external-flash`, worktree `worktrees/external-flash`, made from main at `da30fd3`.

## Done
- **Part 1:** two logs, for rides and for events, read in 2.55 and run: [reference.md](docs/controller/reference.md#the-external-flash);
  for riders in [overview.md](docs/controller/overview.md#10-what-the-wheel-remembers-about-each-ride). Datasheet: source [170].
- **Part 2:** `sim/engine/extflash.js` (the chip), `sim/engine/ridelog.js` (reads the logs back), on every `Board`; tests in
  `sim/engine/test/extflash.test.js` (17). The benchmark's end is unchanged.
- **Part 3:** the Architecture box is live, with a card: `sim/web/external.js`, `sim/web/externalview.js`, `sim/web/test/external.test.js`.
  Seen in Chrome with a switch-on and switch-off, in both layouts.

## Being done now (2026-12-27 03:20)
Nothing: ready to merge. Main is merged in at `223d866`; after that only the touched tests and the benchmark were run, and pass.
The last `verify.py --changed`, all 74 passed, was with main at `20dbd2e`.

## Open
- The older versions were compared by script; 2.37, 2.50 and 2.54 were run once by hand. The test takes 2.55.
- What kind of chip a wheel has; whether KingSong's apps fetch the logs. See "Not known" in the reference.
- The clock starts anew at every switch-on in the simulator.
