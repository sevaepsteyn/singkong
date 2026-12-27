# Progress: verify-speed

**Goal:** fix five faults a code review found in `tools/verify.py` and `tools/verify_lib.py`. Started 2026-12-26 23:10.
Only the tests of the touched files are run (`tools/verify_tests.py`, cheap checks by name): no `--changed`, no full run.

| # | Fault | State |
|---|---|---|
| 1 | `--changed` on main sees nothing after a commit | failing test being written |
| 2 | A pass is stored under hashes taken before the wait and the run | failing test being written |
| 3 | Three tests read `docs/` pages that are on no check's list | failing test being written |
| 4 | A run that waited repeats what the run before it just passed | failing test being written |
| 5 | Ignored files that no check reads are in every key | failing test being written |

**Where:** `tools/verify.py`, `tools/verify_lib.py`, `tools/verify_tests.py`, "Checking" in `docs/tools.md`.
