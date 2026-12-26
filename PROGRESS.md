# Progress: main

Larger work is done on branches, each in its own worktree with its own `PROGRESS.md`: see [AGENTS.md](AGENTS.md#worktrees-and-progress).

## Branches in progress
| Branch | Worktree | What it is for | State on 2026-12-26 |
|---|---|---|---|
| `firmware-bugs` | `worktrees/firmware-bugs` | Faults in the controller's program, checked in the emulator and the simulator | Findings committed. **Left out of every merge for now, by the owner's word** |
| `3d-models` | `worktrees/3d-models` | Better 3D models, the wheel apart from the rider, a choice of riders with height and weight | Not started, another session's |
| `real-parts` | `worktrees/real-parts` | Running KingSong's battery and display programs in the simulator | Plan written (`docs/real-parts-plan.md` there); questions for the owner; nothing built |
| `web-performance` | `worktrees/web-performance` | Speed of the 3D view | Done; waits for a full verify, then merge. First in the merge order |
| `rename-app` | `worktrees/rename-app` | Move `app/` to `software/android/softtuner/` | Done; waits for a full verify, then merge. After it, move the ignored files in the main folder by hand: see its `PROGRESS.md` |
| `verify-speed` | `worktrees/verify-speed` | A faster `verify.py`: parts of it by need, and never two full runs at once | In progress. The other full verifies wait for it |
| `sim-performance` | `.claude/worktrees/agent-a6c03e61a189180d3`, to be moved to `worktrees/sim-performance` | Speed of the simulator's engine | In progress |

Merge order agreed with the owner: `web-performance`, `rename-app`, `verify-speed`, then bring the other branches up to date with
main, and `sim-performance` last. Each needs a full `verify.py` pass first. Branches stay on this computer; only main is pushed.

## Merged
- `second-opinion` on 2026-12-26: the rp2040js second opinion on the interrupt rules and the notes on Unicorn. Checked before the merge: its engine test (12 pass), its new probe test, the doc links. The full verify is owed.

## On main itself
Main is the copy the owner tests in the browser: keep it committed and passing. Only small fixes are made here directly.

- **Last full verify:** all 22 checks passed on 2026-12-26, at commit `e026321`. The commits after it changed only `AGENTS.md` and this file.
- **Pushed:** `17f826d` is on GitHub.
- **The 3D view** (`sim/web/`) starts a live ride by default. The last round (headlight from the controller, live chart, sound) was
  checked by tests and in Node, not yet looked at in a browser.
