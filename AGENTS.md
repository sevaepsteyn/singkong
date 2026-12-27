# Instructions for coding agents

A study of the KingSong S16 Pro's firmware: controller, battery (`bms`) and display. Start with [README.md](README.md);
commands and setup are in [docs/tools.md](docs/tools.md).

## Rules
- **Never commit KingSong's firmware.** `firmware/**/*.bin` is ignored by git; do not force-add it. Do not delete the local copies either.
  The source in `rebuild/` builds to the same files, so it is ignored too. Share changes to it as a diff.
- **Do not edit `analysis/` by hand.** `tools/ghidra/run.sh` generates it.
- **Do not commit the controller's decompiled code** (`decompiled.c` and `listing.asm`). It is ignored by git and is made on each computer.
- **Check every change with `tools/verify.py`.** It works offline and must pass. See [Checking](docs/tools.md#checking).
  - After a change: `.venv/bin/python tools/verify.py --changed`. It runs the checks that the changed files call for.
    For a change to pages only, that takes seconds. (For now this is run at merge time only: see below.)
  - **Loosened for now (2026-12-26, the owner's word, to keep work moving; tighten again later if wanted):**
    - An agent on a branch runs only the tests of the files it touched, one file at a time (`node --test <file>`, or
      `verify.py <name>` for a long engine test), and says in its report which it ran. It does not run `--changed` or the full run.
    - Whoever merges the branch runs `--changed` on it with main merged in, once, at merge time. No full run is needed for that.
    - No full run (`.venv/bin/python tools/verify.py --full`, every check with every version) is made for now, on main or anywhere, unless the owner asks
      for one. Small fixes on main need only the tests of the files they touch. A full run should be made before the rules
      are tightened again; until then main is checked only piece by piece.
    - A check that fails only because the computer is busy (a time limit, with a high load) may be run again by its name on its
      own; say so in the report. A check that fails for any other reason still stops the merge.
    - The stricter rule this replaces: every check before a branch is merged, and again on main after each merge.
  - **The tests run the newest version of each program only** (controller 2.55, display 1.13, battery 2.19; the owner's word,
    2026-12-27). `verify.py --full`, or `--all-versions` with `--changed` or a name, runs every version; for a test started by
    hand, set `KS_VERSIONS=all` or `KS_VERSIONS=254`. Use it when the change is about an older version. In a new test, take the
    files from `chosen` or `pick()` in `sim/engine/test/versions.js` (`chosen()` in `sim/probe.py`), not the whole list.
  - Only one heavy run goes on at a time on this computer: a second one waits for the first. Start long test runs through
    `verify.py`, such as `verify.py limits` for one engine test, and not with `node --test` on the whole folder, so that they take their turn.
  - Before a full run, do not run `--changed` as well: the full run covers it, and each waits for its turn. A run on main goes first.
    Do not start a full run in a worktree unless asked.
- These scripts contact KingSong's server: `fetch_firmware.py`, `fetch_release_notes.py` and `fetch_error_codes.py`. Run them only when needed.
  Give a new kind of request its own script, and add it here and to [docs/tools.md](docs/tools.md).

## Worktrees and progress
Several agents work on this project at once, and the main folder is shared between them.

- **Do anything larger than a small fix on its own branch, in its own worktree**: `git worktree add worktrees/<name> -b <name> main`.
  Git ignores the firmware, the decompiled code and `.venv`, so a new worktree lacks them. Copy the ignored files from the main folder,
  and link `.venv`, `.tools` and the files in `app/` to the ones there.
- **Keep a `PROGRESS.md` at the top of each worktree**, committed on its branch. It gives the goal, the plan or a link to it, what is done,
  what is being done, what is next, what is open or not checked, and where things are: files, commands, the last `verify.py` result.
- **A new worktree starts with a copy of main's `PROGRESS.md`. Replace it first thing,** before any other work, with notes on this
  branch's own work only, and commit that. A branch's `PROGRESS.md` is about what that branch is doing, not about the project or the
  other branches.
- **The main branch has one too.** It lists the branches in progress, one line each, and any work being done on main itself.
- **Read `PROGRESS.md` before starting.** It should be enough to pick the work up without the chat it came from.
- **Bring `PROGRESS.md` up to date at each milestone, not only at the end,** and commit it: when a step is finished, when the plan
  changes, when something is found, and before a long run. The owner looks at it to see what an agent is working on right now, so
  "what is being done" must be true at any moment, with the date and time.
- **At the end of each piece of work,** write down what matters in `docs/`, as the next section says, then bring `PROGRESS.md` up to date
  and commit both. Findings go in `docs/`; `PROGRESS.md` only says where the work stands.
- **When a branch is merged,** keep main's `PROGRESS.md`, and take the branch off its list.

## Document every finding
Write a finding down in `docs/` as part of the same change. One that exists only in a chat or a commit message is lost.

- **Where:** the matching page in `docs/<part>/`: `overview.md` for how it works, `reference.md` for limits, tables and addresses,
  `changelog.md` for differences between versions. Link a new page from the README. If it matters to riders, add it to the README too.
- **How it is known:** run in the emulator, read in the code, from a source, or "likely" for inference. Nothing was tested on a wheel.
- **What it applies to:** give the version and the function's address, so that someone else can check it.
- **How to repeat it:** if a script can check it, add the check to `tools/` and to `verify.py`.
- **What is still open:** put unanswered questions under "Not known" on that page. When one is answered, remove it there and anywhere else it is listed.
- **Corrections:** fix every page that repeats the old claim, and the expected values in the scripts.
- Riders may rely on these pages for safety. Do not state more than the evidence shows.

## Document every source
All sources are in [docs/sources.md](docs/sources.md), numbered.

- Add anything you use: projects, forum posts, videos, datasheets, apps, tools. Give the link, author, date read, and what it was used for.
- Give a project's licence, or "None stated". Do not copy material into the repository unless the licence allows it.
- Cite the source next to the claim it supports, and list it under "Source" on that page. Page numbers can differ from those in `sources.md`.
- Cite only what you opened yourself. Say so if you only saw a search summary, and list pages that gave nothing separately.
- Keep other people's claims apart from our own reading of the code. If they disagree, say so.
- For a new firmware file, record its address, hash and version in `manifest.csv`. `fetch_firmware.py --new --add` does this.

## Reading the code
- `tools/showfn.py` prints one function and `tools/xref.py` finds uses of a variable. The `decompiled.c` files are too big to read whole.
- Load addresses: controller (decrypted) `0x8008000`, battery `0x8003000`, display `0x8004000`, battery bootloader `0x8000000`.
- Controller units: 4096 = 1°, 1000 = 1 km/h, 100 = 1 V, 30,000 = full motor drive.
- `emulate_tiltback.py` and `battery_link.py` show how to run a single function in the emulator. `sim/probe.py` runs a whole controller program from power-on: see [docs/simulator.md](docs/simulator.md).

## Test first, where it makes sense
Writing the test before the code is the preferred way here when it fits the work. Use judgement; it is not a rule for every change.

- **It fits** new logic with a clear right answer, and fixes: write a test that fails for the right reason (for a fix, one that shows
  the fault), then the code that makes it pass.
- **It does not fit** everything: exploring what KingSong's code does, documentation, how a page looks, small changes to wiring or
  layout. There, check the work some other way and say how.
- Take expected values from somewhere other than the code under test where you can: a formula worked by hand, a datasheet, KingSong's
  program run in the emulator, or a recorded run.
- A change that should not alter behaviour, such as a speed-up, needs no new test; the existing ones must still pass.

## Style
- Python: standard library plus the packages pinned in `requirements.txt`. Explain each function with a short comment.
- JavaScript (`sim/engine/`): no packages, so that it runs in a browser as it is. Tests use Node's own runner.
- Docs: short, plain words, for riders as well as engineers. Put addresses in the reference pages.
