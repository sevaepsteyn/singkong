# Progress: real-parts

Branch `real-parts`, worktree `worktrees/real-parts`. Rules for these notes: [AGENTS.md](AGENTS.md#worktrees-and-progress).

## Goal
Run KingSong's own battery and display programs in the simulator, each on its own simulated chip, next to the controller's
program, so that the page can offer "our model" or "KingSong's program" for each.

## Where it stands (26 December 2026, 14:00)
- **Done:** the plan, [docs/real-parts-plan.md](docs/real-parts-plan.md), and a link to it from the README. Nothing is built.
- **Being done now:** nothing. The work waits for the owner's answers to the questions at the end of the plan.
- **Next,** once answered: stage S0 of the plan (machines with their own speed and memory map), then the display stages.
  Start from main after `sim-performance` is merged, because S0 changes the same engine files.

## Open, or not checked
- The plan's eight questions for the owner. The first three: display first and then battery? May the chip documents be
  fetched (the battery chip's manual, the LED driver's and the strip LEDs' datasheets)? Is battery program 2.19 the first target?
- The battery's microcontroller is not confirmed and its manual was not opened: the plan's largest gap.
- `tools/verify.py` was not run on this branch; it changed only documents. The doc-link check passed when the plan was written.
- The branch is behind main. The page's switched-off choice between model and program is on main, not here.
