# Progress: app-settings

Branch `app-settings`, worktree `worktrees/app-settings`. Main at `e3d2672` is merged in.
The coordinator merges; nothing is merged into main or pushed from here.

## Goal
The App settings panel no longer goes through a stand-in Bluetooth module. Approved by the owner:
1. It **reads** the settings from the simulated chip's memory (`sim/web/store.js`), for each controller version whose layout is checked.
2. It **writes** with the app's own 20-byte commands, put straight on serial line 1. One small queue delivers whole messages there,
   for the panel and for the real phone link alike.
3. First settled by test: does the program take a command when nothing answers its question for the Bluetooth module's name?
4. The stand-in (`phone.js`) and the hand-over of the line (`leave`, `back`, `told`, `{ line }`) go.
5. The Architecture panel says what is really there. 6. No tool that writes bytes in flash.

## Being done now (2026-12-26, 21:36 PST)
- Nothing. Ready to merge. The tests of the touched files pass, run one at a time with main at `e3d2672` merged in: 9 files in `sim/web/test/` and
  6 in `sim/bluetooth/test/`, and through `verify.py` by name: the store in all 20 versions, the documentation links, choosing the checks.
  `verify.py --changed` has not passed on this last state: the coordinator runs it at merge time.

## Done
- **Point 3, settled:** with nothing on the line, all 20 versions take phone commands, also during and right after their question for the module's
  name. So nothing answers in the module's place. In `docs/controller/reference.md`, "Settings from the app".
- **The queue:** `sim/bluetooth/inbox.js`, used by the panel and by the phone link's bridge.
- **The store:** `sim/web/store.js`, checked against the program's own answers in all 20 versions (`sim/web/test/store.test.js`).
- **Removed:** `sim/web/phone.js`, its hand-over in the worker, the `{ line }` and `{ heard }` messages, and the questions the panel asked.
  The reader of the wheel's answers lives on in the tests (`sim/web/test/answers.js`).
- **The Architecture panel** and the docs (`docs/simulator.md`, `docs/controller/reference.md`, `docs/bluetooth-feasibility.md`).
- `tools/verify.py` now counts the threads of a test outside `sim/engine/test/` that runs every version.
- Looked at in Chrome with 2.54, 2.41 and a changed file: see `docs/simulator.md`, "The App settings panel".

## Next
- The coordinator merges.

## Open or not checked
- A real phone on the link beside the panel: tested only with a stand-in for the radio.
