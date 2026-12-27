# Progress: code-reading

Branch `code-reading`, worktree `worktrees/code-reading`, main at `bb5b94e` merged in on 2026-12-27.
**Being done now (2026-12-27):** how fast the controller takes its tilt-back away again (the owner: "it feels a bit off now ... let's read
the code"). On the page 2.55's pedals were still about 8° back at a standstill and came level at about 0.5° a second.

## Plan
1. Read 2.55 `080183c0`: target, ramp in and out, what they depend on, which other tilts share it. Compare 2.37, 2.50, 2.54.
2. Run the function alone in the emulator, then compare with a simulated ride that stops.
3. Say whose doing the slow return is; fix only what is in the engine's sensor, board, controller or clock.
4. `docs/controller/reference.md`, `overview.md`, a repeatable check.
