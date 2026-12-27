# Progress: code-reading

Branch `code-reading`, worktree `worktrees/code-reading`, made from main at `66102a1` on 2026-12-26.

## Goal
Close two "Not known" entries by reading KingSong's code (the owner's word, 2026-12-26):

1. **Controller:** converter 2 measures pin PA0 sixteen times in every PWM period in the simulator and the program never
   reads the result ([controller/reference.md](docs/controller/reference.md#board-wiring)). Is that KingSong's program, a
   reading our counters miss, or a fault in our converter model (`sim/engine/converter.js`)?
2. **Display:** with controller 2.55's messages, display 1.13 lights only the first 29, 17, 29 and 65 LEDs of its strips
   while "KS 16" shows ([display/reference.md](docs/display/reference.md#not-known)). Real lengths, a pattern, or our decoder?

## Plan
Read the code with `tools/showfn.py` and `tools/xref.py`, run in the simulator where that settles it, write the answers in
`docs/`, add cheap checks to `verify.py`, take the questions off the "Not known" lists.

## Done
Nothing yet.

## Being done (2026-12-26 18:20)
Question 1: reading how controller 2.55 sets up converter 2.

## Next
Question 2. Then the full `verify.py`.

## Open or not checked
Everything.

## Where things are
- Last `verify.py`: none on this branch yet.
