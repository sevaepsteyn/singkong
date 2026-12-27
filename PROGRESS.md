# Progress: verify-speed

**Goal (2026-12-27, the owner's word):** make `tools/verify.py` about ten times faster. The tests ride or start the newest
version of each program only (controller 2.55, display 1.13, battery 2.19) unless `--full` or `--all-versions` is given; and
shorter time limits in the tests.

**State on 2026-12-27 00:25:** the version rule is written and tested, not committed yet. Being done: one timed run of every
check with the newest versions; then the time limits; then the figures in `docs/tools.md`.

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

## Checked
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
