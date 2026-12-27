# Progress: app-settings

Branch `app-settings`, worktree `worktrees/app-settings`. Main at `62d2d43` (with the first App settings panel) is merged in.
The coordinator merges; nothing is merged into main or pushed from here.

## Goal
The App settings panel no longer goes through a stand-in Bluetooth module. Approved by the owner:
1. It **reads** the settings from the simulated chip's memory (`sim/web/store.js`), for each controller version whose layout is checked.
2. It **writes** with the app's own 20-byte commands, put straight on serial line 1. One small queue delivers whole messages there,
   for the panel and for the real phone link alike.
3. First settled by test: does the program take a command when nothing answers its question for the Bluetooth module's name?
4. The stand-in (`phone.js`) and the hand-over of the line (`leave`, `back`, `told`, `{ line }`) go.
5. The Architecture panel says what is really there. 6. No tool that writes bytes in flash.

## Being done now (2026-12-26, 20:51 PST)
- Point 3: the test with nothing on the line, 2.55 first, then the other versions.

## Done
- Main merged in.

## Next
- The queue, the store, the worker and the page, the Architecture panel, docs, the full `verify.py`.

## Open or not checked
- Nothing yet.
