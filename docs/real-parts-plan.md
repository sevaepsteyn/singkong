# Plan: run KingSong's battery and display programs in the simulator

**The display half of this plan is built. Of the battery half, stages B0 to B5 are done: the battery program runs on a simulated chip of its own with a simulated battery chip and cells, on the controller's line, and two packs feed the wheel. The page's choice is not done: see [Where the work stands](#where-the-work-stands).**
The owner has answered the [questions](#6-risks-questions-sizes). The [simulator](simulator.md) runs the controller's program,
and can now run KingSong's display program beside it on a second simulated chip: at the display's box in the page's Architecture panel, the display can be
set to "KingSong's program". The battery packs start as a small model of our own, `sim/engine/pack.js`, made to answer as battery
program 2.19 does; KingSong's battery program can be chosen in its place. This page says how the rest would be built, and what the display stages found.

How each thing below is known is marked: **read** (in our docs or code), **run** (in the Unicorn emulator, by a script in this
repository), **counted** (in the firmware file, on 26 December 2026, by pattern, so data can be miscounted as code), **from memory**
(general knowledge, no document opened) or **likely**. Nothing was tested on a wheel.

## Where the work stands
27 December 2026. Nothing was tested on a display or a battery.

| Stage | State |
|---|---|
| D1 | **Done.** `python -m sim.probe --part display` runs all 11 display files (`sim/display.py`); the wiring table is in [display/reference.md](display/reference.md#chip-wiring). `python -m sim.display_boot` writes `sim/engine/test/display-boot.json`. Tests: `sim/tests/test_display_probe.py`, `test_display_boot.py` |
| S0 | **Done.** A machine has its own speed (`new Machine({ cycles, hz, sleeps })`); with `sleeps`, "wait for interrupt" skips to the next event. `machine.test.js`. The controller's ride did not change by a digit, nor its speed: see below |
| S1 | **Done.** `sim/engine/rig.js`: `Rig`, `SpiWire`, `SerialWire`; `rig.test.js` with programs written in the test |
| D2 | **Done.** `sim/engine/displaychip.js`; `displaychip.test.js` on all 11 files; the core repeats 50 million instructions of 1.13 as Unicorn ran them (`lockstep.test.js`) |
| D3 | **Done.** `sim/engine/leds.js` (LED driver, screen wiring, strip decoder) with `leds.test.js`; the program itself drives them on the JavaScript machine and shows the recorded pictures and colours |
| D4 | **Done.** `realdisplay.test.js`: controller 2.55 and display 1.13 from power-on in a rig; all 20 controllers with 1.13, and all 11 displays with 2.55, for a shorter time |
| D5 | **Done,** with gaps listed [below](#what-the-page-still-needs). The page's Display choice "KingSong's program", the file list, the dots and the four strips; `sim/web/real.js`, `sim/web/test/real.test.js`; looked at in headless Chrome |
| B0, reading only | **Done:** the chip documents were opened and the "Not known" list below corrected. The battery chip is likely a BAT32G157, not a BAT32G139 |
| Charging in our own models | **Done.** A made-up charger (`sim/engine/charger.js`), the board's charging pins, its current into the battery model, the stand-in packs reporting that model; what all 20 controllers do with it (`charging.test.js`, [controller reference](controller/reference.md#charging)); the Charger panel, and the same plug and the level on the Architecture drawing. See [simulator.md](simulator.md#charging) |
| B0 (the probe run) | **Done.** `sim/battery.py`, `sim/tests/test_battery_probe.py`: 2.19 starts from power-on in the probe and answers the controller's four requests; 1.91 and the bootloader start. The wiring is in [bms/reference.md](bms/reference.md#chip-wiring). The controller's battery lines and the battery's unit 1 run at the same speed. **Worth going on:** the program needs few chip parts, and talks to the battery chip by moving two pins itself |
| B1 | **Done.** `new Machine({ small: true })`: a Cortex-M0+, which refuses what that processor does not have (`sim/engine/small.js`). `fuzz.test.js`, `system.test.js`, `core.test.js`; the first 40 million instructions of 2.19 in lock-step with the probe. See [simulator.md](simulator.md#the-smaller-processor-of-the-batterys-chip) |
| B2 | **Done.** `sim/engine/bat32-*.js` (interrupts, flash, pins, serial units, transfers, converter, timer, watchdog) and `batterychip.js`, which joins them. The times and rules are from the user manual of two sister chips [140], found on 27 December, so this was not guesswork; the few made-up places are listed in [simulator.md](simulator.md#the-batterys-chip). `bat32.test.js` (worked by hand), `batterychip.test.js` (2.19 and the bootloader against a recording of the probe, `python -m sim.battery_boot`; all 11 newer files start) |
| B3 | **Done.** `cells.js`, `i2c.js`, `dvc1124.js`; `dvc1124.test.js` by hand from the datasheet [17]. Which register holds what is not in the datasheet and was read in 2.19 ([bms/chips.md](bms/chips.md#dvc1124)) |
| B4 | **Done.** `realpack.js`: 2.19 with those parts, on controller 2.55's line. `realpack.test.js`: its replies against our `Pack` and `pack-frames.json`, eight faults caused physically, balancing, the "in use" rule, the controller's reactions; all eight programs with DVC1124 code start. The idle loop is passed over in one go, so that a pack costs little. See [simulator.md](simulator.md#a-real-pack) |
| B5 | **Done.** `supply.js`: two packs in place of the small `Battery`, each with its own switches; `supply.test.js`. The start through the bootloader; the slow line between the packs; the charger's pin. The motor's current comes from the packs, and with no output on the wheel loses its power. A hard ride on one battery passes a pack's current limit while in use, and the power stays. The small packs now have a battery each too, and either can be taken out. See [simulator.md](simulator.md#the-wheels-two-batteries) |
| B6 | **Done,** without the faults. The page's choice "Battery firmware" for both packs, off when the page opens; the eight programs with DVC1124 code in a list; it keeps up with real time in Chrome together with display 1.13. Not built: controls to cause faults, the fault light. See [simulator.md](simulator.md#in-the-page) |
| B7 | Not started |

**Broken on purpose.** After the stages the new code was changed in one place at a time, and the tests run: 19 places in the
machine's sleeping and its helpers (`machine.js`, `system.js`, `core.js`, `translate.js`), 26 in `rig.js`, 23 in
`displaychip.js`, and 12 in the page's helpers (`real.js`, `programs()` in `firmware.js`). The tests missed 8, 6, 10 and 3 of
them at first. Tests were added until each is caught, except seven:
- Four changed nothing at all. Three of those were checks that did nothing, and they were removed from the code.
- A block of plain registers at the chip's identity address was never read by any program in any run. It was removed, so a
  read there would now stop the run as unknown.
- Two cannot show in a run of KingSong's programs: giving the display's chip a crystal (the program switches none on), and
  feeding a strip from a timer output that is switched off (the program never runs a strip timer that way).

**What it found** (run in the JavaScript simulator; details and addresses in [display/reference.md](display/reference.md#messages-data-byte-0-is-the-type)):
- The real display answers a message in the **second** transfer after it, 40 ms later. Our model answers in the next one.
  The controller does not mind: all 20 versions stand ready with no warning with either.
- Between replies the display sends zeros, with the last reply's check sum left in two bytes.
- Displays 1.04 and 1.05 light the screen with no controller on the wire; 1.06 and later stay dark until a message comes.
- With controller 2.55's own messages the strips light only their first 29, 17, 29 and 65 LEDs while "KS 16" stands. The
  made-up story of `tools/boot_display.py` lights all 80. Answered since by reading the code: the controller's
  light-settings message asks for style 2 of the start-up effect, a wipe that uses only those LEDs
  ([display/reference.md](display/reference.md#screen-and-light-outputs)).

**Speed** (Node 26.15, on a computer other agents were using; more in [simulator.md](simulator.md#the-display-on-its-own-chip)):
| | 20 s of ride took | Times real time | The ride ends at |
|---|---|---|---|
| Controller 2.55 alone, before S0 (`node sim/bench.mjs 255 20`), three runs side by side with the next line | 6.27, 5.91, 5.51 s | 3.2 to 3.6 | 3.909044 km/h, 35.984297 m |
| The same after S0, and after all the display stages | 6.30, 5.57, 5.59 s | 3.2 to 3.6 | the same, digit for digit |
| With display 1.13 on its own chip (`node sim/bench.mjs 255 20 wall 113`) | 17.5 to 18.0 s | 1.11 to 1.14 | 3.896520 km/h, 35.966947 m |
| In headless Chrome 159, in a worker: controller alone | 5.22 s | 3.83 | 3.902616 km/h |
| The same with display 1.13, measured before the bus was made quicker (Node then: 22.2 s) | 19.40 s | 1.03 | |
| Later, with the strip timers working ahead, on a busier computer: Node, one event a period against working ahead | 30.67 against 18.68 s | 0.65 against 1.07 | 3.896520 km/h, 35.966947 m both ways |
| The same in Chrome with a window, in a worker | 25.88 against 11.65 s | 0.77 against 1.72 | 3.889499 km/h, 35.960330 m both ways |

The whole page in headless Chrome, with its 3D picture drawn in software, ran at 0.87 of real time and showed its slow-motion
notice. So real time is only just kept, and on a slower computer it is not. The ride with the real display ends a little
differently because the display's replies come one transfer later, not because the controller runs differently.

**Where the display's time goes.** The display's chip alone costs about 0.55 s for each simulated second. About a quarter is
the program's instructions. Most of the rest is the two strip timers: each turns round 719,000 times a second, and every round is
a clock event and one or three transfers of a compare value. The idle task was not skipped: it is not where the time goes.

### What the page still needs
- **Speed. Done on 26 December 2026** (branch `real-display`): the strip timers work ahead of the clock, and a ride with the
  real display is about twice as fast, with every result the same: [simulator.md](simulator.md#the-strip-timers-work-ahead).
  What is left is the program's own instructions, nearly half of them its idle loop, which has no "wait for interrupt" to skip.
- **Where the four strips are on the wheel.** Not known, so the 3D wheel's two strips show the average colour of all four.
- **The microphone. Done on 26 December 2026** (branch `real-display`): a test tone, a sweep, or the computer's microphone, asked
  for only when chosen: [simulator.md](simulator.md#the-microphone). Not tried with a real microphone.
- **The voice chip's pins. Done on 27 December 2026:** a stand-in reads the number off them: [simulator.md](simulator.md#the-voice-chip). The Find My pins lead nowhere: the S16 Pro has no such module (the owner's word, 2026-12-27).
- **A file chosen by hand.** The page lists the files it finds in `firmware/display/`; there is no chooser for a file from elsewhere.
- **The model's delay.** `display.js` could answer one transfer later, as the real program does. Left as it is so that no
  recorded number changes without the owner's word.
- Looked at only in headless Chrome, not in a window by a person.

## 1. Goal
The page can run, next to the controller's program, the real display program and the real battery program, each on a model of its
own chip, wired to the controller as on the wheel. The rider picks, for each part, our model or KingSong's program, and which version.

**Done means**
- **Display:** all 11 display files start, take the controller's messages over the SPI wire and answer them. The page draws the 16 x 16
  screen and the four light strips from what the program puts on its pins, not from our own rules in `sim/web/screen.js`.
- **Battery:** the newest program (2.19) starts from power-on, reads a model of its battery chip, answers the controller on the
  serial line, and its switch requests reach the simulated battery: if the program switches the output off, the wheel loses power.
  Faults are caused by the cells (a low cell, a hot sensor, too much current), not by setting a flag.
- Every stage has tests written first, and is checked against something other than itself (section 5).
- With both real parts on, the page still says how fast it runs, and the speed is written down. No speed is promised.
- The models stay. They remain the default, the cross-check for the real programs, and the fallback where files are missing.

**Out of scope**
- The display's and the controller's bootloaders: KingSong does not publish them (read: [display/reference.md](display/reference.md#layout)).
- Firmware updates passing through the simulated wires. The battery's bootloader file exists, so this could come later.
- Sound: what the voice chip says is not known, so only the number is read. Find My: the S16 Pro has no such module.
- Packs with the four chained SPI battery chips, until stage B7. That chip is not identified.
- Any claim about a real wheel. A real program on a made-up chip model shows what the program does with the inputs we give it.

## 2. What is known
### Display
| Thing | What is known | How |
|---|---|---|
| Chip | STM32F103/GD32F103 style, 256 KB flash or more: the same family as the controller's | Likely, read: [display/reference.md](display/reference.md#layout) |
| Core | Cortex-M3: 1.13 has about 170 conditional groups ("IT") and about 110 divide instructions | Counted |
| Program | Loads at `0x08004000`; first instruction `0x0800420C`; stack top `0x20005560`; 64 handler entries | Read; the last two counted |
| File | Plain, not encrypted: usable as fetched | Read: [updates.md](updates.md) |
| Clock | 64 MHz, from the chip's own 8 MHz oscillator halved and multiplied by 16; the tick is set to 640,000 cycles | Run, all 11 versions: [chip wiring](display/reference.md#chip-wiring) |
| Link to controller | SPI2 as a slave, 21 bytes each transfer, through the transfer controller (channel 4, interrupt 14). The controller is master on its SPI bus 3 with select on PD2, one transfer every 20 ms | Read and run: [display/reference.md](display/reference.md#link-to-the-controller), [controller/reference.md](controller/reference.md#board-wiring) |
| Chip parts used | 17, the same in all 11 versions; interrupts: transfers 2, 4 and 6, timer 2 (the microphone, 9,997 a second), timer 6 (every 0.5 ms) | Run |
| Screen | Four LED driver chips, each on three pins (table in [display/reference.md](display/reference.md#screen-and-light-outputs)); commands `40`, `C0` + 16 bytes, `88` + brightness. Pins are switched in `0x080056C4` / `0x080056C8` | Run: decoded from the pins, 1,599 pictures equal to the program's own copy at `0x20001A54` |
| Strips | Four strips of 80 LEDs x 3 bytes. Timer 3 channel 3 (PB0) and timer 1 channels 2 to 4 (PA9 to PA11), compare values fed by transfers (channels 2 and 6, interrupts 12 and 16): 66 = 1, 22 = 0. The transfers go round and round by themselves, 339 rounds a second; timer 1 takes three values at a time through its burst address | Run, same script and the probe |
| Supply | PB1, on at 0.12 s, off 50 passes after the last message | Run |
| Timer 6 | Registers at `0x40001000`, interrupt 54 | Run (the script serves it) |
| Microphone | A converter; its calibration is waited for at `0x0800491E` | Run (the script answers it) |
| Other pins | PA0/PA1 voice pulses, PA2 unknown, PA7/PA8 Find My | Read |
| Flash | Update flag page `0x0803D000`; saved colours in 1.11 and 1.12 | Read: [display/changelog.md](display/changelog.md) |
| Versions | 11 files, 1.04 to 1.13, one of them the `KS-S16DISdb` copy of 1.08; all at the same address | Read: `firmware/display/manifest.csv` |

**How far it already runs.** `tools/boot_display.py` runs all of 1.13 from its first instruction for 16 seconds. Its stand-ins show
what a chip model must do: the clocks report ready (`0x080064E8`), converter calibration ends at once, interrupts are given only
when the program is idle, the tick and timer 6 come every 10 ms, and "transfer finished" is set by hand for the message and for
the strips. The messages are made up, not the controller's.

### Battery
| Thing | What is known | How |
|---|---|---|
| Chip | CMSemicon **BAT32G157** (likely): program memory at `0x08000000`, data memory at `0x08500200`, 32 KB RAM, and the port registers the program names. **Not a BAT32G139,** whose memory starts at `0x00000000` | From the maker's files [60], read: [bms/chips.md](bms/chips.md#microcontroller) |
| Core | Cortex-M0+ class. 48 handler entries (16 + 32). 2.19 has almost no instructions beyond the small set: 13 that fit "read or write a special register", and one "wait for interrupt". Its first 40 million instructions run on a core that refuses everything a Cortex-M0+ does not have | Likely; counted; run |
| Program | Loads at `0x08003000`. 2.19: first instruction `0x08003188`, stack top `0x20003F48`. 1.91: stack top `0x20007938` | Read; counted |
| Bootloader | `KSS16+Boot` v28 at `0x08000000`, 10,104 bytes, in `firmware/bms/`. Waits on port 0 pin 3, reads the flag at `0x08500BF1`, jumps to the program | Read: [bms/bootloader.md](bms/bootloader.md) |
| Files | Plain, not encrypted | Read: [updates.md](updates.md) |
| Saved settings | A second flash area from `0x08500000` (`0x08500200` settings, `0x08500BE7`, `0x08500BF1`) | Read |
| Register addresses | Pages most named in 2.19: `0x40006000` (interrupt flags and masks), `0x40020000` (flash and clocks), `0x40040000` (ports), `0x40041000` (serial units and timer), `0x40045000` (converter), by the BAT32G157's register list. `0x40021000` and `0x40082000` are not in that list | Counted; names from [60] |
| Battery chip, newer packs | DVC1124 on I2C, address `0x40`, CRC-8 after each byte; registers and scales in [bms/chips.md](bms/chips.md#dvc1124). Pin P3.4 low at start means this type (`0x200005E0`) | Read, against the datasheet [17] |
| Battery chip, older packs | Four chained SPI chips, PEC15 check, not identified | Read |
| Other devices | A humidity and temperature sensor (task `AHT_Scan`), a clock, a separate memory chip for 500 log entries, a fault light, a charger input, a load input, a button | Read: [bms/overview.md](bms/overview.md), [bms/reference.md](bms/reference.md#tasks) |
| Serial | Text frames `~ … CR`. Two send routines in 2.19, `0x08004BB0` and `0x08004C10`. KingSong's file name for the bootloader says "Uart0_Uart1" | Run (`tools/battery_link.py` replaces both); read in `firmware/bms/manifest.csv` |
| Speed of the line | The controller sends 60 bytes at 9,600 baud, then changes both lines to 115,200 before its first request, in all 20 versions. The battery's serial unit 1 runs at 115,200 too | Run; read: [controller/reference.md](controller/reference.md#board-wiring). They agree |
| Who talks to whom | The controller has two battery lines and asks for pack 1 on both. The battery program passes messages on to a second pack | Run; read. Wiring not known |
| Versions | 20 programs and one bootloader. Two families: old (8 files) and new (12). Eight new ones have DVC1124 code: 2.14, 2.17, 2.18, 2.19, 3.14, 3.16, 3.17, 3.18 | Read: [bms/versions.md](bms/versions.md) |

**How far it already runs.** `tools/battery_link.py` and `tools/bms_model.py` call single functions of 2.19 (and one of
1.91), with memory filled in as at power-on from `analysis/bms/<version>/ram.bin`, all registers as plain memory, and the send and
restart routines replaced. **Since B0 the whole of 2.19 also starts from power-on** in the boot probe (`sim/battery.py`), on a chip whose answers are made up. `sim/engine/test/pack-frames.json` holds what
those calls sent: four replies with every reading zero, and the status with each of 17 fault flags.

### Not known
- **The battery chip's own user manual was not found.** What was opened: the maker's pack for the BAT32G157 with its
  register list, header and driver code [60], its datasheet [61], and the user manual of two sister chips [140], whose registers sit at the
  same places. B2 is written from those. Whether the BAT32G157's parts work as its sisters' do is likely, not known
  ([bms/chips.md](bms/chips.md#microcontroller)).
- Whether the chip really is a BAT32G157: it is the only one of six CMSemicon chips looked at whose addresses fit, but no board
  was seen. Which package, and whether the plain or the "-S" kind. What `0x40082120` and its neighbours are.
- The DVC1124's register list. The datasheet [17] has none; the meanings in [bms/chips.md](bms/chips.md#dvc1124) come from the firmware.
  A model made from them answers what the program expects, which is not proof of what the chip does.
- What the SPI battery chips are. The DVC1006 is a candidate; no datasheet could be opened.
- Which humidity sensor, clock and memory chip the pack has, and on which pins. "AHT" in the task name suggests a kind; not checked.
- The wiring between the controller and the two packs, how a pack learns its number, and what a pack's second serial unit (9,600 baud) is joined to.
- The LED driver chip's marking. The signals are those of the TM1629A datasheet [58], three wires; it is not the two-wire
  TM1640 [57] that this plan first named. [display/reference.md](display/reference.md#screen-and-light-outputs)
- The light strips' LED type. The scheme and colour order are the WS2812B's [59], but three of the program's four times are at or
  outside that datasheet's limits, and its pause is a hair under the 280 µs asked for. The decoder's pause is therefore our own setting.
- Whether the display's idle task can be skipped safely (it has no "wait for interrupt": counted). Not tried: the idle task is not where the simulator's time goes.
- Whether the display's chip-ID check (`0x08009714`) matters when no bootloader runs. Nothing in the program calls it (read).
- Whether older battery versions use chip parts the newest do not. For the display this is answered: all 11 use the same parts (run).
- What a slave SPI sends when the program has given it nothing: the manual [31] does not say. `spi.js` sends 0 and counts it.

## 3. The engine: what can be reused, what is new
**Reuse as it is**
- `clock.js`, `bus.js` (`Part`, `Registers`), `system.js`, `machine.js`: nothing in them is about the controller.
- `core.js` for the display: it is a Cortex-M3 and the program's kinds of instruction are the controller's.
- `core.js` for the battery: likely. The M0+ instructions are a part of the M3's, so the core should run them unchanged. To check,
  not assume: stage B1.
- For the display, the STM32 parts already written from the manual [31]: `pins.js`, `timer.js`, `transfer.js`, `converter.js`,
  `clocks.js`, `flash.js`, `watchdog.js`. The display uses them at the same addresses as the controller does.

**Must change**
- `spi.js`: slave mode. **Done.**
- `timer.js`: a compare value fetched by a transfer on each period, for the strips. **Done;** `transfer.js` needed no change.
  Timer 6 as a plain timer: nothing new was needed.
- `clocks.js`: the display's clock choice. It is the internal oscillator (the tests there cover KingSong's controller settings).
- `core.js`: flash and RAM sizes are fixed (`0x08000000` + 512 KB, `0x20000000` + 128 KB). Both programs fit. The battery's second
  flash area at `0x08500000` is outside; it can be a part on the bus.
- `system.js` for the battery: an M0+ has four levels of urgency and no base-priority mask. A switch, with tests.
- `machine.js`: **done.** "Wait for interrupt" moves the clock to the next event when the machine is built with `sleeps`; the
  battery, which sleeps, will use it. Cycles for an instruction and cycles a second are settings of each machine. Code that
  holds a "wait for interrupt" is not translated, so the check costs the controller nothing: no controller or display file has one (counted).

**New**
- `sim/engine/rig.js`, **a scheduler for two to four machines. Built,** a little differently from the first plan. Each machine
  keeps its own `Clock` in its own cycles. The rig keeps one time in a unit that every chip's cycle divides (72 and 64 MHz give
  576 MHz, which the battery's 48 MHz divides too). As built:
  1. Time is cut into beats of 0.1 ms that always fall at the same moments. In each beat the rig runs every machine up to the
     beat's end, in the order they were added.
  2. When the master of an SPI wire ends a byte or moves its select pin, the rig first brings the slave up to that same time.
     So the answer is the one the other chip had ready then. The master must be added before the slave; a wire that leads
     back to the machine that is running is an error.
  3. A byte on a serial line is handed over at the next beat and arrives one byte time later: 0.2 to 0.3 ms at 115,200 baud.
     So a serial line is late by up to one beat. An SPI wire is exact.
  4. The same programs and inputs always give the same run, whatever the slice size. That was the first test.
- **Wires. Built.** `SerialWire`: two `Serial` parts joined; a byte sent at a speed more than 3 % from the listener's does not
  arrive and is counted (on a real line it would arrive as noise, which `serial.js` does not model; the 3 % is our own
  limit). `SpiWire`: the controller's `spi3` as master, the display's SPI2 as slave, with PD2 as select; a byte goes each way
  when the master's byte ends. Bytes passed while the two ends' settings differ are counted, and none are.
- `sim/engine/displaychip.js`: **built.** `display(image)`, the display program on a machine, as `controller.js` does for the controller; `attach(rig, board, image)` joins it to a board.
- `sim/engine/leds.js`: **built.** The LED driver chip and the strip decoder (section 4).
- For the battery: a new set of chip parts, one file each, `bat32-*.js`, and `batterychip.js` to join them (**built**); `dvc1124.js`; `cells.js` (section 4).
- `sim/probe.py` and `sim/trace.py` take the part as an argument (**done for the display**), so that the display and battery programs can be started in
  Unicorn with every register logged. That is how the controller's wiring was found.

## 4. The world outside each program
### Display
| Device | Model | Gives the page |
|---|---|---|
| Four LED driver chips | A port of `class Chip` in `tools/boot_display.py`: three wires, lowest bit first, 16 bytes of memory, on/off and brightness | 16 rows of 16 dots, and the brightness |
| Four light strips | Read the pulse length of each bit from the timer's compare values: 80 LEDs x 24 bits, long = 1 | 4 x 80 colours. The order green, red, blue is likely |
| Supply pin PB1 | Watched | Screen and strips dark when off |
| Microphone | **Built:** a steady level by default; a test tone, a sweep, or the computer's own microphone, which the owner has allowed ([simulator.md](simulator.md#the-microphone)). The program reads it 9,997 times a second, 64 readings at a time | Music mode can be seen |
| Voice pins PA0/PA1 | **Built:** `sim/engine/voicechip.js` reads the number from the pulses | The last number, how many, and the browser's voice |
| Find My pins PA7/PA8 | Not built: the S16 Pro has no such module (the owner's word, 2026-12-27) | Nothing |
| Chip identity | Not modelled: nothing in the program asks for it in a run, and a read would stop the run as unknown | |

### Battery
| Device | Model | Notes |
|---|---|---|
| Cells | `cells.js`: 20 cells, each with its own charge, a voltage for that charge, and a resistance; current in and out; drain through the balancing resistors when the chip is told to | The curve and the resistances are made up. Replaces the one-resistance `Battery` in `motor.js` when the real program is chosen |
| DVC1124 | `dvc1124.js` on the I2C bus: cell voltages (0.1 mV), current (5 mA a step, likely a 1 mΩ shunt), pack voltage, temperatures, the switch register `0x51`, balancing `0x67`-`0x69`, its own current and short-circuit limits `0x5E`-`0x63`, type register `0x8F` | From the firmware's use, not from a register list |
| The two switches | Follow the chip's switch register. Output off cuts the supply to `Drive`; charge off blocks a charger | How braking current gets in with the charge switch off is [not known](bms/overview.md#not-known) |
| Temperature sensors | Numbers a test or the page sets | Three on DVC1124 packs, four on SPI packs (read) |
| Humidity sensor, clock, log memory | Simple answers, enough for the program to run. Each one is made up until its chip is known | The program likely warns "chip does not answer" kinds of fault if they are silent: to find out in B0 |
| Charger, load input, button, fault light | Pins to drive and to watch | The fault light's blink code can be shown on the page |
| Pin P3.4 | Low: a DVC1124 pack | |
| Serial line | `SerialWire` to the controller, and to the second pack if they are chained | |

**Faults to cause,** each through the cells or the chip and not by a flag: one cell low or high, the pack low or high, too much
current out or in, hot or cold sensors, hot switches, a cell 0.5 V away from the rest, the battery chip silent, the chip's own
cut-off, damp air.

## 5. Stages
Each stage starts with a failing test, as the simulator's own plan did. After each, the new code is broken on purpose in a list of
places and every break must be caught. Each stage ends with its findings in the docs and a line in `tools/verify.py`.

**The display comes first.** Its chip is the controller's family, so the parts and their manual are already here. It already starts
from power-on in Unicorn, with pictures to compare against. It is one chip, not two. And it puts the real dots and the real
strip colours on the page early. The battery needs a chip manual nobody has opened, and has never been started.

### Shared
| | Stage | Failing test first | Checked against | Size |
|---|---|---|---|---|
| S0 | Machines with their own speed and memory map; "wait for interrupt" skips to the next event | `machine.test.js`: a small program that waits; the clock jumps, the interrupt comes at the same cycle as without the skip | The existing tests of all 20 controller versions must not change a number | Small |
| S1 | `rig.js` and the two wires | Two small hand-written programs: one sends bytes on a serial line, the other echoes them; an SPI master and slave swap counted bytes. Same log for slices of 1 instruction and of 20 ms | Values worked out by hand; the simplest scheduler that could be right (one instruction each in turn), as `clock.test.js` does | Medium |

### Display
| | Stage | Failing test first | Checked against | Size |
|---|---|---|---|---|
| D1 | A reference recording. `sim/probe.py --part display` logs every register 1.13 and the other ten use. `sim/display_boot.py` writes `sim/engine/test/display-boot.json` from `tools/boot_display.py`: supply on and off times, screen rows and strip colours at set moments | `sim/tests/test_display_boot.py`: the file matches what the program does now | Unicorn. The wiring table goes into [display/reference.md](display/reference.md) | Small |
| D2 | `displaychip.js`: the program on the machine with the existing parts, plus SPI slave, timer 6 and transfers into compare values | `displaychip.test.js`: all 11 files run 5 s; PB1 goes on; the tick and timer 6 come at their rates; no register outside the modelled parts is used with a made-up answer | The D1 register log; RM0008 [31] for the new modes; lock-step with Unicorn for 1.13's start (`lockstep.js`) | Medium |
| D3 | `leds.js`; made-up messages fed in as an SPI master would | `leds.test.js` with bytes worked out by hand. Then 1.13 with the message script of `boot_display.py`: "KS 16", 85 %, 25 km/h, red strips at alarm 3, "16" | `display-boot.json`; the pins' picture equals the program's own copy at `0x20001A54` at every pass; times within a pass or two of Unicorn's (interrupts come at different moments there) | Small |
| D4 | The real display on the real controller's wire, in the rig | `realdisplay.test.js`: controller 2.55 and display 1.13 from power-on; the display shows "KS 16", then the battery level; the controller's memory at `0x20007769` holds the display's reply | `display-frames.json` for the reply bytes; our `Display` model run beside it on the same messages: same replies, same live status; `sim/web/screen.js` for which screen and which strip colour, not for the digits' shape. Then all 20 controllers with 1.13, and all 11 displays with 2.55 | Medium |
| D5 | The page: the worker builds a rig when "KingSong's program" is chosen; the ride's state carries the dots and strip colours; the Display panel and the 3D model draw them; the version list offers the files found in `firmware/display/`; a file can also be chosen by hand | `sim/web/test/`: the list of display files from the manifest; drawing from given dots and colours | Looked at in Chrome, with the speed written down | Small to medium |

### Battery
| | Stage | Failing test first | Checked against | Size |
|---|---|---|---|---|
| B0 | Find out. Open the chip's manual and record it in [sources.md](sources.md). Start 2.19, 1.91 and the bootloader in the probe and list every register, pin and interrupt | `sim/tests/test_battery_probe.py`: the wiring table in [bms/reference.md](bms/reference.md) matches the run | Unicorn and the manual. **Decides whether the rest is worth doing** | Medium |
| B1 | The core and interrupt rules for an M0+ | The fuzz cases limited to M0+ instructions; `system.test.js` cases for four levels; lock-step of 2.19's start | Unicorn | Small |
| B2 | The chip's parts, one at a time, in the order the probe shows the program needs them | A test per part with values worked out from the manual | The manual; the probe's log | Large |
| B3 | `dvc1124.js` and `cells.js` | Hand-worked: CRC-8 bytes, a reading for a given cell voltage and current, a cell drained while balanced; cells against formulas as `motor.test.js` does | The datasheet [17] where it speaks; the program's own variables for cells, current and temperatures after a few seconds | Large |
| B4 | One real pack on a controller line | `realpack.test.js`: the controller's four requests are answered; the measurements message carries the cells' values | `pack-frames.json` (a pack with all readings zero must send those bytes); our `Pack` with the same cells; then each fault caused physically must set the flag recorded for it, and controller 2.55 must react as the [fault table](controller/reference.md#battery-faults) says. `tools/bms_model.py` for the output switch, cell check and balancing | Medium |
| B5 | Two packs, wired as B0 and the baud rates show; start through the bootloader; the output switch cuts the wheel's supply | A ride where one pack is over its current limit while "in use": power stays. The same at rest: output off after about 1.75 s | [bms/overview.md](bms/overview.md#4-switching-the-output-off) | Medium |
| B6 | The page: battery choice and version list, sliders or buttons for faults, the fault light, the pack's switches shown | `sim/web/test/` for the list and the state | Looked at in Chrome | Small |
| B7 | More versions: first the eight with DVC1124 code, then a model of the SPI chips as the firmware uses them (needed for the other 12, and to see 3.16 to 3.18 replace a temperature) | All versions start and answer; the limits of [bms/versions.md](bms/versions.md) seen by raising a value past each | Our own tables | Large |

### Page, worker and speed
- **The choice.** `screen-kind` in `sim/web/index.html` is switched on (D5); so is `pack-kind` (B6).
  With "Our model" the version picker keeps its present meaning: only the name reported. With "KingSong's program" it lists files.
- **Files.** Battery and display files need no decrypting. `sim/web/firmware.js` already reads `firmware/bms/manifest.csv` and
  `firmware/display/manifest.csv`; it gains a check for which files the server really has, as `available()` does for the
  controller, and the page gains a file chooser for each. Done for the display's list (`displayFiles()`); the chooser for a file from elsewhere is not built. The rule stays: serve only to your own computer.
- **Worker.** `sim/web/worker.js` builds a `Board`, and, when a display file is chosen, a rig holding the board and the display's
  chip, which it runs in the same steps. The models keep their present path, so nothing changes for a rider who does not ask for more.
- **Speed.** The controller alone needs 36 million instructions a second and a ride in Node manages about twice that; in one Chrome
  window it ran at 0.2 to 0.4 of real time ([simulator.md](simulator.md#not-known)), and the owner has seen about 0.7 on a newer laptop. A display at 64 MHz that never sleeps would nearly double the work. So:
  1. Measure first, in D2: instructions a second the display really needs. **Measured:** see [Where the work stands](#where-the-work-stands). The chip's timers cost more than its instructions.
  2. Skip idle time. The battery program waits for interrupts, which S0 makes free. The display's idle task spins; skipping it
     needs proof that nothing is lost: the same pin record with and without the skip.
  3. If that is not enough, the real parts run in slow motion and the page says so, as it does today.
  4. Branch `sim-performance` made the engine faster and is merged. S0 was built on top of it; the controller's ride is as fast as before.
  A second worker for the display is possible but loses the exact step-for-step link unless the two wait for each other.

## 6. Risks, questions, sizes
**Risks**
- The battery chip's own manual was not found; its sister chips' was, and B2 rests on it. Where the two chips differ without our seeing it, the model is wrong.
- The chip may not be a BAT32G157 either. The parts used in B0's runs fit its register list, but a few addresses named in the program do not, and no board was seen.
- A DVC1124 model built from the firmware agrees with the firmware by construction. It cannot show a firmware mistake about the chip.
- Riders may read a simulated pack cutting power as a fact about their wheel. Every screen and page must say what is made up.
- Speed: three or four chips may be too slow for a browser even with idle time skipped.
- The display's times differ from Unicorn's by design (interrupts come when due, not when idle), so D3 compares pictures, not moments.

**Questions for the owner, and the answers** (26 December 2026)
1. Display first, then battery: agreed? **Yes.**
2. May the chip documents be fetched: the battery chip's manual, a TM1640 datasheet, a WS2812 datasheet? **Yes: public documents
   from the makers' or well-known dealers' sites, recorded in [sources.md](sources.md#chip-documents), kept out of the repository.**
3. For the battery, is 2.19 on a DVC1124 pack the right first target? **Yes.**
4. Should a real pack be allowed to cut the simulated wheel's power, so that the rider falls? **Yes.**
5. Two real packs, or one real and one model? **One real and one model to begin with.**
6. Start the battery through its bootloader, or at the program? **At the program first; the bootloader later.**
7. If real time cannot be kept: **slow motion with a notice,** as the page already has.
8. Should the microphone be the computer's own? **The page may use the computer's microphone.**

**For later, not to be built now** (the owner, with answer 8): the display's music mode fed by real sound from other places: music
tracks, streaming services, or the page acting as a Bluetooth audio receiver, with the real spectrum shown from that.

**Sizes,** in order of work: S0 small, S1 medium, D1 small, D2 medium, D3 small, D4 medium, D5 small to medium; then B0 medium,
B1 small, B2 large, B3 large, B4 medium, B5 medium, B6 small, B7 large. The display is about a third of the whole. No dates are given.

## Source
Our own pages and scripts, named above. The counts were made in the files of battery 2.19, 1.91, the bootloader v28 and display
1.13. Chip documents: [17], [19], [31] and [57] to [62] in [sources.md](sources.md#chip-documents).
