# Progress: main

Larger work is done on branches, each in its own worktree with its own `PROGRESS.md`: see [AGENTS.md](AGENTS.md#worktrees-and-progress).

## Branches in progress
| Branch | Worktree | What it is for | State on 2026-12-26 |
|---|---|---|---|
| `rename-app` | `worktrees/rename-app` | Move `app/` to `software/android/softtuner/` | Done and up to date with main at `dd8cec2`. **Parked by the owner**: not important now. Its full verify is owed (a complete run, as the move changes every check's record). After a merge, move the ignored files in the main folder by hand (see its `PROGRESS.md`) |
| `real-parts` | `worktrees/real-parts` | Running KingSong's battery and display programs in the simulator | Display in the boot probe, decoders and chip parts done. The stages that change the engine's core can start now that main carries `sim-performance` |
| `firmware-bugs` | `worktrees/firmware-bugs` | Faults in the controller's program, checked in the emulator and the simulator | Findings committed. **Left out of every merge for now, by the owner's word** |

Next to merge: `real-parts`, stage by stage, each after a full `verify.py` pass, one heavy run at a time. After each merge
the other branches are brought up to date by merging main into them. Worktrees and branches stay after a merge, for more
work. Branches stay on this computer; only main is pushed.

## Merged
- `second-opinion` on 2026-12-26: the rp2040js second opinion on the interrupt rules and the notes on Unicorn. Checked before the merge: its engine test (12 pass), its new probe test, the doc links.
- `verify-speed` on 2026-12-26: `verify.py` runs only what a change calls for, remembers passes, limits its processes, and lets one heavy run go at a time. See [Checking](docs/tools.md#checking).
- `web-performance` on 2026-12-26: the 3D view draws in fewer calls, the worker posts a state per step and gives way between steps. Its worktree stays for more work.
- `sim-performance` on 2026-12-26: hot code is translated to JavaScript functions; a ride runs about 1.9 times faster in Node. Its worktree stays for more work.
- `bluetooth` on 2026-12-26: the study, a Swift helper that makes this Mac the radio, and the live simulated wheel a phone app can connect to (`sim/bluetooth/run.sh live`). KingSong's iPhone app connected to the replay in the owner's test; the live version was not yet tried with a phone. Its worktree stays for more work.
- `3d-models` on 2026-12-26: the wheel and the rider as two drawings, an S16 Pro-like wheel stored as a model file, two riders whose weight and height change the physics, a wheel-only view, a suspension travel bar; recorded rides are off in the page for now. Its worktree stays for more work.
- `architecture` on 2026-12-26: an Architecture panel in the 3D view: the simulated parts by kind, the links between them, lit from counts taken in the running simulator. Its worktree stays for more work; the owner has four questions open on how it looks.

## On main itself
Main is the copy the owner tests in the browser: keep it committed and passing. Only small fixes are made here directly.

- **Last full verify:** all 76 checks passed on 2026-12-26 with `architecture` merged in (passes with the same files re-used).
- **Pushed:** `17f826d` is on GitHub.
- **The 3D view** (`sim/web/`) starts a live ride by default. Looked at in Chrome by the `3d-models` agent with 2.55 on its branch after merging main; not looked at on main itself since the last three merges.
