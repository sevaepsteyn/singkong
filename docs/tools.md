# Tools, and where the files came from

Run everything from the project folder.

## Setup
`uv` manages Python. Ghidra and Java are in `.tools/`; nothing is installed on the system.
KingSong's firmware is not in this repository. After cloning:

    uv venv && uv pip install -r requirements.txt
    python3 tools/fetch_firmware.py
    python3 tools/decrypt_controller.py
    .venv/bin/python tools/verify.py

This downloads the files from KingSong's server (5 MB with the decrypted copies), checks them against the listed hashes, decrypts the controller files,
and then checks everything. Decrypting needs the `openssl` command. If KingSong removes a file, it cannot be replaced from here, so keep your copies.

`verify.py` works offline and changes nothing. It checks the files, decryption and documentation links, and re-runs every
result the emulator scripts give. Most of its time goes to the simulated rides. Without the Arm toolchain it skips the [rebuilding](#rebuilding) checks.
Without Node.js it skips the tests of the [simulator](simulator.md)'s engine, and says so. How to run only part of it: [Checking](#checking).

Ghidra and Java are only needed to decompile. If `.tools/` is missing, it needs Ghidra 12.2 and JDK 25. On an ARM Mac, Ghidra's decompiler must be built from its bundled source.
`.venv/` and `.tools/` (1.2 GB) can both be deleted and recreated.

## Checking
| Task | Command |
|---|---|
| After a change: the checks that the changed files call for | `.venv/bin/python tools/verify.py --changed` |
| Every check, with the newest version of each program | `.venv/bin/python tools/verify.py` |
| Every check with every version (20 controllers, 11 displays, the older battery): only when the owner asks, for now | `.venv/bin/python tools/verify.py --full` |
| Every version, for the checks that `--changed` or a name chooses | `.venv/bin/python tools/verify.py --all-versions limits` |
| Some checks by name: any whose name contains a word | `.venv/bin/python tools/verify.py limits "display model"` |
| List the checks, and which would run now | `.venv/bin/python tools/verify.py --list` |
| The tests of how `verify.py` chooses | `.venv/bin/python tools/verify_tests.py` |

**One version of each program** (since 2026-12-27, the owner's word). The tests that ride or start KingSong's programs take the
newest only: controller 2.55, display 1.13, battery 2.19. Twenty rides cost 20 times as much as one, and that was nine tenths
of a run. `--full` and `--all-versions` give every version. They set `KS_VERSIONS=all`, which the tests read (`pick` in
`sim/engine/test/versions.js`, `chosen` in `sim/probe.py`, `RUN` in `tools/emulate_tiltback.py`). The same setting works for a
test or tool started by hand: `KS_VERSIONS=all node --test sim/engine/test/ride.test.js`, and `KS_VERSIONS=254,255` names
versions. In the tables below, a command that says "all 20 versions" or "all 11" does so only with that setting.
- **What the newest-only run does not check:** anything these pages say about an older version's behaviour in a ride or from
  power-on, such as 2.54's earlier tilt-back on a low battery, or displays 1.04 and 1.05 lighting the screen with nothing on the
  wire. A test of one older version alone is skipped and says which setting it needs. Run `--full` after a change to the engine
  or to a claim about an older version.
- **Still every version, as they only read the files:** the hashes, decryption, starting memory, the packed RAM values and rebuilding.
- **Remembered passes:** a pass with every version also counts when only the newest is asked for; a pass with the newest does
  not count for `--full`.

Options: `--jobs N` keeps at most N processors busy; `--no-cache` runs checks again that have passed with the same files;
`--no-wait` stops at once if another run holds the lock; `--since BRANCH` compares with a branch or commit other than main.

**What `--changed` runs.** Each check has a list of the files it reads: its own script, every script that one imports or
names, and the firmware, analysis files and pages that those scripts name. Each JavaScript test file is a check of its own, and reads the engine files it imports.
On a branch, `--changed` asks git which files differ from the point where the branch left main, committed or not, and runs the checks that
read one of them. The quick checks always run: packages, firmware and app files, documentation links, that every Python script
can be read, and that the JavaScript no test loads can be read. So a change to pages only takes a few seconds, unless a test
reads the page. The tests of `verify.py` itself (13 s) run again only after a change to a script.
- **A file calls for the tests that read it, not for its whole folder** (since 2026-12-27). `sim/web/index.html` calls for the
  five tests that name it and `style.css` for one; before, each called for all 41 tests of the 3D view. The recorded replies in
  `sim/engine/test/*.json` call for the 1 to 9 tests that name them (before: 109), the Bluetooth helper's files for 1 or 2 (before: 11).
- **Listings that only people read call for nothing:** `analysis/` files that no check lists (`decompiled.c`, `listing.asm`,
  `ramrefs.tsv`, `switches.txt`), `tools/ghidra/`, `.gitignore` (`UNREAD` in `verify.py`). Before, each called for every check.
  Any other file that is on no check's list still calls for every check.
- **Still wide, because the tests do ride on them:** the engine's own scripts (`core.js`, `clock.js`, `bus.js` and the like
  call for about 50 tests each), `requirements.txt`, and `verify.py` itself, whose passes are remembered all the same.
- The made chip is in `sim/engine/test/made.js` and the charger's runs in `charging-jobs.js`, apart from `jobs.js`, so that a
  test which needs only those is not called for by a change to the packs, the display or the charger (the charger: 15 checks, before 42).

**`--changed` on main** compares with the last commit in main's history that is known to have passed, so it also sees what was
committed on main since then. A commit is marked as passed when a run on it ends with no failure, nothing was left uncommitted, and
the run either covered every check or was a `--changed` run that itself started from a marked commit. So a checked branch counts on
main after the merge, but only if main was marked where the branch left it. The marks are in `verify-cache/checked/`, one
empty file for each commit. With no mark in the history, every check is called for. To avoid that, name a commit you trust:
`--changed --since COMMIT`. If there are no marks at all, that run sets the first one when it passes.

**Passes are remembered.** A check that passed is not run again while everything on its list has the same bytes, and Python,
its packages, Node.js and the assembler are the same. Of `verify.py` itself only the functions that carry out the check count,
so a change elsewhere in it does not start everything again. The passes are in `verify-cache/` in git's own folder (`.git/` of the
main folder), which all worktrees share and which is never committed: a check that passed on a branch is not repeated on main
after the merge if the files are the same. Give `--no-cache` to run everything again. Failures are never remembered.
The files are read when the check starts, not when the run does. If one of them changes before the check ends, the run says
so and does not remember the pass: run it again. Files on no list, such as the controller's `decompiled.c`, can be made again without losing any pass.
`KS_VERIFY_CACHE` names another folder.

**One heavy run at a time.** A full run, and any run with a check that starts several processes, first takes a lock that all
worktrees on the computer share (`verify.lock`, also in git's own folder). If another run holds it, the new one says whose it is
and waits. When its turn comes it looks at the files and the remembered passes again, and skips what has passed meanwhile. The system frees the lock when the run ends, however it ends. A run with only quick or single-process checks does not wait. Nor does a run
whose heavy checks all passed before with the same files. A run in the main folder goes ahead of the worktrees' runs that wait,
since merges wait for it. Before a full run, do not run `--changed` as well: the full run covers it, and each takes a turn.
Start the long engine tests through `verify.py`, for example `verify.py limits`, so that they take their turn.

**Processors.** A run keeps at most four fifths of the processors busy (8 of 10 here), unless `--jobs` or the `KS_VERIFY_JOBS` setting says otherwise.
With `--full`, the test files that run all 20 controller versions get that many worker threads (the `KS_JOBS` setting, read in `sim/engine/test/versions.js`)
and run one at a time. With the newest version only, each counts as two processors, so four of them run side by side.

**What a run with `--changed` can miss.** It trusts each check's list, and so do the remembered passes. The lists are made from the
scripts themselves (`Named` in `tools/verify_lib.py`): their imports, and each quoted path without spaces that leads to a file.
A folder of `firmware/` that a script names counts as a whole. In `analysis/`, the files count whose own names the scripts give,
such as every `ram.bin`. So write a path in one piece (`docs/bms/reference.md`), or in Python as `R / 'docs' / 'x.md'`. A path put together in
another way, such as `join(ROOT, 'docs', 'x.md')` in JavaScript, is not seen. `verify_tests.py` checks that each file a test names in one piece is on its check's list. Git does not report changes to files it ignores; the firmware files are still
checked against their hashes every time. A run with `--full --no-cache` misses none of this.

**Where the time goes with every version (`--full`).** Each check run on its own, the old way, on a 10-processor computer (4 fast, 6 slow) on 26 December 2026. Other
agents were working on it, so the load is given: with a load above 10 the clock time says little, and processor time is the better guide.

| Check | Processor time | Clock time | Load |
|---|---|---|---|
| Engine test `limits`: eight kinds of ride, all 20 versions | 1,349 s | 205 s | 107 |
| Engine test `findings` | 738 s | 151 s | 147 |
| Engine test `turning` | 627 s | 133 s | 27 |
| Engine test `packs` | 484 s | 83 s | 31 |
| Engine test `shown` | 288 s | 71 s | 16 |
| Engine test `headlight` | 250 s | 46 s | 111 |
| Engine test `drive` | 187 s | 65 s | 135 |
| Engine test `ride` | 182 s | 25 s | 19 |
| Pictures of the display | 170 s | 107 s | 264 |
| Engine test `lockstep` | 165 s | 51 s | 62 |
| Controller from power-on (now one `Probe:` check for each file of `sim/tests/`) | 133 s | 40 s | 257 |
| Rebuilding with moved code | 95 s | 41 s | 237 |
| Engine test `ready` | 73 s | 15 s | 23 |
| Display from power-on | 51 s | 127 s | 274 |
| Phone, controller and battery | 24 s | 37 s | 242 |
| Engine tests `fuzz`, `board`, `chip`, `controller` | 23, 17, 10 and 10 s | 23, 17, 10 and 14 s | 135 to 240 |
| Controller model | 17 s | 24 s | 248 |
| Tilt-back | 8 s | 14 s | 236 |
| Error numbers | 5 s | 22 s | 239 |
| Each of the other 9 Python checks and 29 test files | 2 s or less | | |

The simulator's engine tests take about 4,400 s of processor time and the Python checks about 520 s: nine tenths of the work is the
20-version rides. The old script ran five checks at once, and its engine check ran three test files at once with nine worker threads each,
so one run could have more than 30 threads busy on 10 processors, and three runs at once about 100.

**How long a run takes now, with the newest versions.** Measured on 27 December 2026 on the same computer, load 4 to 15:

| Run | Time |
|---|---|
| Every check, nothing remembered (`verify.py --no-cache`): 143 checks | 4.2 minutes, 1,420 s of processor time |
| The same with every version, by the table above (not run again since) | 13 to 20 minutes, about 4,900 s |
| Every check again, nothing changed | 3 to 5 seconds |
| After a change to the test helpers that 20 checks read | 90 seconds |
| The slowest single checks: 3D view `riding` 75 s, `lockstep` 55 to 72 s, 3D view `park` 41 to 67 s, `fuzz` 53 s, battery probe 44 s | |
| One ride test such as `verify.py limits`, `turning`, `findings` | 15 to 30 seconds (with every version: 1.5 to 3.5 minutes) |

**Time limits.** `verify.py` stops a test file that is still running after 5 minutes (30 with every version) and counts it as
failed (`LIMIT`, `limited`). The tests' own limits in `sim/web/test/` are 30 to 120 s, about three times what each takes on a
quiet computer; before, they were 2 to 15 minutes, and a test that hung held a run up for that long. On a very busy computer
a limit can end a test that would have passed: run it again by name.

**How long a run with every version takes.** Measured on the same computer and day, with other agents at work (load 5 to 26):

| Run | Time |
|---|---|
| Every check, nothing remembered, 5 of 10 processors (the default when this was measured) | 19.6 minutes |
| Every check, nothing remembered, `--jobs 8` (the default now) | 13.1 minutes |
| Every check again, nothing changed | 1 to 3 seconds |
| `--changed` after a change to pages only (before the tests of whole runs were added to `verify_tests.py`; not measured on a quiet computer since) | 1 to 2 seconds |
| One engine test of all 20 versions, such as `verify.py turning` | 1.5 to 2.4 minutes |
| The old script, every check, about 30 threads busy | about 8 minutes |

A run with nothing remembered is slower than the old script was, because it keeps fewer processors busy: the work is the same,
about 4,500 s of processor time. The gain is that such a run is now rare, and that two of them never run at once. On a quiet
computer, `--jobs 8` brings it close to the old time.

## Firmware files
| Task | Command |
|---|---|
| Check the files against the manifests | `python3 tools/fetch_firmware.py --check` |
| Download any that are missing | `python3 tools/fetch_firmware.py` |
| Look for new versions | `python3 tools/fetch_firmware.py --new` |
| Download them and add them to the manifests | `python3 tools/fetch_firmware.py --new --add` |

It uses the addresses and hashes in each `manifest.csv`, and saves a listed file only if its hash matches. The server gives
no hashes, so for a new file the manifest records the hash of what was downloaded. After downloading controller files, decrypt them as below.

## Controller
| Task | Command |
|---|---|
| Decrypt all files | `python3 tools/decrypt_controller.py` |
| Decompile one version | `tools/ghidra/run.sh KS-S16Pt_v255 analysis/controller/2.55` |
| Does 2.55 limit my wheel? Ends with 0: not limited; 1: limited; 2: the serial number cannot be checked (too short, or with characters other than plain letters and digits); 3: started without one serial number | `python3 tools/check_serial.py SERIAL` |
| Battery commands a phone can send; reaction to battery faults | `.venv/bin/python tools/battery_link.py` |
| Run the tilt-back code of all 20 versions | `.venv/bin/python tools/emulate_tiltback.py` |
| At what speed a serious fault forces a tilt-back, all 20 versions | `.venv/bin/python tools/fault_tiltback.py` |
| Run the readable Python model and check it | `.venv/bin/python tools/controller_model.py` |
| Start a version from power-on and list the hardware registers it uses | `.venv/bin/python -m sim.probe 2.55 20000000` |
| Start a display version the same way, with one made-up message of each kind | `.venv/bin/python -m sim.probe --part display 1.13` |
| Record display 1.13 from power-on for the simulator's LED decoders (`--check` only compares) | `.venv/bin/python -m sim.display_boot` |
| Only the display in the probe, all 11 versions, and that recording | `.venv/bin/python -m unittest sim.tests.test_display_probe sim.tests.test_display_boot` |
| Only the LED decoders and the chip parts for the display | `node --test sim/engine/test/leds.test.js sim/engine/test/display-parts.test.js` |
| Only the rig of several machines and its wires, with programs written in the test | `node --test sim/engine/test/rig.test.js` |
| Only KingSong's display program on its own simulated chip: alone, all 11 versions; then on the controller's wire | `node --test sim/engine/test/displaychip.test.js`, `node --test sim/engine/test/realdisplay.test.js` |
| Only the voice chip's stand-in: made pulses, then the numbers controller 2.55 sends through the display program, and all 11 display versions | `node --test sim/engine/test/voicechip.test.js` |
| Run the tests of that probe | `.venv/bin/python -m unittest discover -s sim/tests -t .` |
| Run the tests of the simulator's JavaScript engine and 3D view (needs Node.js 22 or newer). The rides on all 20 versions take a few minutes; the first run after a change to the engine takes longer, because it puts each version through its first power-on again and keeps the result in the computer's temporary folder | `node --test --test-concurrency=3 sim/engine/test/ sim/web/test/` |
| Only the rides: balancing a rider, the findings, the limits and warnings, turning and falling | `node --test sim/engine/test/ride.test.js sim/engine/test/findings.test.js sim/engine/test/limits.test.js sim/engine/test/turning.test.js` |
| Only charging: the charger model, then what all 20 versions do with a charger | `node --test sim/engine/test/charger.test.js`, `.venv/bin/python tools/verify.py charging` |
| Start a battery program in the boot probe (2.19, 1.91, `boot`), and its tests | `.venv/bin/python -m sim.probe --part battery 2.19`, `.venv/bin/python -m unittest sim.tests.test_battery_probe` |
| Record battery 2.19 from power-on for the simulator's battery chip (`--check` only compares); about a minute | `.venv/bin/python -m sim.battery_boot` |
| Only the battery's simulated chip: its parts one by one, then KingSong's programs on it | `node --test sim/engine/test/bat32.test.js`, `node --test sim/engine/test/batterychip.test.js` |
| Only the battery chip DVC1124 with its cells and bus, then a whole pack: faults, balancing, on the controller's line | `node --test sim/engine/test/dvc1124.test.js`, `node --test sim/engine/test/realpack.test.js` |
| Only the wheel's two batteries: sharing the current, one taken out, real packs that switch off, charging; then in the page's worker | `node --test sim/engine/test/supply.test.js`, `node --test sim/web/test/batteries.test.js` |
| Only the battery packs and the display with all 20 versions | `node --test sim/engine/test/packs.test.js sim/engine/test/shown.test.js` |
| Take the stand-in battery pack's and display's reference replies from KingSong's battery and display programs again (only if those tools change; `--check` compares without writing) | `.venv/bin/python -m sim.pack_frames`, `.venv/bin/python -m sim.display_frames` |
| Set aside for now, to come back (see [simulator.md](simulator.md#future)): record rides. Three rides of 2.55 are kept in `sim/web/rides/`; the page does not play them | `node sim/record.mjs 255` |
| Write the wheel's model file from its drawing, after changing `sim/web/wheel.js` | `node sim/web/models/build.mjs` |
| Measure how fast the simulator runs a ride: the wheel's seconds for each second of the computer's, in Node. Add `cpu` to count processor time | `node sim/bench.mjs 255 20` |
| The same with KingSong's display program 1.13 on a second chip (`wall` counts clock time, `cpu` processor time). A fifth word, `slow`, runs the strip timers one period at a time, to compare | `node sim/bench.mjs 255 20 wall 113` |
| The same with KingSong's battery program 2.19 in both packs, without or with the display program. `packs` is the last word | `node sim/bench.mjs 255 20 cpu none packs`, `node sim/bench.mjs 255 20 cpu 113 packs` |
| The same in a browser, in a worker as the 3D view runs it. Add `&display=113` for the display's own program, `&packs=1` for battery program 2.19 in both packs, and `&slow=1` to it for the strip timers one period at a time | Serve the top folder as for the 3D view, then open `http://localhost:8000/sim/web/bench.html?version=255&seconds=20` |
| Only the check of the simulator's translated code against its one-instruction-at-a-time core, all 20 versions | `node --test sim/engine/test/translate.test.js` |
| What the controller puts on its Bluetooth line, with and without a module and a phone: see [bluetooth-feasibility.md](bluetooth-feasibility.md). About four minutes; not part of `verify.py` | `node sim/bluetooth_line.mjs` |
| The Bluetooth radio's commands, each in one line; the tests of its program (no radio). See [bluetooth-feasibility.md](bluetooth-feasibility.md) | `sim/bluetooth/run.sh help`; `sim/bluetooth/run.sh test` |
| A simulated wheel in the terminal that a phone app can connect to: keys to ride, or `--script`. See [bluetooth-feasibility.md](bluetooth-feasibility.md#8-the-live-simulator-behind-the-helper) | `sim/bluetooth/run.sh live` |
| The tests of the bridge between the simulator and the radio (also run by `verify.py Bluetooth`) | `node --test sim/bluetooth/test/` |
| The radio for the 3D page: a phone app then talks to the wheel the page shows. Prints a key and the address to open. Not at the same time as `live`: only one can be the radio. See [bluetooth-feasibility.md](bluetooth-feasibility.md#12-the-wheel-in-the-3d-page-behind-the-radio) | `sim/bluetooth/run.sh page` |
| A summary of the audit log of what phones wrote to the simulated wheel (`sim/bluetooth/log/audit.jsonl`): by kind, and in full what changes the wheel. `--last` for the last session | `sim/bluetooth/run.sh log` |
| The live wheel that keeps its flash (settings, lock, passwords) between runs, in `sim/bluetooth/state/`; `--fresh` starts anew | `sim/bluetooth/run.sh live --keep` |
| Open the 3D view | In the top folder: `python3 tools/serve.py`, then open `http://localhost:8000/`. Served from there, the page offers the decrypted controller files it finds in `firmware/controller/` for a live ride |
| Only the measurements converter 2 makes and the program never reads (2.55 and 2.37, about 25 s) | `node --test sim/engine/test/unread.test.js` |
| Only start all 20 versions on the JavaScript machine and compare with the probe | `node --test sim/engine/test/controller.test.js` |
| Record a version's start for the JavaScript core to repeat, then repeat it | `.venv/bin/python -m sim.trace 2.55 20000000 /tmp/t.jsonl`, then `node sim/engine/lockstep.js firmware/controller/KS-S16Pt_v255-decrypted.bin /tmp/t.jsonl`. `sim.trace display` and `sim.trace battery` record those programs, for `test/lockstep.test.js` |
| Record a display version's start the same way, with the made-up messages put into its memory | `.venv/bin/python -m sim.trace display 1.13 50000000 /tmp/d.jsonl` |
| Make single-instruction cases with Unicorn, then run them in the JavaScript core | `.venv/bin/python -m sim.fuzz 300 1 /tmp/cases.jsonl`, then `node sim/engine/fuzz.js /tmp/cases.jsonl` (`… cases.jsonl m0plus` makes them for the battery's kind of processor; `test/fuzz.test.js` runs those) |
| Run the interrupt programs on rp2040js again and save what it did (only if the programs change; needs the rp2040js package, which is not kept here) | `npm pack rp2040js@1.4.3`, unpack it, then `node sim/rp2040js_reference.mjs path/to/package > sim/engine/test/rp2040js.json` |
| Show a function | `.venv/bin/python tools/showfn.py analysis/controller/2.55 080183c0` |
| Find uses of a variable | `.venv/bin/python tools/xref.py analysis/controller/2.55 LimitSpeed` |
| Compare two versions | `.venv/bin/python tools/fndiff.py analysis/controller/2.54 analysis/controller/2.55` |
| Save KingSong's release notes | `python3 tools/fetch_release_notes.py` |
| Ask for KingSong's list of error codes, with your own account | `python3 tools/fetch_error_codes.py --login` |

`analysis/controller/` has all 20 versions, but without `decompiled.c` and `listing.asm`: these are not in git, so run `run.sh` for a version before using `showfn.py`
or `fndiff.py` on it. The two 2.48 builds are `2.48-db` and `2.48-B`. `fndiff.py` ignores addresses and
variable names, so it shows where to look, not exact values; open the function with `showfn.py` to read those.

The probe is the first step of a [simulator](simulator.md). That page says what it makes up. Run both commands from the top folder.

`tools/restore_ram.py` is used by `run.sh`. It rebuilds the starting memory and the table of named parameters. In the decompiled controller
code those names start with `p_`.

`run.sh` replaces files only if every step worked. If one fails it exits with an error and leaves just `ghidra.log`. "Cut short" in its output counts
functions where the decompiler gave up partway. The battery builds have one or two each and the display builds one; the controller has none.

Ghidra misreads the jump tables in the controller function that reads battery replies (`0801af94` in 2.55), so `SeedKS.java` corrects them. The `case`
numbers shown in that function are positions in the table, not battery commands.

The model and emulator scripts exit with 1 if a result differs from KingSong's code or from these pages. `fetch_release_notes.py` replaces the saved notes only when every
request has worked.

## Battery and display
| Task | Command |
|---|---|
| Decompile BMS 2.19 | `tools/ghidra/run.sh firmware/bms/KSS16+A_v219_id1049.bin analysis/bms/2.19 0x8003000` |
| Decompile display 1.13 | `tools/ghidra/run.sh firmware/display/KS-S16DIS_v113_id41.bin analysis/display/1.13 0x8004000` |
| Run the readable battery model and check it | `.venv/bin/python tools/bms_model.py` |
| Draw the display's screens and check the message reader | `.venv/bin/python tools/display_model.py` |
| Switch the display on in the emulator and save pictures | `.venv/bin/python tools/boot_display.py` |
| Cause faults and see which error number the display shows | `.venv/bin/python tools/error_codes.py` |
| Cause faults and see which text KingSong's app has for them | `.venv/bin/python tools/app_texts.py` |
| List the Bluetooth commands of KingSong's newer app | `.venv/bin/python tools/app_commands.py` |
| Find a text, a caller or a function in KingSong's newer app | `.venv/bin/python tools/app_code.py show b5db20 3371` |
| Make the pictures in `docs/display/img` again | `.venv/bin/python tools/display_screens.py` |
| Compare two versions, function by function | `.venv/bin/python tools/fndiff.py analysis/bms/2.18 analysis/bms/2.19` |
| Compare two files, instruction by instruction | `.venv/bin/python tools/asmdiff.py OLD.bin NEW.bin 0x8003000` |

`boot_display.py` takes about 15 seconds. It saves `boot.png`, `boot-animation.png` (opens in a web browser) and `font.png` in `rebuild/display/1.13/boot/`,
or in a folder you name. [What it shows](display/overview.md#a-start-from-power-on).

`analysis/` has all 20 battery builds and all 11 display versions. The `KSS16pA` build listed as 2.18 is `bms/2.18-KSS16pA`, and the first display
1.08 is `display/1.08-db`. `showfn.py` and `xref.py` work on all of them as above.

In the older battery program (1.x, 2.88-2.92) 5 to 8 functions per file failed to decompile. `asmdiff.py` covers those too, but only works well on
versions that are nearly the same.

`tools/bdis.py` disassembles a function; it uses `tools/bmsimg.py`. It reads BMS 1.91 unless told otherwise. This shows the first 80
instructions of a display function:

    IMG=firmware/display/KS-S16DIS_v113_id41.bin BASE=0x8004000 .venv/bin/python tools/bdis.py 8004bd4:80

| Image type | `BASE` |
|---|---|
| S16 BMS | `0x8003000` |
| Display | `0x8004000` |
| BMS bootloader | `0x8000000` |
| Controller (decrypted) | `0x8008000` |

## KingSong's app
What was found is in [app.md](app.md). The two versions are listed in `app/manifest.csv` with their address and hash. Save them in `app/` under the names given there;
no script does this. The address of 1.4.173 is on a server whose certificate does not match its name, and it gives the newest version, so the hash can differ later.

Decompiling needs [jadx](https://github.com/skylot/jadx) 1.5.7, unpacked in `.tools/jadx/`, and the JDK. It takes about 15 seconds for each version:

    JAVA_HOME=.tools/jdk-25.0.5.1+2/Contents/Home .tools/jadx/bin/jadx -q --show-bad-code -d app/decompiled/1.3.9 app/SoftTuner_1.3.9.apk

The files and the code made from them belong to KingSong and are not in git. For 1.4.173 this gives little: its own program is in `lib/arm64-v8a/libapp.so`.
`app_commands.py` reads that file directly. `verify.py` runs it only if the app is in `app/`.

`app_code.py` also needs a list of the program's texts and indirect calls, made with [blutter](https://github.com/dedshit/blutter-termux) (commit `7f7fcfd`) in `.tools/blutter/`.
Apply [blutter-dispatch.patch](../tools/blutter-dispatch.patch) first (`git apply`): it adds the table of indirect calls. The build needs CMake, Ninja, a C++ compiler, Capstone, `fmt` and ICU, and downloads
part of Dart. **Start `blutter.py` only inside `.tools/blutter/` and with `--nu`.** Without it, it updates itself with `git reset --hard` in the folder it is started from, which would throw away changes here.
Once built, this takes two seconds:

    unzip -o app/SoftTuner_1.4.173.apk 'lib/arm64-v8a/*' -d app/decompiled/1.4.173-lib
    .tools/blutter/bin/blutter_dartvm3.14.3_android_arm64 -i app/decompiled/1.4.173-lib/lib/arm64-v8a/libapp.so -o app/decompiled/1.4.173-dart

`fetch_error_codes.py` asks for the app's list of error codes. A visitor gets "Please login first", also with all the values below. With `--login` it asks for a KingSong
account in the terminal, sends the password only to KingSong's server over an encrypted connection, and does not save it. The older app's login request (`staff/login`)
refused a real account with "Please login first" (2026-12-25), while a blank one gives "Parameter error". The script now uses the newer app's `staff/staffLogin`, with the older
app's field names. The server understands
it: for an account it does not know, it answers "The account doesn't exist" (code 110016, 2026-12-25). No login has succeeded yet, so the step after it is untested.
The list goes to `app/error-codes.json`, which is not in git.

## Rebuilding
What works and what to watch out for is in [rebuilding.md](rebuilding.md). `PART` is `display` (1.13), `controller` (2.55) or `bms` (2.19).
The source is not in git, because it holds KingSong's whole program.

| Task | Command |
|---|---|
| Make the source, in `rebuild/PART/VERSION/PART.s` | `.venv/bin/python tools/disassemble.py PART` |
| Build it and compare with KingSong's file | `.venv/bin/python tools/build_firmware.py PART` |
| Check that code can be added without breaking the rest | `.venv/bin/python tools/test_rebuild.py` |
| Check the packing of the starting values of RAM, on all files | `.venv/bin/python tools/ram_values.py` |

Building needs the [Arm GNU toolchain](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads) 14.2.Rel1 (`arm-none-eabi`), unpacked in
`.tools/arm-gnu/` (1 GB). Results go to `build/` next to the source. The controller is also written in its encrypted form.
`disassemble.py` does not overwrite a source that exists. To share a change, share the difference (`diff -u`), not the file.

Names in the source keep the original address: `F_08004bd4` is `FUN_08004bd4` in `decompiled.c`. After an edit the real address can differ.
What the scripts know about each file, such as where its tables are, is in `tools/images.py`. Add an entry there for another version.

## TLA+ models
`tla/` holds TLA+ models of the state machines in our own code: the page, its worker and `verify.py`. What they are and what
they found: [state-machines.md](state-machines.md).

| Task | Command |
|---|---|
| Check every model with TLC | `python3 tools/tla_check.py` |
| Only some | `python3 tools/tla_check.py Ride Swap` |
| TLC's shortest example of a property that fails | `python3 tools/tla_check.py --trace Hold NoRideWithoutItsRider` |
| The same in the code before its repairs | add `--old` |

It needs `tla2tools.jar` 1.7.4 in `.tools/tla/` (2.3 MB, from the [TLA+ releases](https://github.com/tlaplus/tlaplus/releases/tag/v1.7.4),
SHA-256 `936a2620...1e050e88`) and the Java in `.tools/`, or any Java on the path. Without the file `verify.py` skips the
"TLA+ models" check and says so. The models, their constants and what each property should give are listed in
`tools/tla_check.py`; a property marked `fails` is one that TLC breaks, and the check passes while it still
does: a fault in the code before its repair, or something that is not true of the code as it is. About 20 seconds for all of them.

## Where the files came from
KingSong's own server, `https://www.kingsong.site/index.php/api/`. Its address was found by reading KingSong's SoftTuner Android app: see
[sources.md](sources.md#how-we-got-here). It was queried as an anonymous visitor on 2026-12-25.

| Request | Returns |
|---|---|
| `swap/updateFail` | Controller firmware list |
| `swap/update` (`firmwareName`, `firmwareVersion`) | Download address for one version |
| `swap/getBMSList` | BMS firmware list |
| `swap/getInstrumentList` | Display firmware list |
| `firmware/getVersionInfo` (name) | KingSong's release notes for the controller |
| `equipment/troublecode` | Error codes with their texts. Refused without a login |

The `swap/` requests are form POSTs, as the app sends them in its visitor mode. `fetch_firmware.py` does this. Each one needs these values:

| Value | Content |
|---|---|
| `sid` | `5f55e6639dda1`: a fixed ID in the app, the same for everyone who does not log in |
| `apiversions`, `lang` | `1.3.9`, `en_US` |
| `temptime` | Current Unix time in seconds |
| `key` | Empty |
| `token` | MD5 of all the other values, sorted by name and joined as `name=value&name=value` |

- An empty request to `swap/updateFail` answers "Please login first". That is because these values are missing: no account is needed.
- The older `www.kingsong.vip` API address no longer works.
- The controller folder has everything on the S16P list except `KS-S16PMT` 2.22, which appears to be for another model.
- Source addresses and hashes are in the `manifest.csv` in each of `firmware/bms/`, `firmware/display/` and
  `firmware/controller/`. The battery and display ones also give dates.
- Decrypted controller files are next to the originals, with `-decrypted` in the name. Their hashes are in `manifest-decrypted.csv`.
