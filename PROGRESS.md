# Progress: app-settings

Branch `app-settings`, worktree `worktrees/app-settings`, made from main at `8f7ac26` on 2026-12-26; main (`ba040ff`, with `architecture`) is
merged in. The Orchestrator session merges; tell it when the full `verify.py` passes here.

## Goal
The owner's words: "there are various settings you can change via the app, like tilt angle, calibration, colors, etc... add new
feature/worktree to implement those settings as another widget". So: a panel in the 3D page (`sim/web/`) with the settings KingSong's
app offers. Each one sends the app's own Bluetooth command to KingSong's program in the simulated controller, and shows what the program answers.

## Being done now (2026-12-26 20:04 PST)
- The full `verify.py`, then the report. The panel is built, seen in Chrome and written up.

## Done
- The App settings panel: `sim/web/settings.js`, `remote.js`, `remotepanel.js`, `phone.js`, and the worker's part. Tests beside them in `sim/web/test/`.
- Written up: `docs/simulator.md`, "The App settings panel"; `docs/controller/reference.md`, "Settings from the app"; `docs/app.md`; `README.md`.
- Fixed on the way: a worker behind the clock did not hear messages in Node (`soon` in `pace.js`), and a worker test that ran out of time left its
  worker running.

## Next
- Nothing planned.

## Open or not checked
- The `bluetooth` branch should call `phone.leave()` and `phone.back()` in the worker when a real phone connects and disconnects, and post
  `{ line: 'taken' }` and `{ line: 'ours' }` to the page.
- What was not looked at in Chrome is listed at the end of "The App settings panel".
