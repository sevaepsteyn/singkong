# Progress: verify-speed

**Goal (2026-12-27, the owner's word):** make `tools/verify.py` about ten times faster. The tests ride or start the newest
version of each program only (controller 2.55, display 1.13, battery 2.19) unless `--full` or `--all-versions` is given; and
shorter time limits in the tests.

**State on 2026-12-27 01:05:** done and committed on this branch, up to main at `18bfa28`'s parent. Not merged. Nothing is being worked on.

**Result:** every check with nothing remembered takes 4.2 minutes (13 to 20 before), 1,420 s of processor time (about 4,900
before). A ride test takes 15 to 30 s (1.5 to 3.5 minutes before). A page or style edit calls for 1 to 5 tests (41 before).

## Done
- `pick`, `chosen`, `runs`, `without` in `sim/engine/test/versions.js`; `chosen` in `display-jobs.js`. `each()` takes the chosen
  files when no list is given. The setting is `KS_VERSIONS`: `all`, or numbers such as `254,255`; nothing means the newest.
- The same rule in Python: `EVERY` and `chosen()` in `sim/probe.py` (used by `sim/tests/test_controller.py`,
  `test_display_probe.py`, `test_battery_probe.py`), `RUN` in `tools/emulate_tiltback.py` (also `fault_tiltback.py`), and
  `tools/bms_model.py` leaves 1.91 out.
- Tests that loop over the files themselves: `board`, `chip`, `controller`, `lockstep` in `sim/engine/test/`, `store` in `sim/web/test/`.
- Tests of one older version alone are skipped without it (`limits`: 2.54), or compare only the versions that ran (`findings`, `displaychip`).
- `verify.py`: `--full` (every check, every version), `--all-versions` (with `--changed` or names); a bare run is every check with
  the newest. The versions are part of a check's key; a pass with every version counts for the newest too. With the newest only,
  a many-version test counts as 2 processors, so several run side by side. Three checks lost ", 20 versions" from their names.
- `tools/verify_tests.py`: three new tests of the keys and the setting (66 pass). `versions.test.js`: three new tests of `pick`.
- Docs: "One version of each program" in `docs/tools.md`, a rule in `AGENTS.md`.

- Time limits: the tests' own in `sim/web/test/` cut to 30 to 120 s; `verify.py` stops a test file after 5 minutes (30 with every version).
- Narrower lists: page files, recorded replies and the Bluetooth helper's files call for the tests that name them; listings
  that only people read call for nothing (`UNREAD`); `made.js` and `charging-jobs.js` split from `jobs.js`.
- The probe's Python tests are one check for each file (`Probe: ...`); the tests of `verify.py` are remembered like the others.
- `riding.test.js` (new on main) takes the newest of its four versions.

## Checked
- `verify.py --no-cache`, newest versions: all 143 checks passed in 4.2 minutes (2026-12-27 00:43). After the later changes
  `verify.py` ran the 51 and then 20 checks they called for: all passed. `verify_tests.py`: 70 pass.
- Each of the 16 many-version engine tests on its own with one version: all pass; together about 450 s of processor time
  (about 4,400 s with every version, by the table in `docs/tools.md`).
- `sim.tests.test_controller`, `test_display_probe`, `test_battery_probe`: 30 pass, 1 skipped (1.91).
- `emulate_tiltback.py`, `fault_tiltback.py`, `bms_model.py` by hand.

## Open, not checked
- No `--full` run was made: nothing here was run with every version after the change, other than `limits` with `KS_VERSIONS=254`.
- The fault "a pass is remembered under the hash taken before the wait for the lock" was already fixed on this branch on
  2026-12-26 (`timed()` in `verify.py` reads the files as the check starts; `test_a_pass_is_remembered_for_the_files_as_they_are_when_the_check_starts`).

## Where
`tools/verify.py`, `tools/verify_lib.py`, `tools/verify_tests.py`, `sim/engine/test/versions.js`, "Checking" in `docs/tools.md`.
