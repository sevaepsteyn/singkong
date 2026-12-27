# Progress: bluetooth

This file is about the branch `bluetooth` only (worktree `worktrees/bluetooth`).

## Goal
A simulated wheel that a real phone app connects to over Bluetooth as if it were an S16 Pro. It began as a feasibility study;
the owner then approved the helper and the live link. Everything found is in
[docs/bluetooth-feasibility.md](docs/bluetooth-feasibility.md).

## Being done now (2026-12-26 18:32): PAUSED
Paused at the owner's word (usage limit), in the middle of **the link from the 3D page to the Bluetooth helper**
(the owner: "implement the 3d page to bluetooth helper link"). Nothing is running; no helper is advertising.

**Finished and passing** (each with tests in `sim/bluetooth/test/`):
- `websocket.mjs`: who may connect to the relay's socket (Origin from this computer, Host, the run's token, one page at a
  time) and the WebSocket frames. `websocket.test.js`, 4 pass.
- `link.js`: the page's end, with `bridge.js` and `audit.js` behind a socket; `address(key)`. `link.test.js`, 4 pass.
- `page.mjs`: the relay: starts the helper with `--pipe`, serves the socket on 127.0.0.1, adds the page's records to the
  audit log, logs writes that come with no page connected. `page.test.js`, 1 pass (stand-in helper; no radio).
- `bridge.js`: `heard(byte)` and the `wire` option, so that the worker can give it the line's bytes.

**Half-done, committed as work in progress:**
- `sim/web/worker.js` imports `../bluetooth/link.js`, joins it in `power()` and `step()`, takes `{ radio: { key } }` /
  `{ radio: {} }` from the page, posts `{ radio: status }`, and now makes the wheel with serial `KSSE61SIMULATED00`.
  `sim/web/counters.js` has two new counts, `radioIn` and `radioOut`.
- **`sim/bluetooth/test/worker-link.test.js` HANGS** (stopped after three minutes, where it stood not looked at): it runs
  the worker in a Node thread with a stand-in WebSocket (`test/page-host.js`). Find which `wait` never comes true first.
- **Not run since these changes:** `sim/web/test/` (the worker, counters and architecture tests may need the two new counts
  and the new serial number), and `verify.py` in any form.

**Not started:**
- The page: a module `sim/web/radio.js` with one element (`<div id="radio">`, planned in the Controls panel): a switch,
  a box for the key (also taken from `#radio=PORT.TOKEN` in the address), and the state (no helper / connected / phone
  connected, bytes each way, the last held command). `app.js` must pass `name` with the firmware and route `data.radio`.
- The Architecture panel: the `phone` part and `line1` drawn as a live link when the link is on (planned: a `linked`
  variant on those two items, a new kind for "real, outside the simulator", signals `radioIn`/`radioOut`).
- `run.sh page` (build, then `node page.mjs`), `docs/bluetooth-feasibility.md` section 12 (how to use, the socket's risks,
  what the owner should see for lock, lights, horn, power-off, what slow motion does), `docs/tools.md`, `docs/simulator.md`.

**Next three steps:** 1. make `worker-link.test.js` pass and run `node --test sim/web/test/`; 2. the page control and the
Architecture variant, with tests; 3. `run.sh page`, the docs, then `verify.py --changed` and the full `verify.py --jobs 8`.

**For the owner:** the page will not keep the wheel's flash at all (the live wheel has `--keep`): is that enough? The
relay's port is 8377 unless `--port` says otherwise. The page's wheel now always has the made-up serial number.

## Done
- The study (sections 1 to 5): feasible, with a helper program as the radio; a web page alone cannot be a Bluetooth device.
- Found on the way, in `docs/controller/reference.md`: controller 2.55 asks a separate Bluetooth module for its name and sets
  it to `KSN-S16P-`. `sim/bluetooth_line.mjs` repeats those runs.
- The replay helper (section 6), in `sim/bluetooth/`: `record.mjs`, `recording.json`, `Replay.swift`, `helper/main.swift`, `run.sh`.
- **The owner's test, 2026-12-26 (section 7):** KingSong's own iPhone app found `KSN-S16P-SIM`, connected and showed the
  recorded ride. Its writes, from the helper's log, are listed there with what controller 2.55 answers to each.
- The serial number in the recording and the live wheel is now `KSSE61SIMULATED00`: plainly made up, accepted by 2.55.
- **The live simulator behind the helper (section 8):** `bridge.js` (framing, pacing, the module's part, command `70` held
  back), `live.mjs` (2.55 in real time, keys or `--script`), the helper's `--pipe` mode and its log file
  `sim/bluetooth/build/helper.log`. A design note for the page's worker is in the same section; not built.
- **The audit log (section 9):** `audit.js` names each write and makes the records; `live.mjs` and the new `replay.mjs`
  (which `run.sh start` now runs) add to `sim/bluetooth/log/audit.jsonl`; `run.sh log` prints a summary. The helper numbers
  phones and writes their identifier nowhere. Update attempts are never folded.
- **What survives (section 10):** the settings block at `0803C000` and `0803C800`, what `66`, `40`, `5D`, `41`, `85`, `3F`
  do to flash, shown in `test/survives.test.js`. `run.sh live --keep` keeps the flash between runs (off by default; `--fresh`).
- **Updates from the phone (section 11):** which commands start one for each part, what the bridge holds, what the simulated
  wheel does. No bootloader was added.
- Corrected `docs/app.md`: message `A9` caps the voltage at 84.5 V, not 84 V (run). Added a short section on the iPhone app.
- Main merged in (`b93b3f0`, the new `verify.py`), keeping this file. `verify.py` now has three Bluetooth checks.

## Next
1. The owner connects a phone to the live version and says what the app shows while riding with the keys.
2. A scanner app on the iPhone, to see the list of services a Mac presents (still not known).
3. A third-party app (EUC Planet with `--name KS-S16P-SIM`, FreeWheel, DarknessBot).
4. If wanted: the page's worker in place of Node, as the design note says.

## Open or not checked
- **No phone has connected to the live version.** The bridge and the live program are tested against controller 2.55 and a
  stand-in for the radio; the real helper was run under it for 8 s with no phone.
- Checks run here: `verify.py Bluetooth` (3 checks) and the four quick checks (links, Python scripts, JavaScript, choosing):
  all pass, 2026-12-26 15:07. **The full `verify.py` was not run:** it was on hold, and this worktree holds only one controller file.
  `verify.py --changed` would run all 67 checks here, because the branch changes `.gitignore`, which no check lists.
- `sim/bluetooth_line.mjs` (four minutes) is not a check in `verify.py`.
- `test/live.test.js` runs in real time; on a very busy computer it could see too few messages and fail.
- Source numbers 52 and 53 clash with the `3d-models` branch; the coordinator renumbers at merge.
- What KingSong's iPhone app sent to KingSong in the owner's test is not known; the phone was online.
- The "Not known" list on the page.

## Where things are
- `sim/bluetooth/`: `run.sh` (`test`, `build`, `start`, `live`, `log`), `bridge.js`, `audit.js`, `live.mjs`, `replay.mjs`, `log.mjs`, `record.mjs`, `recording.json`,
  `Replay.swift`, `helper/main.swift`, `Info.plist`, `test/`. The built program and the helper's log go to
  `sim/bluetooth/build/`, the audit log to `sim/bluetooth/log/`, a kept flash to `sim/bluetooth/state/`: git ignores all three.
- `docs/bluetooth-feasibility.md`, `docs/app.md`, `docs/controller/reference.md`, `docs/tools.md`, `docs/sources.md`.
- One ignored file was copied in from the main folder: `firmware/controller/KS-S16Pt_v255-decrypted.bin`.
- Not pushed, not merged into main.
