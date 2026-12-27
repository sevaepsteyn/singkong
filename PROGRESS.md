# Progress: bluetooth

This file is about the branch `bluetooth` only (worktree `worktrees/bluetooth`).

## Goal
A simulated wheel that a real phone app connects to over Bluetooth as if it were an S16 Pro. It began as a feasibility study;
the owner then approved the helper and the live link. Everything found is in
[docs/bluetooth-feasibility.md](docs/bluetooth-feasibility.md).

## Being done now (2026-12-26 18:03)
The branch was merged into main, and main (`4268769`) merged back here (`96dde36`). New work asked by the owner:
1. An audit log of every write from the phone, for the replay and the live wheel (`sim/bluetooth/audit.js`, tests first), with
   a reader, `sim/bluetooth/run.sh log`.
2. What survives: which phone commands write the controller's flash, what factory reset erases, where the lock and the
   passwords are kept; shown by running lock, a settings change and a reset through the bridge against 2.55. Then an option
   to keep the wheel's flash between runs of `run.sh live`.
3. `verify.py --changed`, then the full `verify.py --jobs 8`.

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
- `sim/bluetooth/`: `run.sh` (`test`, `build`, `start`, `live`), `bridge.js`, `live.mjs`, `record.mjs`, `recording.json`,
  `Replay.swift`, `helper/main.swift`, `Info.plist`, `test/`. The built program and the helper's log go to
  `sim/bluetooth/build/`, which git ignores.
- `docs/bluetooth-feasibility.md`, `docs/app.md`, `docs/controller/reference.md`, `docs/tools.md`, `docs/sources.md`.
- One ignored file was copied in from the main folder: `firmware/controller/KS-S16Pt_v255-decrypted.bin`.
- Not pushed, not merged into main.
