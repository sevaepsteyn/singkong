# Progress: main

Larger work is done on branches, each in its own worktree with its own `PROGRESS.md`: see [AGENTS.md](AGENTS.md#worktrees-and-progress).

## Branches in progress
| Branch | Worktree | What it is for | State on 2026-12-26 |
|---|---|---|---|
| `rename-app` | `worktrees/rename-app` | Move `app/` to `software/android/softtuner/` | Done and up to date with main at `dd8cec2`. **Parked by the owner**: not important now. Its full verify is owed (a complete run, as the move changes every check's record). After a merge, move the ignored files in the main folder by hand (see its `PROGRESS.md`) |
| `real-parts` | `worktrees/real-parts` | Running KingSong's battery and display programs in the simulator | Display stages merged. An agent is building charging in our own models, then the battery stages (the owner's word, 2026-12-26) |
| `real-display` | `worktrees/real-display` | The real display: the strip timers' cost, the computer's microphone as its input | An agent is building it |
| `bluetooth` | `worktrees/bluetooth` | A real phone app connected to the simulator over Bluetooth | Merged once (see below). An agent is adding an audit log of every phone command and the option to keep the wheel's flash between runs |
| `architecture` | `worktrees/architecture` | The Architecture panel; panels that pop out into their own windows | Merged once (see below). An agent is making every panel able to pop out |
| `suspension` | `worktrees/suspension` | A fuller suspension: the real hardware as far as public sources show, linkage, adjusters, coupling to the ride, a widget | An agent is writing the plan, then building the first stage |
| `code-reading` | `worktrees/code-reading` | Two open questions read in KingSong's code: the converter input that is never read, the strips' LED counts | An agent is reading |
| `firmware-bugs` | `worktrees/firmware-bugs` | Faults in the controller's program, checked in the emulator and the simulator | Findings committed. **Left out of every merge for now, by the owner's word** |

A branch needs a full `verify.py` pass first, one heavy run at a time. After each merge the
other branches are brought up to date by merging main into them. Worktrees and branches stay after a merge, for more
work. Branches stay on this computer; only main is pushed.

## Merged
- `second-opinion` on 2026-12-26: the rp2040js second opinion on the interrupt rules and the notes on Unicorn. Checked before the merge: its engine test (12 pass), its new probe test, the doc links.
- `verify-speed` on 2026-12-26: `verify.py` runs only what a change calls for, remembers passes, limits its processes, and lets one heavy run go at a time. See [Checking](docs/tools.md#checking).
- `web-performance` on 2026-12-26: the 3D view draws in fewer calls, the worker posts a state per step and gives way between steps. Its worktree stays for more work.
- `sim-performance` on 2026-12-26: hot code is translated to JavaScript functions; a ride runs about 1.9 times faster in Node. Its worktree stays for more work.
- `bluetooth` on 2026-12-26: the study, a Swift helper that makes this Mac the radio, and the live simulated wheel a phone app can connect to (`sim/bluetooth/run.sh live`). KingSong's iPhone app connected to the replay in the owner's test; the live version was not yet tried with a phone. Its worktree stays for more work.
- `3d-models` on 2026-12-26: the wheel and the rider as two drawings, an S16 Pro-like wheel stored as a model file, two riders whose weight and height change the physics, a wheel-only view, a suspension travel bar; recorded rides are off in the page for now. Its worktree stays for more work.
- `architecture` on 2026-12-26: an Architecture panel in the 3D view: the simulated parts by kind, the links between them, lit from counts taken in the running simulator. Its worktree stays for more work; the owner has four questions open on how it looks.
- `real-parts`, the display stages, on 2026-12-26: KingSong's display program runs on its own simulated chip beside the controller and drives the screen and strips; the page's Display choice "KingSong's program"; the Architecture panel draws that chip when it is chosen. The default stays our model.

## On main itself
Main is the copy the owner tests in the browser: keep it committed and passing. Only small fixes are made here directly.

- **Last full verify:** all 82 checks passed on 2026-12-26 with the display stages of `real-parts` merged in: 81 run afresh, 11.0 minutes.
- **Pushed:** `66102a1` is on GitHub (2026-12-26).
- **The 3D view** (`sim/web/`) starts a live ride by default. Looked at in Chrome by the `3d-models` agent with 2.55 on its branch after merging main; not looked at on main itself since the last three merges.
