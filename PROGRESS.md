# Progress: bluetooth

This file is about the branch `bluetooth` only (worktree `worktrees/bluetooth`).

## Goal
A simulated wheel that a real phone app connects to over Bluetooth as if it were an S16 Pro. It began as a feasibility study;
the owner then approved the helper and the live link. Everything found is in
[docs/bluetooth-feasibility.md](docs/bluetooth-feasibility.md).

## Being done now (2026-12-26 19:57)
The link from the 3D page to the Bluetooth helper is built and documented (section 12 of the page). Now: `verify.py --changed`
is running, then the full `verify.py --jobs 8`. After that the branch is ready to merge; nothing else is in hand.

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
- **The wheel in the 3D page behind the radio (section 12):** `sim/bluetooth/run.sh page` starts `page.mjs`, a Node relay
  with the Swift helper behind it and a WebSocket on 127.0.0.1 in front (`websocket.mjs`: Origin, Host, a token for each run,
  one page). The page's worker runs `link.js` (the bridge and the audit records). In the page: `sim/web/radio.js`, the
  switch "Phone link" in the Controls panel, and the phone drawn as "real, outside the simulator" in the Architecture
  panel (`architecture.js` `linked`, `drawing.js` `link()`, counts `radioIn` and `radioOut`). The page's wheel now has the
  serial number `KSSE61SIMULATED00`. `sim/web/pace.js`: in Node, `soon()` uses `setImmediate`, so that a worker behind the
  clock hears a test's messages (it could be deaf for a thousand steps; that was the hanging test).
  Tried in Chrome with the real helper and no phone: connected, drawn, logged. `Radio`'s `changed(on)` is where a
  simulated phone in the page (`phone.js` on branch app-settings: `leave()`, `back()`) should be told.
- Corrected `docs/app.md`: message `A9` caps the voltage at 84.5 V, not 84 V (run). Added a short section on the iPhone app.
- Main merged in (`b93b3f0`, the new `verify.py`), keeping this file. `verify.py` now has three Bluetooth checks.

## Next
1. The owner tries the page link with the iPhone, offline: `sim/bluetooth/run.sh page`, open the address it prints, switch
   on "Phone link", connect the app. Then `sim/bluetooth/run.sh log --last`.
2. When app-settings is merged: call its `phone.js` `leave()` and `back()` from `Radio`'s `changed(on)` in `sim/web/app.js`.
3. What the headlight (`53`) and beep (`88`) commands show in the page; a scanner app; a third-party app.

## Open or not checked
- **No phone has connected to the page link or to the audit log's new code.** The page link was tried in Chrome with the
  real helper only.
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
