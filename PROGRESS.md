# Progress: verify-speed

**Goal:** fix five faults a code review found in `tools/verify.py` and `tools/verify_lib.py`. Started 2026-12-26 23:10.
**State on 2026-12-26 23:30:** done, committed on this branch, not merged. Nothing is being worked on.

| # | Fault | Now |
|---|---|---|
| 1 | `--changed` on main saw nothing after a commit | It compares with the last commit known to have passed, marked in `.git/verify-cache/checked/` |
| 2 | A pass was stored under hashes taken before the wait and the run | The files are read as the check starts and again at its end; if they changed, the pass is not remembered |
| 3 | Three tests read `docs/` pages that were on no check's list | The lists are made from the paths the scripts name; a test guards this |
| 4 | A run that waited repeated what had just passed | It plans again once it has the lock |
| 5 | Ignored files that no check reads were in every key | `firmware/` and `analysis/` are on a check's list only as far as its scripts name them |

**Checked:** `tools/verify_tests.py`, 63 tests pass (13 of the new ones failed before the fixes). For 32 cheap checks the files they really opened were
recorded: all were on their lists, and all 32 passed. By name through `verify.py`: battery model, display model, 3D view notes, links, Python scripts.
**Not checked:** no `--changed` and no full run (stopped by the owner). The long engine tests' lists were read, not recorded.

**Before merging:** this changes every check's key, so no earlier pass counts, and `--changed` on this branch calls for all checks.
After merging, main has no marked commit: use `--changed --since <the merge commit>` the first time.

**Where:** `tools/verify.py`, `tools/verify_lib.py`, `tools/verify_tests.py`, "Checking" in `docs/tools.md`.
