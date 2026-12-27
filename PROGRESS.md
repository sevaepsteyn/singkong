# Progress: real-parts

Branch `real-parts`, worktree `worktrees/real-parts`. Rules for these notes: [AGENTS.md](AGENTS.md#worktrees-and-progress).

## Goal
Run KingSong's own battery and display programs in the simulator, each on its own simulated chip, next to the controller's
program, so that the page can offer "our model" or "KingSong's program" for each.

## Where it stands
The owner answered the plan's eight questions (they are in the plan with the answers). Main is merged in at `794d674`
(`sim-performance`, Bluetooth, the 3D models), and again at `890b66c` (the Architecture panel). The coordinator has given word to go on with the battery stages.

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
- **Done, B0, the battery program in the boot probe:** `sim/battery.py`, `--part battery` in `sim/probe.py`,
  `sim/tests/test_battery_probe.py` (13 tests). Written up in `docs/bms/reference.md` "Chip wiring", `docs/simulator.md`
  "The battery in the probe", `docs/bms/chips.md`, `docs/bms/bootloader.md`, the plan. 2.19 starts from power-on and answers
  the controller's four requests on its serial unit 1.
- **Done, the line speed:** all 20 controllers send 60 bytes at 9,600 baud and change both battery lines to 115,200 before the first
  request (`sim/engine/test/packs.test.js`, job `lineSpeeds`; read in 2.55 at `080139c0`, `08009030`, `0800fc5c`). Written in
  `docs/controller/reference.md`; the old "speeds disagree" question is removed everywhere.

- **Done, B1, the battery's kind of processor:** `new Machine({ small: true })`: `sim/engine/small.js`, `core.js`, `translate.js`,
  `system.js`, `bus.js`; cases `sim.fuzz … m0plus`; `sim.trace battery`; 2.19's first 40 million instructions in lock-step
  (`test/lockstep.test.js`). Broken on purpose in 24 places (`scratch/scripts/break-b1.py`). Source [63].

## Being done now (26 December 2026, 23:00)
Nothing is running. **The charger panel is done and ready to merge**, with main merged in at `6d62d4e`: `sim/engine/charger.js` (`CHARGERS`,
`timeLeft()`), `sim/web/charging.js`, `worker.js` `supply()`, the panel in `index.html` and `app.js`; docs/simulator.md "Charging", sources [64] to [67].
Tests run, one file at a time, all pass: engine `charger`; page `charging`, `choices`, `architecture`, `park`, `worker`; the documentation links.
Whoever merges runs `--changed`. Open: whether a fast charger for the S16 Pro's GX12 port exists; the panel in its own window was
not seen in Chrome (pop-ups blocked); why the program takes error 23 off the display for a second in every ten.

## Next
1. B2: the chip parts in JavaScript, in the order `sim/battery.py` has them (it is the specification to copy: every part
   there is marked as taken from names and driver code).
2. B3: the DVC1124 as a device on two pins (PD05 clock, PD06 data, address `40`/`41`, CRC-8 after each byte: `0x08003BF0` in
   2.19), and charging in the real battery program.
- For B2: ARM's Cortex-M0+ technical manual is in `scratch/docs/armv6m/` too (`t.txt`): its table 3-1 gives cycles for each
  instruction, mostly 1 or 2. The engine's 2 for each is a guess, likely too many, and moves the program's times.

## Where things are
  - Exploring scripts (ignored by git): `scratch/scripts/explore.py` (a probe with the names of the maker's register
    list), `baud.mjs` to `baud4.mjs` (the controller's line speeds); charging scripts `charge-probe.mjs`, `charged*.mjs`.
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
