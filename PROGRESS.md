# Progress: main

Larger work is done on branches, each in its own worktree with its own `PROGRESS.md`: see [AGENTS.md](AGENTS.md#worktrees-and-progress).

## Branches in progress
| Branch | Worktree | What it is for | State on 2026-12-26 |
|---|---|---|---|
| `rename-app` | `worktrees/rename-app` | Move `app/` to `software/android/softtuner/` | Done; waits for its full verify, then merge. After it, move the ignored files in the main folder by hand (see its `PROGRESS.md`) and set `APP` in `tools/verify.py` |
| `bluetooth` | `worktrees/bluetooth` | Whether a real phone app could connect to the simulator over Bluetooth | Study written (`docs/bluetooth-feasibility.md` there). An agent is building a Swift helper for a first trial with the owner's iPhone |
| `sim-performance` | `worktrees/sim-performance` | Speed of the simulator's engine | Done; waits for its full verify, then merge. Last in the merge order |
| `3d-models` | `worktrees/3d-models` | Better 3D models, the wheel apart from the rider, a choice of riders with height and weight | An agent is building it |
| `real-parts` | `worktrees/real-parts` | Running KingSong's battery and display programs in the simulator | Plan in `docs/real-parts-plan.md` there. An agent is building the display stages; the stages that change the engine's core wait for `sim-performance` |
| `firmware-bugs` | `worktrees/firmware-bugs` | Faults in the controller's program, checked in the emulator and the simulator | Findings committed. **Left out of every merge for now, by the owner's word** |

Merge order agreed with the owner: `rename-app`, `bluetooth`, then `sim-performance`. Each needs a full
`verify.py` pass first, one at a time. After each merge the other branches are brought up to date by merging main into them.
Branches stay on this computer; only main is pushed.

## Merged
- `second-opinion` on 2026-12-26: the rp2040js second opinion on the interrupt rules and the notes on Unicorn. Checked before the merge: its engine test (12 pass), its new probe test, the doc links.
- `verify-speed` on 2026-12-26: `verify.py` runs only what a change calls for, remembers passes, limits its processes, and lets one heavy run go at a time. See [Checking](docs/tools.md#checking).
- `web-performance` on 2026-12-26: the 3D view draws in fewer calls, the worker posts a state per step and gives way between steps. Its worktree stays for more work.

## On main itself
Main is the copy the owner tests in the browser: keep it committed and passing. Only small fixes are made here directly.

- **Last full verify:** all 65 checks passed on 2026-12-26 (13.6 minutes, `--jobs 8`), with `second-opinion` and `verify-speed` merged in. After each later merge the full run is repeated; passes with the same files are re-used.
- **Pushed:** `17f826d` is on GitHub.
- **The 3D view** (`sim/web/`) starts a live ride by default. The last round (headlight from the controller, live chart, sound) was
  checked by tests and in Node, not yet looked at in a browser.
