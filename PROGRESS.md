# Progress: code-reading (engine review, second job on this branch)

Branch `code-reading`, worktree `worktrees/code-reading`, at main `3fd777a` on 2026-12-26.
**State (2026-12-27, 01:17):** done; nothing is being done now. The five points are in main (`97fd95a`). One small commit after
that, on the supply's reserve, is not in main yet.
**Last `verify.py`:** `--changed --since 3fd777a`, main `6a8c58e` merged in, newest versions only: all passed but `3D view, riding`,
which ran into its 45 s limit at a load near 96 and passed when run again by name. The older versions were not run.

## Goal
Five points a code review found in `sim/engine/` (the owner's word: "implement these, starting with verify fixes").

## Done
| | What | Where | Test |
|---|---|---|---|
| 1 | The controller's flash write counts its time from the instruction that writes | `controller.js` | `latch.test.js` |
| 2 | A message of the motion sensor holds the readings of one moment | `sensor.js`, source [68] | `latch.test.js` |
| 3 | A converter's list that nobody looks at takes one clock event; `converter.counted` for those who count measurements | `converter.js`, `sim/web/counters.js` | `converter.test.js`, `unread.test.js` |
| 4 | Without the button, pin PA12 or a charger the chip has no power and runs nothing | `board.js`, `machine.js`, `clock.js`, `drive.js`, `displaychip.js`, `pins.js` | `power.test.js` |
| 5 | The program's idle loop is taken in one go up to the next clock event | `translate.js` | `translate.test.js` |

Written up in `docs/simulator.md`: "The power", "Two faults of time", "Speed of a ride"; and `docs/controller/reference.md`, "Switching on".

**The benchmark's end has changed,** through point 2 alone: `node sim/bench.mjs 255 20` now ends
**`3.885876 km/h, 35.944176 m, pitch -0.013271735`** (was 3.909044, 35.984297, -0.013232633); with display 1.13
`3.893531 km/h, 35.959417 m, pitch -0.013263277`. `test/ahead.test.js` holds the new ones. Points 1, 3, 4 and 5 leave the end as it is.

## After the merge
- The 20 ms reserve that main added in `board.js` was looked at: right for all 20 versions (PA12 comes back 11.7 to 11.9 ms after a long
  press is let go, not within 10). One fault put right, test first: power that came back for a moment did not fill the reserve again.

## Next
Merging the last commit. `verify.py --all-versions translate lockstep ride` if the owner wants the older versions run on the new engine code.

## Open
- That the board's power hangs on PA12, and that the display goes off with it, is likely, not known.
- The ICM-42688-P's datasheet does not say that a message holds one moment's readings; the MPU-6000's register map does.
