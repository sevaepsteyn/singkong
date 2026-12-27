# Progress: real-parts

Branch `real-parts`, worktree `worktrees/real-parts`. Rules for these notes: [AGENTS.md](AGENTS.md#worktrees-and-progress).

## Goal
Run KingSong's own battery and display programs in the simulator, each on its own simulated chip, next to the controller's
program, so that the page can offer "our model" or "KingSong's program" for each.

## Where it stands (26 December 2026, 20:57): handed over in B0
The owner answered the plan's eight questions (they are in the plan with the answers). Main is merged in at `794d674`
(`sim-performance`, Bluetooth, the 3D models), and again at `890b66c` (the Architecture panel). The battery stages are not to be started without word from the coordinator.

- **Done, D1:** `python -m sim.probe --part display` runs all 11 display files through one message of each kind
  (`sim/display.py`, `sim/tests/test_display_probe.py`); `python -m sim.display_boot` writes
  `sim/engine/test/display-boot.json` (`sim/tests/test_display_boot.py`). The wiring table is in `docs/display/reference.md`.
- **Done, S0:** a machine has its own speed (`new Machine({ cycles, hz, sleeps })`) and can sleep at "wait for interrupt"
  (`machine.js`, `system.js` `wakes()`, `core.js` `wait`; `test/machine.test.js`).
- **Done, S1:** `sim/engine/rig.js`: `Rig`, `SpiWire`, `SerialWire` (`test/rig.test.js`, with the small assembler `test/thumb.js`).
- **Done, D2:** `sim/engine/displaychip.js`: the display program on its own machine, no made-up answers
  (`test/displaychip.test.js`, jobs in `test/display-jobs.js`); lock-step of 1.13's first 50 million instructions with
  Unicorn (`python -m sim.trace display`, `test/lockstep.test.js`).
- **Done, D3:** 1.13 told the story of `tools/boot_display.py` shows the recorded pictures and strip colours (same test file).
- **Done, D4:** controller and display, each running its own program, joined in a rig (`test/realdisplay.test.js`): all 20
  controllers with 1.13, all 11 displays with 2.55.
- **Done, chip parts and B0's reading:** as before: `spi.js` slave, `timer.js` transfers, sources [57] to [62], `scratch/`.
- **Done, D5:** the page's Display choice "KingSong's program" (`sim/web/worker.js`, `app.js`, `real.js`, `firmware.js`;
  `sim/web/test/real.test.js`); `node sim/bench.mjs 255 20 wall 113` measures a ride with the display's chip.
- **Done:** the new code broken on purpose in 80 places, tests added until every break that can show is caught; the docs
  (`docs/real-parts-plan.md` "Where the work stands", `docs/simulator.md` "The display on its own chip",
  `docs/display/reference.md` "When the reply goes out", `docs/tools.md`).
- **Done, the Architecture panel with the real display:** main's panel merged in (`4eb0fbf`). The panel draws the display
  as the ride has it: our model, or KingSong's program on its own chip (`sim/web/architecture.js` `when`, `VIEWS`, `shows`;
  `drawing.js` `show()`; `counters.js` counts for the display's chip; tests in `sim/web/test/`). The page's file list no
  longer loses display 1.07 (`e025863`).
- **Done, charging in the engine (`2f75a6b`):** `sim/engine/charger.js` (made up: 84 V, 5 A), `board.js` `charger()` and
  `charging` (pins B12 and C1), `drive.js` (charge current into the battery model, converter input 10), `pack.js` `reads()`;
  tests `test/charger.test.js`, `test/pack.test.js`, `test/charging.test.js` (all 20 controllers; jobs `charged` and
  `chargeLimit` in `test/jobs.js`).
- **Done, charging on the page:** `sim/web/worker.js` (messages `charger` and `level`; the packs report the battery
  model), `counters.js`, `architecture.js` (part `charger`, links `charge`, `chargeSense`, `port`, `reported`,
  `reported3`), tests in `sim/web/test/`. Main merged in at `7c56bfe` (panels that pop out, choices on the drawing): the
  charger's plug and the battery level are `.choice` divs on the Charger and Battery boxes (`choices.js`, `index.html`, `app.js`).
- **Done, the worker test that failed under load:** the worker hears a message between two of its turns, which on a busy
  computer is several turns later; the test counted from the moment it sent the message. It now waits until the worker
  has heard (`a6a8148`). Not a timing change from the charger.
- **Done, the charging docs:** `docs/simulator.md` "Charging", `docs/controller/reference.md` "Charging",
  `docs/controller/changelog.md` (2.50, 2.53), `docs/app.md` (`8A` data byte 9), `docs/troubleshooting.md` (error 25
  corrected), `docs/tools.md`, README, the plan page's table.
- **Done, checked (26 December 2026, 20:30), charging in our own models can be merged:** at the commit before this one,
  `verify.py --jobs 8`: all 87 checks passed, 60 run then and 27 from earlier runs with the same files. The page in
  headless Chrome: Battery box, level to 50 %; Charger box, plug in: 5.0 A, the box says "plugged in", the display's
  flags say charging; out again: 0 A. `node sim/bench.mjs 255 20` ends at 3.909044 km/h, 35.984297 m, pitch
  −0.013232633 as before; its time was 10.9 s on a busy computer (5.5 s on a quiet one before the work), so the speed
  is not compared yet. The worker test now also waits for both packs' levels on the display, which came 9 to 25 s after
  the level was set (two runs, 2.55); why so long is not looked into.
- **Merged:** charging in our own models (`decf7e2`) is in main.
- **HANDED OVER (26 December 2026, 20:57), in the middle of B0, the probe run of the battery program.** Nothing of mine is
  running. A fresh agent can carry on from here:

  **Done and committed in B0**
  - `sim/probe.py`: the memory map comes from the class (`plain`, `devices`, `bits`), and `--part battery` is a third part.
  - `sim/battery.py`: `BatteryProbe` for the chip that is likely a BAT32G157, every answer made up from the maker's register
    list and driver code (sources [60]; the files are in `scratch/docs/bat32g157-pack/x/`, ignored by git): flash, the
    interrupt flags and masks, the converter, serial units 0 and 1 (send through the transfer controller, `receive()` to
    give bytes), timer unit 1, pins, the tick counter. `probe_of('2.19' | '1.91' | 'boot')`.
  - `sim/tests/test_battery_probe.py`: 13 tests, all pass (`.venv/bin/python -m unittest sim.tests.test_battery_probe`, 2 min).
  - Written up: `docs/bms/reference.md` "Chip wiring" (parts, the table of pins the test compares, what the run showed),
    `docs/simulator.md` "The battery in the probe", `docs/tools.md`, the plan's table.
  - Findings there: 2.19 starts from power-on and answers the controller's four requests; 48 MHz and a 1 ms tick; serial
    unit 1 at 115,200 takes plain frames as pack 1, unit 0 at 9,600 takes frames with `A5` before them as pack 2; replies
    go out through the transfer controller; the battery chip is talked to by moving pins PD05 and PD06, with no bus part of
    the chip; the firmware's port numbers 0 to 3 are the list's A to D.

  **Half done: found in runs, NOT yet in `docs/` and with no test**
  1. **All 20 controller versions change their battery lines from 9,600 to 115,385 baud** between 0.40 and 0.65 s after
     power-on (`node scratch/scripts/baud2.mjs`, 0.05 s steps; the 60 bytes go out at 9,600). This answers a "Not known" in
     `docs/controller/reference.md` (the bullet "Which battery pack is on which serial line… both lines start at 9,600")
     and the rows "Serial 3" and "Serial 4" of its wiring table, the row "Speed of the line" and a "Not known" bullet in
     `docs/real-parts-plan.md`, and `docs/bms/changelog.md` line 82. To do: write it there, with a test in
     `sim/engine/test/` (a byte's time on serial 3 and 4 before and after), then state that the controller's lines fit the
     pack's unit 1 (likely).
  2. `docs/bms/chips.md` "Microcontroller" still says the pin names are not matched and gives no clock: add 48 MHz, the
     port letters, the software bus. `docs/real-parts-plan.md` "Not known" still lists the pin mapping and the chip's
     speed as open: remove them. `docs/bms/bootloader.md`: port 0 pin 3 is PA03; its banner ` ff ff Ver=1c` on unit 1.
  3. README: nothing added yet for B0 (one line under the simulator is enough).
  4. `verify.py` was NOT run after the B0 work (only the two unittest files above, which pass). Run
     `.venv/bin/python tools/verify.py` once, after merging main.

  **Next three steps**
  1. Finish the write-up above (items 1 to 3), merge main, one full `verify.py`, report B0 to the coordinator.
  2. B1: the engine's core and interrupt rules for an M0+ (`docs/real-parts-plan.md`, stages). The battery's interrupts are
     64 sources on 32 handlers with a flag and a mask byte each; the processor's own switch for each handler is on from the start.
  3. B2: the chip parts in JavaScript, in the order `sim/battery.py` has them (it is the specification to copy: every part
     there is marked as taken from names and driver code). Then B3: the DVC1124 as a device on two pins (PD05 clock, PD06
     data, address `40`/`41`, CRC-8 after each byte: `0x08003BF0` in 2.19), and charging in the real battery program.

  **Where things are**
  - Exploring scripts (ignored by git): `scratch/scripts/explore.py` (a probe with the names of the maker's register
    list), `baud.mjs`, `baud2.mjs` (the controller's line speeds); charging scripts `charge-probe.mjs`, `charged*.mjs`.
  - The maker's files: `scratch/docs/bat32g157-pack/x/` (`SVD/BAT32G157.svd`, `Driver/src/*.c`, `Device/Include/*.h`).
  - Decompiled 2.19: `.venv/bin/python tools/showfn.py analysis/bms/2.19 <address>`.

  **Open questions** (none blocks; for the owner or the next agent)
  - What serial unit 0 of a pack (9,600 baud, `A5`/`AA` before each frame, pack number 2) is joined to on an S16 Pro: the
    controller asks for pack 1 on both of its lines.
  - What devices sit on the pins marked "Not traced" in the wiring table, and what the extra status flag of a pack with
    silent devices means.
  - Why 1.91 answers no request within 3 s in the probe.

## Open, or not checked
- No user manual for the BAT32G157 was found; only its register list, header, driver code and datasheet.
- What the page still lacks for the real display is listed in `docs/real-parts-plan.md`, "What the page still needs".
- `tools/boot_display.py` gives the display program no timer 2 interrupt. It was left as it is.
- Last check, 26 December 2026, 17:30, at `e025863`: `verify.py --jobs 8`: all 82 checks passed, 19 run then and 63 taken
  from earlier runs with the same files. `node --test sim/web/test/`: 84 pass. `node sim/bench.mjs 255 20`: 5.48 s, ending
  at 3.909044 km/h as before the work. The page was looked at in headless Chrome with each display choice and the
  Architecture panel open: no errors but a missing favicon. Not looked at in a window by a person.
- Next, if asked: the strip timers worked out only when needed, for speed; the microphone; the battery stages.
