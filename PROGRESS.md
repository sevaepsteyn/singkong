# Progress: app-settings

Branch `app-settings`, worktree `worktrees/app-settings`, made from main at `8f7ac26` on 2026-12-26. `architecture` (`bfa6112`) is merged in,
so this branch goes into main after that one. The Orchestrator session merges; tell it when the full `verify.py` passes here.

## Goal
The owner's words: "there are various settings you can change via the app, like tilt angle, calibration, colors, etc... add new
feature/worktree to implement those settings as another widget". So: a panel in the 3D page (`sim/web/`) with the settings KingSong's
app offers. Each one sends the app's own Bluetooth command to KingSong's program in the simulated controller, and shows what the program answers.

## Being done now (2026-12-26 18:34 PST)
- **Paused by the owner, near a usage limit.** Nothing is running. There is no panel in the page yet.

## Done
- `sim/web/settings.js`: every setting's bytes and answers. `test/settings.test.js` passes.
- `sim/web/phone.js`: the phone's end of the line, over `sim/bluetooth/bridge.js`. Silent until used. `leave()` and `back()` let a real phone have
  the line: the `bluetooth` branch's worker code should call them when its link connects and disconnects.
- `test/phone.test.js`: all 26 settings are changed, read back, found in the program's memory and kept over a power cycle (2.55). Passes, 20 to 40 s.
- `test/phone-display.test.js`: what reaches the display. Passes.
- `sim/web/remote.js`: the panel's state: what is known, what to ask again, and whether a change was taken. `test/remote.test.js` passes.
- `sim/web/worker.js`: takes `{ phone: [commands] }`; posts `{ heard: [messages] }` and `{ line: 'ours' | 'taken' }`; restarts the chip when the program asks.

## Next
1. **`test/worker-phone.test.js` fails: it ran into its 150 s limit.** Which step it waited at is not known; print the state at each step first.
   The same steps on a bare board work (see the calibration below), so look at the worker or the test. To check first: a ride in the worker
   goes by the clock, and three heavy tests ran at once.
2. The panel "App settings" in `index.html`, `app.js`, `style.css`, made from `SETTINGS` and `ACTIONS` through `Remote`. Keep references to its elements,
   as a panel can be in another window. Say when there is no ride, the wheel is off, or `line` is `taken`. `app.js` already has a `SETTINGS` (suspension).
3. The phone's box and line in `architecture.js`, and its test, which wants "not connected in the page".
4. A look in Chrome; docs (below); `verify.py --changed`, then the full `verify.py`.

## Found, still to be written up in `docs/` (controller 2.55 unless said)
- **Side lights:** `6D` is answered only when byte 17 is 0 (`08010350`, read; the same check is in all 20 versions). App 1.3.9 sends 20 there
  (`lightCirclerOnOffRead`), so it gets no answer (run). The set command `6C` works and is answered. Our panel sends 0.
- **Colours:** after `59` the program sends the display the second pair (kind 04), then the first (03). A style command (`50`) soon after
  can take the queue's place (`0x2000311D`), and the display then misses the second pair until the next power-on. Run once; it depends on the moment.
- **Level calibration `89` (run):** the program asks for a restart of the chip and switches off. The next press of the button calibrates and switches off
  about 9 s after the press began; the press after that rides.
- **Flashing headlight:** cleared at power-on (`08018e88`). The headlight's mode was not kept over a power cycle either (run).
- **Light mode `50` and spectrum mode `97`** are stored and used nowhere else (read).
- Angles `8A`: 0/1 pitch in tenths (`0x200031CE`, held to 10° in `08019bf4`); 2/3 side angle (`0x200031D0`, 40 to 70° in `08019c14`); 0A/0B miles (`0x2000326B`);
  0C/0D load tilt-back (`0x20003206`, 30 to 90). Taken only when `0x200031AB` is 1. `85`, `87` and `82` to `84` need at most 3 km/h.
- Left out on purpose: lock, passwords, serial number, ageing test, updates.

## Open or not checked
- No `verify.py` has been run on this branch yet, and nothing was looked at in a browser.
- With KingSong's display program running, a restart of the controller also restarts the display: a simplification to write down.
- `worker.test.js` was not seen to finish after the worker's change.
