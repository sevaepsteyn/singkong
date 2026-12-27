# Progress: external-flash

**Goal:** find out what the separate memory chip on the controller board is and what it stores (part 1), model it in the
engine (part 2), and let the page look inside it (part 3). The page calls it "External flash".

Branch `external-flash`, worktree `worktrees/external-flash`, made from main at `da30fd3`.

## Being done now (2026-12-27 02:22)
Part 1: reading the controller 2.55 for every command to the chip and the record's layout.

## Next
- Part 2: `sim/engine/extflash.js`, tests first; wired in `board.js`; the benchmark's end again.
- Part 3: the Architecture box and its card (the `architecture` branch is editing those files too: merge main often).
