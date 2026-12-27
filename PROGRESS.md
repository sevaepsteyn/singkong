# Progress: crash-physics

Worktree `worktrees/crash-physics`, branch `crash-physics`, made from main at `a6a1a58`.

**Goal (the owner's words):** "improve the crash physics, the rider should fall relatively realistically and the unicycle should do
the same, sometime i've seen unicycles flip before they stop for example".

## Plan
1. `sim/engine/crash.js`: from the moment the wheel goes over, a rigid body that tips, bounces, slides, may go end over end, and comes to rest on a side; the tyre's
   spin and the motor (or its cut) act on it. The controller program's sensors read it. Tests first, with results worked by hand.
2. The rider: runs it out when slow; goes down, slides and stops when fast.
3. The page: draws both, the camera follows, the banner says what happened when it is over.
4. Docs: `docs/simulator.md`, sources from 150 on.

## State
- 2026-12-27 01:40: the code is read; nothing is written yet. **Being done:** the wheel's crash model and its tests.
