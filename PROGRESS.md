# Progress: bluetooth

**Goal:** remove the old replay mode of the Bluetooth helper (`run.sh start`) and make the commands and the page's help hard
to get wrong. The owner read the page's help, ran `start`, got no key and was confused.

**Being done now** (2026-12-26 21:20): the removal.

## Plan
1. Remove `start`, the replay in `Replay.swift`, `replay.mjs`, `record.mjs`, `recording.json` and their tests. Keep what `live` and
   `page` use of `Replay.swift` (the lines of the pipe, the cutting into pieces, the queue), as `Pipe.swift`.
2. `run.sh`: a short help for no command, `help`, and unknown or removed words.
3. The page's words for the phone link (`sim/web/radio.js`).
4. The docs: keep the finding of the owner's iPhone test, take out the instructions for the old mode.
5. Checks: `run.sh build`, `run.sh test`, the touched test files, `verify.py --changed --jobs 8`.

## Not to change
How `live` and `page` work, the audit log's records, the held-back update command (`70`), the wiring in `sim/web/worker.js`
(branch `app-settings` is replacing that).

## Open
- Neither `live` nor `page` has been tried with a real phone.
