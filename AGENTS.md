# Instructions for coding agents

A study of the KingSong S16 Pro's firmware: controller, battery (`bms`) and display. Start with [README.md](README.md);
commands and setup are in [docs/tools.md](docs/tools.md).

## Rules
- **Never commit KingSong's firmware.** `firmware/**/*.bin` is ignored by git; do not force-add it. Do not delete the local copies either.
  The source in `rebuild/` builds to the same files, so it is ignored too. Share changes to it as a diff.
- **Do not edit `analysis/` by hand.** `tools/ghidra/run.sh` generates it.
- **Do not commit the controller's decompiled code** (`decompiled.c` and `listing.asm`). It is ignored by git and is made on each computer.
- **Run `.venv/bin/python tools/verify.py` after any change.** It takes about eight minutes, works offline and must pass.
- These scripts contact KingSong's server: `fetch_firmware.py`, `fetch_release_notes.py` and `fetch_error_codes.py`. Run them only when needed.
  Give a new kind of request its own script, and add it here and to [docs/tools.md](docs/tools.md).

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

## Style
- Python: standard library plus the packages pinned in `requirements.txt`. Explain each function with a short comment.
- JavaScript (`sim/engine/`): no packages, so that it runs in a browser as it is. Tests use Node's own runner. Write the failing test first.
- Docs: short, plain words, for riders as well as engineers. Put addresses in the reference pages.
