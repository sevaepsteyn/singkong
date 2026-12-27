# Simulator

KingSong's whole controller program, run instruction by instruction on a model of its chip, against a simulated motor,
battery, wheel and rider, so that findings such as [late tilt-back](controller/tilt-back.md) can be watched and tested as rides.

**All nine steps of the [plan](#plan) exist.** Every one of the 20 controller versions starts, balances a model rider,
rides, turns and is shown in a [3D view](#recordings-and-the-3d-view) in the browser. **Nothing here says how a real
wheel behaves:** the rider, the tyre and several values of the motor and battery are made up, and nothing was tested on
a wheel. What the rides do show is what the program does with given inputs.

The simulator itself is written in JavaScript, in `sim/engine/`, so that it can run in a browser. It needs no packages; the tests run
in Node.js 22 or newer. The probe stays in Python: it is the reference that the JavaScript code is checked against.

## Boot probe
`sim/probe.py` starts a controller program from its reset address, as at power-on, and logs every hardware register it uses.

```
.venv/bin/python -m sim.probe 2.55 20000000        version, number of instructions
.venv/bin/python -m unittest discover -s sim/tests -t .
```

The report lists each register with its name, how often it was read and written, where in the program it was first used, its last
value and the values written. It ends with the interrupts the program switched on and the made-up answers that were needed.

What it found is in [controller/reference.md](controller/reference.md#board-wiring): the pins, the timers, the serial lines, the motion
sensor's bus. All 20 controller versions start in it and set the board up the same way, apart from one timer value.

**The display program** runs in it too: `.venv/bin/python -m sim.probe --part display 1.13`. `sim/display.py` adds what that
program needs beyond the tick: the updates of timers 2 and 6, a made-up message from the controller every 20 ms (one of each
kind, 2.25 s in all), and the end of each round of the light strips' transfers. All 11 display versions run the whole story
and use the same 17 chip parts: [display/reference.md](display/reference.md#chip-wiring). Made up there: no byte moves on the SPI
wire (a message is put straight into the program's memory), the microphone reads 0, and time is two cycles an instruction.
`python -m sim.display_boot` keeps a second recording, made with `tools/boot_display.py`: the supply pin, and at six moments the
pins of a screen refresh and the strips' compare values, in `sim/engine/test/display-boot.json`.
This is the first stage of [running the display's own program](real-parts-plan.md) in the simulator.

### The battery in the probe
`python -m sim.probe --part battery [2.19 | 1.91 | boot | another version]` starts a battery program on what is likely its
chip, a CMSemicon BAT32G157 (`sim/battery.py`). **It was written before any manual was found**; the engine's own [battery chip](#the-batterys-chip) follows one. Where a register is and what its
bits are called is from the maker's register list; how it is used is from the maker's driver code, which KingSong's
program repeats nearly word for word ([sources](sources.md) [60]). Every answer below is made up from those two, and
none says how the chip behaves in time:

- flash reports "finished" at once; the converter finishes at once and gives half of its range for every input;
- each interrupt source has a flag byte and a mask byte, and asks for its handler when flagged and not masked;
- a serial unit's speed is worked out by the driver code's formula; bytes can be given to a unit from outside;
- the transfer controller sends a block of bytes to a serial unit, one byte's time apart;
- timer unit 1's channels ask after (count + 1) x divider cycles; the tick counter counts down;
- pins read 0 unless set; **no device on the pins answers**: not the battery chip, not the sensors, not the memory.

Program 2.19 is given the bootloader's bytes below it, as in a pack, because its clock comes from an option byte there.
It starts at its own first instruction, not through the bootloader. What the runs showed is in
[bms/reference.md](bms/reference.md#chip-wiring); `sim/tests/test_battery_probe.py` holds it. The probe class takes its
memory map from a subclass now (`plain`, `devices`, `bits`), so that the same code serves both chips.

### What is made up
- **The hardware.** A register keeps what was written to it and does nothing. The exceptions are six answers in `sim/controller.py`,
  each with its reason: clocks are ready at once, flash is never busy and erases a page when asked, converter calibration ends at
  once, and the SPI bus is always ready.
- **The slow crystal never reports ready,** so the program waits for it and does not finish starting in the probe's 4 seconds.
  The motion sensor never answers either (every byte reads as 0). This page used to say that the program waits for its sensor.
  That was wrong: it [starts without one](controller/reference.md#board-wiring).
- **Interrupts.** Only the task switch, the supervisor call and the 100-a-second tick are delivered. The motor, serial and transfer
  interrupts are not, so no motor or message code runs.
- **Time.** Every instruction takes 2 processor cycles. On the real chip it is 1 to 12.
- **Empty flash and RAM.** The settings area is blank, as on a chip that has never run, and the chip's ID is all zeros.
- **No bootloader.** The run starts at the program's own reset address. What KingSong's bootloader does before that is not known.

### How it is tested
The probe was written test first. `sim/tests/test_probe.py` and `test_exceptions.py` use small hand-written programs with known
results; `test_controller.py` starts all 20 controller files and checks the values in the wiring table. `test_trace.py` and
`test_fuzz.py` test the two recordings that the JavaScript core is checked against. `tools/verify.py` runs them all.

### A fault in Unicorn to know about
In Unicorn 2.1.4, a memory-write hook that fires inside a group of conditional instructions (an ARM "IT block") makes the processor
skip instructions after it, even if the hook does nothing. The first probe used such hooks and KingSong's program went wrong 0.4 s
after power-on. The probe now serves registers through Unicorn's memory-mapped I/O, which does not have the fault. The older scripts
in `tools/` use only code hooks, which are not affected. `test_probe.py` checks all three: the fault with a hook, and the right
result through memory-mapped I/O and with a code hook.

- **Known to Unicorn.** It is their issue [#2309](https://github.com/unicorn-engine/unicorn/issues/2309), reported with a memory-read
  hook; the cause given there is that the hook restores the processor's state in the middle of a block of translated code. Their fix
  is pull request [#2344](https://github.com/unicorn-engine/unicorn/pull/2344), which is in no release yet (read 2026-12-26).
- **Which versions.** Run here with the test's program: 2.1.3 is right, 2.1.4 is wrong, and the dev branch (`8317c39`) is right.
  Read hooks were not run here.
- **When a release has the fix,** change the version in `requirements.txt`; the fault's test then skips itself.

### Speed
About 5 million instructions a second on a laptop. At 2 cycles an instruction the real chip does 36 million, so the probe runs at
about one seventh of real speed, before any motor interrupt is delivered. That is enough for tests, not for riding by hand.

## Clock
`sim/engine/clock.js` is the one clock everything will run on. It counts processor cycles, and parts add events to it: "at this
time", "after this many cycles", "every so many cycles". Nothing reads the real time, so the same run always gives the same result.

- Events fire in order of time. Events for the same time fire in the order they were added.
- A repeating event keeps to exact multiples of its period.
- The count stays exact for about four years of the wheel at 72 MHz.
- `next()` gives the time of the next event: the processor may run up to there without missing anything.
- An event is the chip's, or the world's: the motor, the battery and the wheel. When the chip loses its power, `cut()` ends
  the chip's events, and the world's go on. See [The power](#the-power).

```
node --test sim/engine/test/
```

One test runs a busy made-up schedule on this clock and on the simplest clock that could be right, and compares the logs. Ten seconds
of the wheel with 20 timers at the motor interrupt's rate (3.2 million events) take about 0.1 s on a laptop.

## Processor core
`sim/engine/core.js` runs the program's instructions: an ARM Cortex-M3, one instruction at a time, with flash and RAM. Every other
address goes to a "bus" that the chip's parts sit behind. It starts and returns from interrupt handlers, but does not decide
when an interrupt comes: the [machine](#machine) does. It has no floating point and no faults, and stops on an instruction it does not know.

It was written from memory of ARM's manual, so it is trusted only as far as it is checked. Unicorn is the reference, in two ways:

| Check | What it does | Result |
|---|---|---|
| One instruction at a time | `sim/fuzz.py` makes up to 300 random cases of each of 113 kinds of instruction: random bytes that are a valid instruction, with random register values. Unicorn runs each; the core must leave the same registers, flags and memory | About 30,000 cases agree. Four other sets of 30,000 agreed too |
| KingSong's own start-up | `sim/trace.py` records the probe's run: the processor's state every 1,000 instructions, every register read and write, and every interrupt. The core repeats it from the same program (`sim/engine/lockstep.js`) | All 20 versions agree for 20 million instructions. For 2.55, also with a state after every branch for 2 million |

Neither check is enough alone. Eight mistakes were put into the core on purpose: the single-instruction cases caught seven, and the
start-up run caught the eighth (a group of conditional instructions) but missed four of the others. Interrupt entry with an odd
stack was caught by neither, and has its own test.

**Not checked:** instructions that need special registers or a handler are only checked where KingSong's start-up uses them. The
code that runs while riding has not run at all yet, in the probe or in the core.

**Speed:** about 90 million instructions a second with the checking on, against about 36 million on the real chip. This is start-up
and idle code. The motor interrupt and the chip's parts will cost more, so it does not yet show that a ride runs in real time.

Two more things about Unicorn 2.1.4 turned up. It keeps its translation of an instruction when the bytes are replaced, until told
to forget it. And its instruction count does not count the "IT" instruction that starts a conditional group.

### The smaller processor of the battery's chip
The battery's chip is taken to have a Cortex-M0+ (likely: [bms/chips.md](bms/chips.md#microcontroller)). `new Machine({ small: true })` makes one.
The rules are from ARM's user guide for that processor ([sources](sources.md) [63]):

- **Instructions:** those of the guide's table 3-1 only (`sim/engine/small.js`). Any other one stops the run with an error, where the chip would have a fault.
- **Addresses:** a load or store at an address that is not a multiple of its size stops the run too.
- **Interrupts:** four levels of urgency and not sixteen, 32 interrupts, no priority grouping, and only one mask (PRIMASK).
- **No bit-band.**

Time is as for the other chips: every instruction counts as 2 cycles, a guess.

**How it is checked**
- `sim/fuzz.py` with `m0plus`: up to 300 random cases of each kind of instruction. Unicorn gives the results of those the processor has; the
  guide's list says which must be refused. Unicorn 2.1.4 cannot say that: its Cortex-M0 model divides, and loads from odd addresses, without
  complaint (`sim/tests/test_fuzz.py`).
- **Battery 2.19's first 40 million instructions** (1.67 s of its time, with one request answered) give the same states, register
  uses and interrupts as in the probe (`test/lockstep.test.js`). The core refused nothing. So in that stretch the program keeps to
  the Cortex-M0+'s instructions and addresses, which fits the likely chip. The register values in it are the probe's made-up ones.
  The first 20 million instructions of 1.91 did the same, tried once by hand.
- The new code was broken on purpose in 24 places; tests were added until each was caught.

## Machine
`sim/engine/machine.js` joins the core to the clock, a bus and the interrupt controller. This is what the chip's parts will plug into:
a part takes a range of addresses on the bus, sets events on the clock, and asks for its interrupt.

| File | What it is |
|---|---|
| `system.js` | The interrupt controller and the tick timer. It decides which interrupt comes next by ARM's rules: asked for, switched on, not masked, and more urgent than every handler now running |
| `bus.js` | Passes each address to the part that owns it. Also the Cortex-M3's bit-band addresses, and plain registers for parts not yet modelled |
| `machine.js` | Runs the processor up to the next clock event, or until something changes which interrupt is due. A machine has its own speed: cycles for each instruction, and cycles a second (72 MHz unless told). Made with `sleeps`, it stops at "wait for interrupt" until an interrupt is asked for, and skips the time to the next clock event in one go; the controller's and the display's programs have no such instruction (counted), so this is for the battery's |
| `rig.js` | Several machines side by side, each with its own clock, and the wires between them: see [The display on its own chip](#the-display-on-its-own-chip) |
| `controller.js` | KingSong's program on the machine. Asked for `plain`, it models no part of the chip and uses the same six made-up answers as the probe |

**What it does that the probe does not:** all interrupts, with priorities. A more urgent interrupt breaks into a handler; a less
urgent one waits. The three mask registers and priority grouping work. An interrupt starts right after the instruction that asked
for it or allowed it. The probe only looked at each branch.

**How it is checked**
- The interrupt rules have 15 tests of their own, written from memory of ARM's manual. Unicorn does not model these rules.
- A second opinion on the part of the rules that a smaller ARM chip shares: [rp2040js](#a-second-opinion-on-the-interrupt-rules).
- Small programs with known results, the same ones the probe is tested with, and one more where three interrupts of different
  urgency meet.
- KingSong's start-up. All 20 versions run 20 million instructions and leave the board set up as the probe found: pins, serial
  speeds, timers, interrupts, the first bytes to the motion sensor. For 2.55, every one of the chip's registers ends with the same
  value as in the probe. The two were written apart, in different languages, on different processor cores.
- The new code was broken on purpose in 14 places. Tests caught 12. One of the other two showed a gap in the bit-band test, now
  closed; the last changes no result and only makes the run a little slower.

### A second opinion on the interrupt rules
rp2040js [33] is a model of the Raspberry Pi Pico, written by other people. Its processor is a Cortex-M0+, a smaller relative of
our Cortex-M3 with the same way of starting and leaving a handler. `sim/rp2040js_reference.mjs` holds eleven small programs
that use only what both chips have, ran them on rp2040js 1.4.3, and saved every register after every instruction in
`sim/engine/test/rp2040js.json`. `sim/engine/test/rp2040js.test.js` runs the same programs on our machine. It needs no network
and no rp2040js, and runs with the other engine tests.

**Result, run on 2026-12-26:** all eleven agree: 402 instructions, compared after 383 of them, and the stacks at the end. The other 19 steps cannot be
compared: see the first and fourth rows of the table of differences, and the fields of the state register that only one chip has.

| Checked this way | Not checked this way: the Cortex-M0+ does not have it |
|---|---|
| The eight saved registers, and where they go | Priority grouping |
| A stack not on a multiple of 8: padded, marked, put back | The BASEPRI and FAULTMASK mask registers |
| The return value, for all three cases, also through `pop` | More than four levels of priority |
| A more urgent request breaks in; an equal or less urgent one waits | A group of conditional instructions cut by an interrupt |
| Of equal requests, the lowest number first | Faults |
| The mask register; a handler that sets it leaves it set | The time a handler takes to start and to leave |
| Switching an interrupt off, and withdrawing a request | |
| The process stack, a task switch, and the supervisor call | |
| The "running now" and "next waiting" fields of the state register | |

Our engine was then broken on purpose in 14 places in these rules. This check caught all 14; our own tests caught 12. The two
they missed: a handler that could change stacks through the control register, and register 12 not being saved.

**Where the two differ.** These are left out of the saved file, so the check passes. The ARM manual was not opened for any of them.

| What | rp2040js | Ours | Others |
|---|---|---|---|
| "Next waiting" field, when the only request is for an interrupt that is switched off (run) | Names it | 0 | [34] and [35] do as ours |
| "Interrupt pending" flag (read in the code) | Also set for the tick and the task switch | Only for the chip's own interrupts | [34] does as ours |
| Reading the whole status register (read in the code) | Shows the Thumb bit | Shows 0 there | |
| A supervisor call (run) | Its handler starts one instruction late | At once | |
| A supervisor call while interrupts are masked (read in the code) | Waits until they are allowed | The handler runs at once | [34] and [35] make it a hard fault |
| A request from a part of the chip that still holds its line up (read in the code) | Kept until the part lets go | Forgotten when the handler starts | [34] and [35] ask again when the handler returns |

The last two are gaps in ours, not differences of taste:
- **A supervisor call while masked.** Ours runs the handler as if nothing were wrong. [34] and [35] make it a hard fault; from
  memory, so does the chip. Not known whether KingSong's program ever does this.
- **A part that still wants its interrupt.** Our parts ask when a flag is raised. If a handler returns with the flag still up, or
  the program switches the part's interrupt on after the flag was raised, the chip calls the handler; ours may not. It was not
  checked part by part.

### Other emulators
Searched on 2026-12-26 for an open Cortex-M3 or STM32F103 emulator that runs in a browser. None can replace this one: either the
interrupt rules are simpler than ours, or the STM32F103's parts are missing. Each was read in a copy of its code; none was run.
A helper read them, and the claims about [34] and [35] were checked again by hand.

| Project | What it is | Interrupt rules | STM32F103 parts |
|---|---|---|---|
| rsemu [34] | Rust core, MIT, months old | The fullest found: grouping, all three masks, a held line asked for again, hard fault for a call that cannot run | None for this chip family |
| cortex-m3-sim [35] | A small simulator in C++, MIT, one day old, checked against QEMU by its author | The main rules, in 550 readable lines | None: it models an ARM test board |
| STM32F1-emulator [36] | Rust built to WebAssembly, MIT, runs in a browser | Simpler than ours: no grouping, no stack padding, only the newest handler counts | The most found, including motor-timer dead time and the converter's injected channels |
| cortex-emu [37] | C built to WebAssembly | Only the newest handler counts; no grouping | Motor timer, converter, transfers, clocks; says its timing is measured on real chips |
| zmu [38] | Rust, Apache-2.0, since 2015; no browser build | Grouping and the masks; no held line | Mostly plain registers |

The best next second opinion on the rules rp2040js cannot check is rsemu [34], then cortex-m3-sim [35]. Both would have to be
built first. STM32F1-emulator [36] is worth reading when a chip part is in doubt.

**What is still made up:** everything in the probe's list above, except that interrupts are now served properly. None of the chip's
parts asks for one yet, so still only the tick, the task switch and the supervisor call happen. Also: starting and leaving a
handler take no time (12 cycles each on the chip); the processor never sleeps; a fault or a restart request stops nothing.

**Speed:** 70 to 110 million instructions a second for the whole machine on a laptop, depending on what else it is doing: two to
three times the real chip. The test counts processor time and takes the quickest of the 20 runs, so that a busy computer does not fail it. Start-up and idle code only: the motor interrupt, 16,000 times a second, and the chip's parts are still to come.

**Found on the way:** [which interrupt goes first](controller/reference.md#board-wiring) in KingSong's program.

## Chip parts
The parts of the chip that KingSong's program uses are modelled one by one. Each takes its addresses on the bus; plain registers
stand in for the rest. Done so far:

| File | Part | What it does |
|---|---|---|
| `timer.js` | Timer 1, the motor timer | Counts up, or up and down, with divider, top value and repeat count. Update flag, interrupt and trigger output. PWM compare values, with buffering. Tells a watcher when an output rises. For the display's chip: a compare match or an update can ask for a transfer, and a transfer to the burst address goes on to the registers the burst setting names |
| `converter.js` | Converters 1 and 2 | The list measured over and over with a transfer for each result (one clock event for the whole list where the results go nowhere: see [Speed of a ride](#speed-of-a-ride)), and the triggered list that breaks into it and ends with an interrupt. Sample times, alignment, offsets |
| `transfer.js` | Transfer controllers 1 and 2 | Copies between a register and memory when a part asks: both directions, three sizes, once or round and round, with flags and interrupts |
| `pins.js` | Ports A to D | Each pin as input, with or without a pull resistor, or as output. The board can drive a pin and follow an output |
| `serial.js` | Serial lines 1, 3 and 4 | Bytes out and in at the set speed, through transfers or one at a time, with "line idle" after a message |
| `spi.js` | SPI bus 1 | A byte out and a byte back, at the set clock. For the [display's chip](real-parts-plan.md), not used by the controller: the bus as a slave, with the master on the wire giving the clock, select by pin or by program, and transfers both ways |
| `watchdog.js` | The watchdog | Counts down on its own clock once started, and stops the machine when it runs out: restarting is not modelled |
| `flash.js` | The flash controller | Unlocking with the two keys, writing half-words to blank places, erasing a page, each with its time and flags. The time counts from the instruction that writes. A write that breaks the rules is refused and counted |
| `timer.js` again | Timer 3, the Hall timer | A change on a Hall pin keeps the count so far and starts the count again |
| `timer.js` again | Timer 5 | The program's beat: 2,000 interrupts a second |
| `spi.js` again | SPI bus 3 | The bus of the display and the external flash. The display can be [connected](#battery-packs-and-display); the [external flash](#the-external-flash) is on every board |
| `clocks.js` | Clock control | Each clock source is ready when switched on, if the board has its crystal. Works out the speeds the program's settings give |
| `clocks.js` | The real-time clock | Divider and counter on the slow clock; second, alarm and overflow flags with their interrupt; values change only in set-up mode |

With these, KingSong's program gets what it set up: [one current measurement in every PWM period](controller/reference.md#board-wiring),
with the interrupt that runs its motor code, and converter 1's nine inputs in its table in memory. The inputs are numbers that a
test sets; there is no motor behind them yet. The [motion sensor](#devices-on-the-board) can be connected. Nothing is connected
to the serial lines or to SPI bus 3 yet: what the program sends can be seen, and nothing answers.

**How it is checked**
- Each part has tests with values worked out by hand: so many cycles for a count, so many for a conversion, this result for that input.
- All 20 versions run on the machine with the parts. In a tenth of a second there must be exactly 1,600 current measurements and
  1,600 timer interrupts (1,200 before 2.42), the two current results must be those of the two inputs in the program's list, and the nine levels given to
  converter 1 must be in the program's table, in the order the program asked for.
- The same 20 runs check the newer parts: the pins end up set the same way in every version, the motion sensor gets the same
  first bytes as in the probe, always with its select pin low, and both battery lines first send the same 60 bytes at 9,600 baud (they [change to 115,200](controller/reference.md#board-wiring) before their first request). On a blank chip the program
  erases seven settings pages and writes its first settings with no write refused. A change on a Hall pin is seen by timer 3.
  The display gets a well-formed message every 20 ms, and the watchdog is served.
- Clock control and the real-time clock have 13 tests from the manual: the speeds KingSong's settings give, a count of exactly
  one a second, flags, the alarm.
- The parts were broken on purpose in 60 places. Tests caught 59. The one miss showed that no test used a transfer with
  different sizes on its two sides; one was added.

**Where the knowledge comes from:** the chip's manual, ST's RM0008 ([31] in [sources.md](sources.md#chip-documents)). The parts
were first written from memory and then checked against it: the converter's timing, lists, triggers and result formats, the
transfer controller's registers and which part uses which channel, and the timer's counting and PWM modes. All held. The pins,
the serial lines, SPI, the watchdog and the Hall mode were written with the manual open, and flash with ST's flash programming
manual ([32]). The manual
also settled where the timer's update falls, and why: see the [controller reference](controller/reference.md#board-wiring).
Not every sentence of those chapters was compared, and the chip is only likely to be of this family.

**What is made up or left out**
- The levels of the analogue inputs: all at half unless a test sets them.
- Calibrating a converter takes no time. A transfer takes no time.
- A clock source is ready the moment it is switched on. On the chip the slow crystal can take a second or more. A write to the
  real-time clock is done at once.
- The speeds that clock control works out are not used by the other parts: they are built for 72 MHz, which is what KingSong sets.
- The watchdog's clock is exact here; on the chip it is a rough one. The real-time clock and the backup registers start empty,
  as after the first power-on: a chip that kept its backup power would remember them.
- This page used to say that with no sensor the program never serves the watchdog. That was wrong. The program was waiting for
  the slow crystal, which was then a plain register. With clock control modelled it starts with or without a sensor.
- The serial lines have no parity, noise or framing errors.
- How long flash takes: 55 millionths of a second for a half-word and 30 thousandths for a page, picked inside the range
  remembered from the chip's datasheet, which was not opened. Flash starts blank, as on a chip that has never run.
- Nothing drives the Hall pins yet.
- A part asks for its interrupt once. On the chip the request stays until the program clears the part's flag, so a handler that
  forgot to clear it would run again at once. KingSong's handlers clear their flags.
- The timer's outputs are not drawn as edges: the part of the time an output is high is worked out when asked for.
- Left out because the program does not use them: counting down only, capture inputs, the emergency-stop input, converters
  working as a pair, copying from memory to memory, the pins' lock.

**Parts for the display's chip.** Three things the controller's program does not use were added for
[the display's program](#the-display-on-its-own-chip): SPI as a slave, a timer's compare match
asking for a transfer, and the timer's burst address. Each has tests with hand-worked values from the manual [31], and
`test/display-parts.test.js` joins them with the settings the display program writes: 21 bytes each way on the link, and
three strips' colours from memory to compare values and back through the strip decoder. `leds.js` is what hangs on the display's
pins: the LED driver chips (after the TM1629A datasheet [58]) and the strips (after the WS2812B datasheet [59]); `test/leds.test.js`
checks it against the recording above, where the pins must give the program's own copy of the screen and the compare values
its own strip colours. These additions were broken on purpose in 62 places; the tests caught 51 at first, and tests were added
until all were caught.

**Speed:** about 100 million instructions a second with 16,000 current measurements and 16,000 timer interrupts a second, close to
three times the real chip. The motor code that runs in the interrupt is the code for a wheel standing still with its motor off.

**No made-up answers are left** when the parts are used. **Still plain registers:** pin remapping, power control, the backup
registers, and timers 4 and 8, which the program sets up for [outputs not yet modelled](controller/reference.md#board-wiring).

## Devices on the board
Step 4 of the plan: what sits outside the chip. Done so far:

| File | Device | What it does |
|---|---|---|
| `sensor.js` | The motion sensor, as an ICM-42688-P or as the older MPU-6500 kind | Answers on SPI bus 1 while pin A4 is low: its identity, its settings, and 14 bytes of readings in the order and scale of its kind. A test or, later, the wheel model gives it the pull along each axis in g, the turning rates and the temperature |
| `board.js` | The board around the chip | The power button, the lift switch, the Hall sensors' pins, the pin that holds the power on, a phone's bytes on the Bluetooth line, and the analogue inputs. `factory()` takes a new chip through its first power-on, gives it a serial number and returns the flash for later runs |

**How it is checked**
- `test/latch.test.js`: in a ride of 12 s every message of the motion sensor holds the readings of one moment (2.55 and 2.37).
  See [Two faults of time](#two-faults-of-time).
- Eight tests of the sensor alone, with values worked out from the ICM-42688-P's datasheet ([39] in [sources.md](sources.md#chip-documents)).
- From end to end, in all 20 versions: the sensor is tilted 10° forward and 5° to one side, and the program's own variables
  must show it: the identity it found, the pull along each axis (4096 = 1 g), pitch and roll (4096 = 1°), and then the turning rates.
  The variables are found by name in each version's [table of named variables](controller/reference.md). The newest version
  gets the same readings from the older kind of sensor.
- The new parts and their wiring were broken on purpose in 28 places. Tests caught 23. The five misses were all in clock
  control, in clock choices KingSong's program does not make; tests for them were added and now catch all five.
- The same runs check that every version keeps running: 2,000 beats a second for the tasks, the watchdog served, a request to
  each battery pack, 72 MHz from the clock settings, and the real-time clock counting seconds.

**What is made up or left out**
- The older kind's registers are from memory of the MPU-6500's register list, which was not opened; the MPU-6000's was, later ([68]), for how a message is read. Only what KingSong's program
  uses is there. The sensor has no noise, no offset and no delay, and no filter of its own.
- That all readings of one message are from one moment is stated for the MPU-6000 [68]. The ICM-42688-P's datasheet [39] was
  searched and does not say; it is taken to be the same there.
- Which way the sensor is mounted in the wheel is not known. "Forward" here means along the sensor's x axis.
- The battery packs and the display are [separate devices](#battery-packs-and-display) that a test connects when it
  wants them. The program rides without all three: two seconds after a press its warning word is 0 in every version. What it
  does after a longer silence from the packs was not run.
- The serial number is made up: `KSSE6100000000001` in the engine's tests, and `KSSE63SIMULATED00` in the page and wherever a real phone can connect, so that it cannot be a real wheel's. The phone is only a way to put bytes on the Bluetooth line.

**Reaching "ready"** (`test/ready.test.js`, all 20 versions). A new chip calibrates its sensor at the first power-on and
switches itself off. With a serial number and that calibration in flash, a press of the button brings every version to
balancing, with no warnings and the motor outputs on. Without the factory step it does not balance; lifted, it does not
balance until put down; with no press it holds its power for a moment and lets go. What this showed about the program is
under [Switching on](controller/reference.md#switching-on).

### The external flash
`sim/engine/extflash.js` is the separate flash chip where KingSong's program [keeps its logs](controller/reference.md#the-external-flash). It is on every `Board`, on SPI bus 3
with pin A15 as its select line; `spi3.second` is where a bus has it beside the display. `sim/engine/ridelog.js` reads the two logs back.

- **What it does:** the commands the program has, `90`, `05`, `06`, `03`, `02`, `D8` and `C7`, and `04`, as the datasheet of Winbond's W25Q64JV ([170] in [sources.md](sources.md#chip-documents)) has them.
  A write turns 1 bits into 0 inside one page of 256 bytes; an erase sets 64 KB to `FF`; each needs write enable first and makes the chip busy, and a busy chip
  hears only the status command.
- **Picked, not known:** that part and its 8 MB; its identity, `EF 16`; and the datasheet's typical times: 0.8 ms for a write, 150 ms for 64 KB (at most 3 ms and 2 s).
- **Left out:** the family's other commands, write protection, wear, and work half done when the power goes: a write or an erase that has started is taken as done.
- **It starts erased.** `board.external.contents()` gives a copy for the next life: `new Board(flash, { external })`. `external: null` leaves the chip off the board, as it was before
  2026-12-27. In the page the logs last from switch-off to switch-on and go with the next new ride; [the kept chip](#the-kept-chip) does not include them. The live wheel behind the Bluetooth helper keeps them until its
  program ends, also with `--keep`.
- **What changed for the program:** it finds both logs empty and is done after 32 reads, 0.6 s. Before, with every byte 0, it sent 64 erase commands over 4 s.
  Riding is untouched: the [benchmark](#speed-of-a-ride) ends as before to the last digit. The bytes were always sent, so the chip adds only their handling.
- **Tests** (`sim/engine/test/extflash.test.js`): eleven of the chip by itself, with values from the datasheet; then with 2.55: a ride's record against the wheel model's own speed
  and distance, the events, the 27 seconds before a fall, a second life that goes on in both logs, a phone that reads and clears them, and a board without the chip.
- **The clock** starts at 2015-01-14 17:42:55 with every new `Board`, as the backup registers start empty, so the times in the page's log are only right after an app has set it.

In the page, a click on the Architecture panel's **External flash** box opens a card (`sim/web/external.js`, `sim/web/externalview.js`): a map of the 128 blocks, the regions,
the reads, writes and erases of this ride, and both logs as tables, newest first: up to 50 rides and 60 events. Like the Flash and RAM cards it is brought up to date only while it is open.
An event appears about 27 seconds after it happened, or when the wheel is switched off, because that is when the program writes it.

### The power
**How it is known:** what the programs do with the pin is run, in all 20 versions (`test/power.test.js`). That the board's
power hangs on it is likely, not known: no board was looked at.

- **What gives the controller power:** the power button while it is pressed, pin PA12 while the program holds it high, and
  a charger while one is plugged in. When the last of the three goes, the power goes, a moment later: see the reserve below.
- **What the programs do:** with the button pressed, PA12 goes high 0.55 s after power-on. Switched off with the button, held for 3 s,
  the program lets go of PA12 2.5 s after the button. By then the motor is off and nothing is being written to flash. Left
  with its power for 3 s more, the program writes nothing, does not drive the motor and does not hold PA12 again. So stopping there loses nothing.
- **The supply's reserve:** the chip runs on for 20 ms after the last of the three goes, as if on the supply's capacitors, and stops only
  if none has come back by then. The 20 ms is made up; no board was measured. It is needed for a long press from off: the program
  takes PA12 at 0.55 s, lets go of it while the button is still held (2.1 s after the press in 2.55, 3.45 s in 2.40) and takes it again 12 ms
  after the button's release (run in all 20 versions, 11.7 to 11.9 ms; `sim/engine/test/power.test.js` repeats 2.55). Power that comes back fills the reserve again. Without the reserve a press of three seconds
  switched the wheel on and off again: seen on the page on 2026-12-27. What a real wheel does on a long press was not tried.
- **A short tap does nothing:** a press shorter than about 0.55 s ends before PA12 is high, so the chip loses its power and the wheel stays off.
  The owner says a real S16 Pro does the same: a short tap of the power button does nothing (the owner's word, 2026-12-27; no figure for how short).
- **What the simulator does:** the chip runs no further instruction, and its parts do nothing (`machine.cut()`). Time goes on for
  the motor, the battery and the wheel, which can roll and fall. KingSong's display on its own chip loses its power with the controller's (likely too).
  Before, a wheel that had switched itself off went on running its program, and took nearly as much of the computer as a ride: 2.6 to 3.1 s of processor time for 10 s, now 0.05 s.
- **Switching on again** is a new `Board` made from the old one's `flash()`, as the page has always done for the button and
  for a charger. A button let go within the first half second no longer leaves the program running: the wheel does not come on.
- A `Board` that is made and run without the button, the pin or a charger is taken to have its power from elsewhere, as on a
  bench, until the first of them comes.
- **Not here:** the time the supply takes to fall, and what the battery's own board does when the wheel is off.

### Two faults of time
Found by a review of the engine on 2026-12-26 and put right, each with a test that failed before (`test/latch.test.js`).

- **The motion sensor mixed two moments in one message.** Our model worked out each byte as it was read, and the wheel moves on
  16,000 times a second, so a message could begin before a step and end after it. In a ride of 12 s with about 24,000 messages, 2.55 got
  462 (2.37: 250) that mixed two moments, and in 9 (7) of the values the high byte was from one moment and the
  low byte from the next: a number that never was. The MPU-6000 copies its readings at once while nobody talks to it [68], so that a read
  gets one moment. The model now keeps the readings as they are when the message starts.
- **The controller's flash counted a write from the last clock event,** up to some thousandths of a millisecond before the
  instruction that writes, so the write ended too soon. The display's chip already had this right.

**The benchmark ride ends elsewhere since then:** 3.885876 km/h, 35.944176 m, pitch -0.013271735, where it was 3.909044 km/h,
35.984297 m, -0.013232633. With display 1.13: 3.893531 km/h, 35.959417 m, -0.013263277, where it was 3.896520, 35.966947,
-0.013231594. The new figures are the right ones, because the program is no longer given readings that the wheel never had. The
difference, 4 cm in 36 m, is what a few changed readings do to a ride in which every step follows from the one before.
Figures below that name the old end were measured before.

**Found on the way:** the program [starts without a sensor, but not without the slow crystal](controller/reference.md#board-wiring);
[how the controller reaches the display](controller/reference.md#board-wiring); the external flash on the same bus; and a fault in our own transfer
controller. A serial line with nothing on the wire asks for its next byte while the first is still being stored, and got the
first byte twice. The first 60 bytes to the batteries hid it, being runs of equal bytes. The battery request showed it: its
second character was wrong and its checksum, which the program had worked out for the right text, did not fit.

## Battery packs and display
Two more devices, each a stand-in that only talks: `pack.js` and `display.js`. A test connects them to the board when it wants them.

| File | What it is |
|---|---|
| `pack.js` | `Pack`: answers the controller's four requests (measurements, status with fault flags, name, one more) on a battery line, 5 ms after the request. Cells, temperatures, current and faults can be set, or given from a battery model (`reads`, see [Charging](#charging)). It protects nothing and switches nothing off |
| `display.js` | `Display`: takes the controller's 21-byte message on SPI bus 3 while pin D2 is low, keeps it, and answers in the next transfer. It draws nothing |

**Checked against KingSong's own programs.** The pack's answers are compared byte for byte with what the battery program 2.19
sends in the emulator: each of the four requests, and the status message with each of 17 fault flags
(`python -m sim.pack_frames`, kept in `test/pack-frames.json`). The display's answers are compared with what the display program
1.13 queues for four kinds of message (`python -m sim.display_frames`, kept in `test/display-frames.json`).
`sim/tests/` checks that both files still match the programs.

**What the controller programs did with them** (`test/packs.test.js`, `test/shown.test.js`; all 20 versions unless said):
- With two healthy packs every version stands ready with no warning, and keeps asking both lines for all four messages:
  each one twice in 8 s up to 2.52, five times from 2.53 on.
- The controller asks for pack 1 on both lines. Answers numbered 2 were not taken (2.55: the count of messages taken stayed 0).
- A pack that reports its voltage low brings a warning and forced tilt-back (`motionstep` 7) within 4 s. A pack that reports
  it is hot brings a warning only. 2.55 was run with each of the 17 flags, and did what the
  [table of battery faults](controller/reference.md#battery-faults) says. That table came from running single functions; this is the whole program.
- "Cell voltage too high" brings a warning up to 2.49 and none from 2.50 on.
- With a display, the program makes a transfer every 20 ms. One in ten carries a message, five a second; the others are zeros.
  The live-status message shows the riding screen and the board's voltage. The light-settings message is sent at start from 2.39 on.
- The display's answer is found in the program's memory, byte for byte; in 2.55 at `20007769`, where `080167dc` reads it.
- On a ride with motor, rider, packs and display together every version keeps riding. The display is told the model's voltage
  within 1 V, and its speed as a whole number up to 1.6 km/h behind.

The two devices were broken on purpose in 22 places. Their own tests caught 19; three tests were added and now all 22 are caught.

**What is made up or left out**
- The pack answers 5 ms after a request; the real delay is not known. Its volts and amperes are likely in hundredths.
- The display finds a message only at the start of a transfer; the real one finds it at any bit. It does not answer the update,
  test and "find my" messages. Music mode is a switch.
- The faults were tried at a standstill, not at speed, where the reference says tilt-back waits.

## The display on its own chip
KingSong's display program can run too, on a second simulated chip next to the controller's, joined by their wire. Our small
`Display` model stays the default. Stages S0 to D5 of [the plan](real-parts-plan.md). Nothing was tried on a display.

| File | What it is |
|---|---|
| `displaychip.js` | `display(image)`: the display program on a machine of 64 MHz, with the chip's parts at an STM32F103's addresses: clock control, flash, two ports, timers 1, 2, 3 and 6, a converter, a transfer controller, SPI 2 as a slave. On its pins: the screen's four LED driver chips and the four strips (`leds.js`), the supply pin, the microphone as a level. `connect()` joins it to a board's SPI bus 3; `attach()` does that and gives a page the picture |
| `feed.js` | Lets the two strip timers work ahead of the clock, and puts the converter's measurements off until something looks at them: see [below](#the-strip-timers-work-ahead) and [Several times cheaper](#several-times-cheaper-2026-12-27) |
| `region.js`, `strips.js` | Speed, for this chip only: a whole region of the program as one JavaScript function, and the program's two strip loops in one go: see [Several times cheaper](#several-times-cheaper-2026-12-27) |
| `voicechip.js` | `VoiceChip`: a stand-in for the voice chip on pins A0 and A1: see [below](#the-voice-chip) |
| `microphone.js` | Sound for the microphone input: a test tone, a test sweep, or samples handed in from outside, such as the page's microphone: see [below](#the-microphone) |
| `rig.js` | `Rig`: runs its machines in turn. If a serial line joins two of them, in beats of 0.1 ms that always fall at the same moments; without one, each in one go to the time asked for. Either way a run does not depend on how it is cut into slices. Time is counted in a unit that every machine's cycle divides: 1/576,000,000 s for 72 and 64 MHz. `SpiWire`: when the master's byte ends, or its select pin changes, the slave is first brought up to that very time, then the byte passes: exact to the instruction. `SerialWire`: a byte one end has sent is handed to the other at the next beat, so up to 0.1 ms late; bytes sent at another speed than the receiver's are dropped and counted |

**What is made up or left out**
- Both chips start at the same moment. Whether the wheel does that is not known.
- An instruction takes two cycles on the display's chip too.
- With the supply pin off, the page shows the screen and the strips dark. That the pin switches their supply is likely, not known.
- The microphone is a steady level, half of the converter's range, unless a sound is chosen: see [The microphone](#the-microphone). That silence is half of the range, and that the loudest sound just fills it, is made up. A stand-in for the voice chip listens on pins A0 and A1: see [The voice chip](#the-voice-chip). Pins A7 and A8 go nowhere: the S16 Pro has no Find My module (the owner's word, 2026-12-27).
- A write into flash by the display's program takes its time from the instruction that makes it. Before the strip timers were made to work ahead it was counted from the last clock event, up to 89 cycles earlier; so displays 1.11 and 1.12, which save their colours at the start, now run a few cycles differently from before. The controller's chip is as it was.
- Bits on the wire are not modelled. If the two ends were set to different clock edges the bytes would still pass; the wire counts that, and it is 0.
- Three blocks of the display's chip are plain registers that only keep what is written: backup registers, power control, pin remap. No register has a made-up answer.
- The serial wire is not used by anything yet. It is for the battery's program.

**How it is checked**
- `test/machine.test.js`: a machine with three cycles an instruction; a sleeping machine starts every interrupt at the same cycle as one that spins, and gives the same run cut into pieces; a masked interrupt ends the sleep without its handler; a request below the priority floor does not end it; a reset wakes the machine; it sleeps in translated code too. The counts are worked out by hand.
- `test/rig.test.js`, with programs written in the test (`test/thumb.js`, a few instructions): an SPI master and slave swap counted bytes, the first byte at a cycle worked out by hand; the same run for slices of one time unit, odd sizes and 20 ms; the same bytes at the same cycles as the simplest scheduler, one instruction at a time; a select pin; two machines passing a count over a serial line; wrong speeds; a stopped machine.
- `test/lockstep.test.js`: the core repeats the first 50 million instructions of display 1.13 as Unicorn ran them, with 20,203 interrupts and 69 messages put into memory (`python -m sim.trace display 1.13 …`). 49,557 states agree.
- `test/displaychip.test.js`, all 11 display files, 5 s each with a silent wire: the chip is set up as [the probe found](display/reference.md#chip-wiring), register by register; the supply comes on between 0.10 and 0.15 s; in 2.5 s the tick comes 250 times, timer 6 5,000 times, timer 2 24,992 times, and each strip timer finishes 848 rounds, each to within one; nothing is refused.
- The same file: 1.13 told the made-up story of `tools/boot_display.py` for 16 s. At the six recorded moments the LED drivers show the recorded picture, in the very same 10 ms pass; the strips show the recorded colours within 0.1 s; the supply goes on and off and the first dot lights within 0.02 s of the recording. The pins' picture equals the program's own copy in over 99 of 100 passes (the others end in the middle of a redraw). A message with a wrong sum changes nothing.
- `test/realdisplay.test.js`: controller 2.55 and display 1.13 from power-on, nothing scripted. The controller stands ready with no warning, as with our model. The display shows the recorded "KS" and "KS 16" pictures, then a battery picture that stands still. Its replies are byte for byte our model's, [one transfer later](display/reference.md#messages-data-byte-0-is-the-type), and reach the controller's memory at `20007769`. The same display told the same messages without the wire ends on the same picture and strips. Then all 20 controllers with 1.13, and all 11 displays with 2.55. A board with a display attached gives the same run for slices of 20 ms, 3.7 ms and one piece: registers, memory and clocks of both chips.
- Broken on purpose, one place at a time, until every break was caught: the counts are in [the plan](real-parts-plan.md#where-the-work-stands).

**What it showed** is in [display/reference.md](display/reference.md#messages-data-byte-0-is-the-type): when the reply goes out, what 1.04 and 1.05 answer, and when the screen lights.

**The page.** At the display's box in the Architecture panel's drawing, the display can be set to "KingSong's program" with a file from `firmware/display/`, if this
copy holds them; it applies from the next new ride. The worker then builds a rig. The Display panel draws the dots the LED
drivers were sent and the four strips LED by LED; the wheel's two strips in the 3D view show the average colour of all four,
because where each strip sits is not known. The words under the picture still come from the controller's message. `sim/web/real.js`, `sim/web/test/real.test.js`.

### The strip timers work ahead
Each of the two strip timers turns round 719,000 times a second, and at each turn takes one or three bytes from a buffer in
RAM as its next pulse lengths. With a clock event for every turn, that was 2.9 million events a second on the display's
clock, and the processor ran in pieces of about 22 instructions between them. Now (`feed.js`, and "Speed" at the top of `timer.js`):

- A timer in that one steady state sets a single event as far ahead as the end of the channel's round (at first 64 periods at most), and works the periods in between out
  late, one after the other, each exactly as its events would have: when that event comes, or sooner when anything
  reads or writes the timer or the transfer channel, or asks for the strips.
- The event is never later than the period in which the channel has something to say: the end of its round, where the
  interrupt is asked for, or the half-way interrupt.
- **A fence over RAM.** The bytes those periods will read are marked in the processor (`core.fence`, pieces of 64
  bytes). A write into a marked piece, by an instruction or by another transfer, first makes the timer work out every
  period up to that instruction's time; so each period reads what it would have read. Translated code looks at the fence
  in each store, on this chip only: the controller's translated code is the same text as before, and its interpreted
  writes ask one more question (is there a fence: no).
- Anything else puts the timer back on one event a period: a write to any of its registers but the compare values a
  transfer fills, another channel asking, an update interrupt, a compare value for channel 1 other than 0, counting both
  ways, a repeat count, a transfer that goes anywhere but compare values 2 to 4, a buffer outside RAM.
- One case is decided by the code and not by the order of events: another part's transfer writing into the strip's
  buffer in the very cycle of a period. The period reads first. No program of KingSong's does that.
- `display(image, { quick: false })` and `node sim/bench.mjs 255 20 wall 113 slow` keep the old way, to compare: an event for every period and
  every conversion, no regions, no strip loops in one go, no quick way to the pins.

Seen with 2.55 and 1.13 (run): clock events on the display's chip fell from 2.9 million a second to 0.1 million, the
processor's runs from 1.5 million a second to 0.1 million; and all but a few
of the 1.44 million periods a second are worked out late. (The later steps below brought both to about 0.03 million.)

**Speed, measured** (run) on a laptop that other work kept busy, so compare the lines of one round with each other and
not with the older table further down. Each round ran the three rides one after the other, 20 s of riding each:

| Where, and the load average | Controller alone | With display 1.13, one event a period (`slow`) | With display 1.13, working ahead |
|---|---|---|---|
| Node 26.15, load 12 to 24 | 8.39 s: 2.4 x real time | 30.67 s: 0.65 x | 18.68 s: 1.07 x |
| Node 26.15, load 24 to 31 | 10.50 s: 1.9 x | 37.02 s: 0.54 x | 16.82 s: 1.19 x |
| Chrome with a window, in a worker (`bench.html`), load 15 to 22 | 7.61 s: 2.6 x | 25.88 s: 0.77 x | 11.65 s: 1.72 x |

So the ride with the real display takes 1.6 to 2.2 times less time than before. On the same laptop when it was nearly
idle (load 5), Node took 18.1 s before and 10.5 to 12.9 s after, with a load of 33 by then: about 2 x real time is the
most that was seen. Each pair of rides ends at the same numbers, digit for digit: 3.896520 km/h, 35.966947 m in Node and
3.889499 km/h, 35.960330 m in Chrome (Chrome and Node differ from each other as they did before, see "Not known").
Chrome without a window was not measured this time, and no measurement was made on a quiet computer.

What was left on the display's chip then, and what was done about it, is under [What the display's chip costs](#what-the-displays-chip-costs).

**That nothing changes is checked** as the translation was:
- `test/feed.test.js`, no firmware: two machines with two timers and a transfer controller, one with feeds and one
  without, given the same script; every interrupt with its cycle, every period's compare values and every register read
  must agree. Rounds of 2,121 and 6,363 bytes with the interrupt at a cycle worked out by hand; rounds that end inside a
  period; a byte written one cycle before, at, and one cycle after the period that reads it, for windows of 2, 5, 64 and
  500 periods; the half-way interrupt; a channel that stops, and one switched off and on; eight settings that cannot be
  worked out late; and 200 made-up programs of 300 steps each that write into and around the buffers and change settings
  at any moment. Also the fence itself, in `step()` and in translated code, and that it starts 3 bytes before the buffer.
- `test/ahead.test.js`: each of the 11 display programs rides with controller 2.55 twice, from power-on through standing
  to leaning forward and back, 6.6 s. At six moments both chips' processor state and RAM, both clocks, the count of every
  handler, the registers of the strip timers, the transfer controller, the SPI bus and the converter, the strips, the
  screen, the wire and the wheel's place are the same. The same file checks that the two benchmark rides end where they
  ended before this was built.
- The new code was broken on purpose in nine places, one at a time: the fence one piece short, the fence not reaching
  back for a word that starts before the buffer, a write worked out one cycle late, the half-way interrupt left out, a
  read of the transfer channel not brought up to date, one copy too many and a start one byte off in the short cut for
  plain bytes, and the fence not looked at by translated and by interpreted stores. `feed.test.js` failed for eight;
  the ninth (the word that reaches in) got its own test, which now fails for it.
- What two timers do in the same cycle, and which of two interrupts asked for in the same cycle comes first, was never
  fixed by anything but the order of events, and cannot be seen by the program; the tests compare those in one order.

### What the display's chip costs
**Measured before the speed-up of 2026-12-27** (run; controller 2.55, display 1.13, Node 26.15, M4 laptop, load average 60 to 190: other
programs kept it very busy). Time says little on such a computer: the same 20 s ride took 17 to 27 s of processor time. So the
number to go by is the machine instructions that Node itself ran, which macOS counts for a program (`/usr/bin/time -l`,
"instructions retired"): it comes out the same to 2 % however busy the computer is. A ride of 5 s taken away from a ride of 20 s
leaves the riding alone, without the start.

| For each second of riding | Controller alone | With display 1.13 | What the display adds |
|---|---|---|---|
| Node's own instructions, two rounds | 3.23, 3.18 thousand million | 6.48, 6.50 | **3.25, 3.32** |
| Processor cycles | 1.30, 1.22 thousand million | 2.48, 2.33 | 1.18, 1.11 |
| Processor time | 0.41, 0.38 s | 0.79, 0.74 s | 0.38, 0.36 s |

The display's chip on its own, with the made-up story of `told()` on its wire, costs 3.15 thousand million a second: the same thing,
so the rig and the wire cost next to nothing. **Where its own instructions go** (1.13, half a second at a standstill, each instruction
counted; 1.04, 1.08 and 1.12 have the same loops at other addresses and the same shares within 1 %):

| Part of the program | Share of its 32 million a second |
|---|---|
| The idle loop `08006258`, the same 13 instructions as the controller's, but not taken in one go because of the fence over RAM | 48.5 % |
| Building the strips' buffers from the colours: `080095b4` (strips 2 to 4; 42 instructions a bit) and `08009688` (strip 1; 17 a bit) | 38.5 % |
| The screen's four drivers, bit by bit on the pins (`080069e8` to `08006adc`, `080056c4`, `080056c8`) | about 5 % |
| Everything else | about 8 % |

**Where the time goes** (profile of the display alone, 40 s, every 0.5 ms):

| | Share |
|---|---|
| The program's instructions: the idle loop 9 %, the strips' buffers 12 %, the rest 23 %, one at a time in `step()` 4 %, choosing the next function 11 %, making functions 3 % | 62 % |
| The strips' 719,000 periods a second worked out and read bit by bit | 19 % |
| The screen's pins and drivers | 6 % |
| Clock, machine and interrupts (105,000 events a second: 42,000 of the converter, 22,000 of the strip timers; 14,000 interrupts) | 5 % |
| The other timers' registers, the converter and its transfers | 5 % |

### Several times cheaper, 2026-12-27
The goal was a tenth of that cost. **It was not reached: the display now adds about a quarter to a fifth of what it did.**
Measured as above, the engine as it was and as it is, in turn, on the same busy laptop (load 32 to 62):

| | Before | After | Times less |
|---|---|---|---|
| What the display adds to each second of riding, 5 to 20 s into the ride; three rounds, thousand million of Node's instructions | 3.27, 3.18, 3.12 | 0.62, 0.84, 0.90 | about 4 (3.5 to 5.3) |
| The same, 40 to 80 s into the ride, when the browser's compiler has settled; one run before, two after | 3.47 | 0.60, 0.71 | about 5 |
| The display's chip alone, 75 to 135 s | 3.05 | 0.53 | 5.8 |
| Processor time of the 20 s ride with the display, three rounds | 18.0, 17.0, 22.6 s | 10.1, 10.1, 10.4 s | |
| Processor time of the 20 s ride without it, same rounds | 8.7, 9.2, 10.2 s | 12.7, 8.6, 10.3 s | |

What the display adds is a small difference of two large numbers now, so the figures after are good to about 0.15 only; in processor time it is lost in the noise. Not measured in a browser.


**What was done,** the biggest first. All of it is for the display's chip, unless it says otherwise:

- **Whole regions of the program as one function** (`region.js`). The translator makes a function of at most 32 instructions in a row. Here one function
  takes in up to 240, with their loops and the small functions they call, and keeps the registers and flags in local variables. It can be
  entered at every eighth instruction or so, and stops at the very instruction where the next event is due. What an instruction does still comes from `translate.js`.
- **The idle loop in one go,** as on the controller's chip. The fence over RAM had been in the way: now only the loop's one word is asked about.
- **The two strip loops in one go** (`strips.js`). They are known by a check sum over their code, which is the same to the byte in all 11 files. Every
  byte is written at the time of its own instruction if a strip timer might read it, and the registers, flags and count come out as the program leaves them.
- **The converter's 42,328 measurements a second are put off.** They all go to one place in RAM (`2000010E`), over and over, with no interrupt. That place
  is marked for reads too (`core.glass`): when the program reads it, or anybody stops the run, the last measurement is made
  with the input as it was at its time. The ones before it left no trace. A sound source is asked for those levels only.
- **No beats without a serial line** (`rig.js`). The rig stopped both chips 10,000 times a second so that a serial line could hand over its bytes. Between the
  controller and the display there is none. The SPI wire brings the display up to the time of each byte by itself.
- **The strips' bits, the pauses between them and the screen's pins** are worked out many at a time: whole bytes of colour, a whole pause, and only
  the pins that changed. Setting and clearing pins no longer brings the clock up to date: nothing on those pins has an event of its own.
- **Numbers that outgrow 32 bits** (`clock.js`, `made()`). V8, the engine of Chrome and Node, keeps small whole numbers in a form of their own. The clock and the
  count of instructions outgrew that after 33 and 67 s, and all code compiled so far was made again. They now start as the wide form. This helps the controller too.
- Smaller, on both chips: a timer that only counts and interrupts (timers 2 and 6, 12,000 times a second) turns round without planning everything anew; the search for the next
  interrupt looks only at those asked for.

**One moment differs from before,** and it is a small fault put right: the display loses its power at the same moment as the controller. Before, it was
cut wherever the last beat had left it, up to 0.1 ms too early. Compared with the engine as it was before all this (run once, 1.13, 10 s with a tone and
switching off, a look every 50 ms): dots, strips, supply, registers, RAM and every message are the same up to that moment, and after it the display had finished one more
round of the strips. The benchmark's two rides end at the same digits as before.

**How it is checked**
- `test/region.test.js`: 400 runs from any instruction that 1.13 was seen to run, with made-up registers and marks on RAM, cut up at any place, with regions and with
  `step()` alone: state, RAM and every use of the bus the same. Both strip loops stopped after 150 different numbers of instructions. Two faults put
  in on purpose, one in each file, were caught.
- `test/ahead.test.js`: every display file, the fast way and the slow way: a ride, as before; and a tone on the microphone, then switching off with the button until the power
  goes. The dots, the strips, the supply pin and the chip's state every 50 ms, and each message with its time, are the same.
- `test/feed.test.js`, `timer`, `converter`, `leds`, `pins`, `rig` as before, with few changes: two that counted transfers or fenced writes now count what they mean.

**What stands in the way of a tenth** (profile of the display alone; run). No single thing is large any more:

- 14,000 interrupts a second, 10,000 of them timer 2's, whose handler (25 instructions) takes a sample of the microphone. Each stops what is running. With timer 2 switched off the
  display alone costs about a fifth less; the program would not hear music then.
- The program's own work on the screen, over 60 regions of code, 3 million instructions a second. With timer 6's interrupt off, which starts that work, it costs about half.
- The strips: 1.44 million periods a second still have to be read as bits.

Tried, no gain, left out: short functions for the pieces that an event cuts in two, in place of `step()` (half as many steps, the same cost). Not tried: WebAssembly in place of
JavaScript, which would spare the compiler's guesses about numbers; taking timer 2's handler in one go, as the strip loops are.

### The microphone
The display chip's microphone input can be given a sound, so that the display program's music mode has something to
hear. What the program does with it is in [display/reference.md](display/reference.md#microphone-and-music-mode).

- `microphone.js`: `Microphone` is off (the fixed level), a test tone (1 kHz), a test sweep (200 to 4,000 Hz in 4 s) or
  "live", which plays samples that are pushed in. `machine.sound`, if set, is asked for the level at the chip's own time
  of each measurement whose result something looks at (the program does 10,000 times a second, of 42,328 measurements); unset, the level is the fixed one, and nothing differs from before.
- **Live sound** comes at the page's pace and is used at the chip's. `Heard` keeps at most a quarter of a second: the
  first sample is played when the chip next asks, the rest at 10,000 a second; if the chip runs out it gets silence,
  and if it falls behind, the oldest sound is dropped. So a ride with the computer's microphone is not repeatable, and a
  ride with the tone or the sweep is.
- `resampler(from, to)` brings the browser's 44,100 or 48,000 samples a second down to 10,000, each output sample the
  mean of the input over its time. That is a weak filter: sound above 5 kHz gets through, weakened, and the program
  then hears it at a wrong pitch.
- **Made up:** silence is half of the converter's range and a full-scale sample just reaches its ends. The wheel's
  microphone and amplifier were not seen.
- **The page.** With KingSong's display program running, click the Microphone box of the Architecture drawing. The
  control (`sim/web/microphone.js`, in the element `#microphone`) offers: off, the tone, the sweep, and "This computer's
  microphone". Only the last asks the browser for the microphone (`getUserMedia`), and only when it is chosen; the
  browser then asks you. While it listens the control shows a red "Listening" and a Stop button, and the box says
  "yours: listening". The sound goes from the browser's audio to the worker's simulated chip and nowhere else: nothing
  is recorded, stored, sent or played. Without a microphone or without permission the fixed level stays, and the
  control says why. With the small emulated display the control is disabled, with the reason. A switch beside it turns
  the wheel's music light on or off; the wheel has it on as it comes. It is the "Music spectrum" of the
  [Wheel settings panel](#the-wheel-settings-panel) and goes out the same way, as the phone's command `7D` through the same
  queue. It does not follow a change made in that panel or by a real phone.
- **Checked:** `test/microphone.test.js` (engine): the tone, the sweep, the scaling, the resampling and the queue
  against values worked by hand; then controller 2.55 and display 1.13 from power-on: silent, a 1 kHz tone, a 2 kHz
  tone whose bars stand further along, a tone too faint to hear, and the phone's command switching music mode off.
  `sim/web/test/microphone.test.js`: the control with stand-ins for the browser: it asks for nothing until the
  computer's microphone is chosen; a refusal leaves the fixed level and says so; Stop lets the microphone go.
- **Not checked:** a real microphone. In the tests the browser's microphone and audio are stand-ins, and in Chrome only
  the tone and the sweep were tried: the permission question is the owner's to answer.
- **"This tab's own sound"** is the fifth choice, made for [the Music panel](#the-music-panel).

### The Music panel
The round play button beside the speaker, in the page's bottom left corner, opens the **Music** panel (`sim/web/music.js`).
It plays one track, [Transformation](https://soundcloud.com/tycho/transformation-burning-man) by Tycho, and can let the wheel's
display draw its bars to it.

- **The player is SoundCloud's own,** a frame from `w.soundcloud.com` [110]. Play and pause in it. The music
  streams from SoundCloud. The project holds none of it, and the page cannot read it or tell whether it plays.
- **What the browser contacts.** Until the Music panel is opened, the page asks only its own server for files. When the panel is
  opened, the browser loads SoundCloud's frame, also if play is never pressed. SoundCloud then sees the visit as on any page with its
  player, and its frame may load from other companies. **Nothing of SoundCloud's runs in our page:** the frame is another site to the browser, so it
  cannot read this page or the files that `tools/serve.py` gives out. Their script for steering the player from outside [110] would run in our page, so it is not used.
- **How the sound gets to the wheel.** Another site's frame gives a page no sound. So "Share this tab's sound" makes the browser
  ask what to share (`getDisplayMedia` [113, 114]). Choose this tab and leave "Also share tab audio" on. The tab's sound then goes the way the
  computer's microphone does: down to 10,000 samples a second, to the simulated chip, a quarter of a second kept at most. It is
  not recorded, stored or sent. The browser gives a picture with it, which is switched off and never looked at. The page's own beeps are
  heard too. The question comes every time: a browser does not remember this permission.
- **Chrome and Edge on a computer only.** In other browsers no sound comes with a shared tab, and the panel says so. There,
  **Use the microphone instead** lets this computer's microphone hear the speakers, and everything else in the room.
- **What the bars need** is listed in the panel, with a button for each thing missing: KingSong's display program (the small emulated
  display has no bars; changing it starts a new ride), the wheel switched on (the button holds the power button until it is), "Music spectrum" on, and
  the sound. Without a display file in this copy of the project the bars cannot be had, and the panel says so.
- **Closing the panel** does not stop the music: open it again to pause. After a click in the player the ride's keys work again at once. Moving the panel to a window of its own, or back, loads
  the player afresh: the music stops, and the sound must be shared again.
- **SoundCloud's terms** [111], last amended 1 December 2026, allow its player on other sites, but not as a music service, on a page about one
  artist or genre, or in a way that suggests that the artist supports the page. The same terms say: "You must not copy, rip or
  capture" its content. The page keeps no copy, but whether sound that is only listened to counts as "capture" is not clear, and SoundCloud was not
  asked. So nothing is shared unless you press the button. The terms for SoundCloud's developer interface [112] forbid tools that make lasting copies, and the use of its content in
  a "game"; they do not mention the player.
- **Checked:** `test/music.test.js`: what is missing in each state, that nothing is loaded before the panel is opened, and that only the frame is loaded then. `test/microphone.test.js`:
  sharing, sharing without sound, "Stop sharing" in the browser, and an answer that comes too late. In Chrome, with controller 2.55:
  nothing from another site before the panel was opened; the track played and paused; each button did its work; and with a made-up 1 kHz tone in place of the
  shared tab, KingSong's display drew its bars at the right place. The panel was also moved to its own window and back.
- **Not checked:** the browser's real question, the real sound of the track on the display, and the microphone hearing the speakers. All
  need a person to allow them. If the ride runs in slow motion the display hears the sound with gaps.

**Speed, measured before that** on the same laptop as below, load average 3 to 5, with `node sim/bench.mjs 255 20 wall 113` and
`bench.html?version=255&seconds=20&display=113`:

| Where | Controller alone | With display 1.13 on a second chip |
|---|---|---|
| Node 26.15 | 5.5 to 6.8 s for the 20 s: 2.9 to 3.6 x real time | 17.5 to 18.0 s: 1.1 x real time |
| Chrome 159 without a window, in a worker | 5.2 s: 3.8 x real time | 19.4 s: 1.03 x real time (before the bus was made quicker) |
| The page itself in Chrome 159 without a window, 3D view drawn in software | not measured | 0.87 x real time: the page showed its slow-motion notice |

The display's chip costs more than the controller's although it runs fewer instructions (32 against 36 million a second):
its two strip timers turn round 719,000 times a second each, and each turn is a clock event and one or three transfers.
About a quarter of the time goes into the program's instructions. The controller's ride alone is as fast as before, and ends
in the same place to the last digit. With the real display the ride ends a little elsewhere (3.893531 against 3.885876 km/h; before the [two faults](#two-faults-of-time) were put right 3.896520 against 3.909044):
the display's replies come at other moments than the model's.

## The battery's chip
KingSong's battery program runs in the engine too, on a chip of its own, from power-on. Stages B2 to B4 of [the plan](real-parts-plan.md).
**The page does not use it yet:** the packs there are still our small [`Pack`](#battery-packs-and-display). This section is about the computer in the pack; what hangs on it is in
[A real pack](#a-real-pack).
Nothing was tested on a battery, and that the chip is a BAT32G157 is [likely, not certain](bms/chips.md#microcontroller).

`batterychip.js`: `battery(image, { below, data })` gives a machine with a smaller processor at 48 MHz. `below` is the bootloader's file, whose option bytes the program and the
watchdog need; `data` is the data flash of an earlier life. `machine.parts` holds the parts, `machine.analog[n]` the level of a converter input.

What each part rests on. "Manual" is that of two sister chips ([sources](sources.md) [140]); the registers' places are from the BAT32G157's own list [60].

| File | Part | Rests on | Made up, or left out |
|---|---|---|---|
| `bat32-interrupts.js` | 64 sources with a flag and a mask each, sharing 32 interrupts | Manual, chapter 26; that an interrupt whose line stays up comes again: ARM's guide [63] | |
| `bat32-flash.js` | Flash and data flash: the steps to write and erase, the processor standing still meanwhile | Manual, chapter 35; times from the BAT32G157's datasheet [61] | That writing only turns 1 into 0 is general knowledge. No errors, no wear |
| `bat32-pins.js` | Ports A to D and H | Register list; manual, chapter 2 | **Made up:** an open-drain pin that nobody pulls down reads 1, as with a pull-up on the board |
| `bat32-serial.js` | Two serial units as serial lines | Manual, chapter 19 | 8 bits without parity only |
| `bat32-transfer.js` | The transfer controller | Manual, chapter 24; which entry serves which source: driver code [60] | **Made up:** how a program asks for a transfer itself; only the registers' names and KingSong's use are known. A transfer takes no time |
| `bat32-converter.js` | The converter, one input at a time | Manual, chapter 15 | No longer sampling, no settling time. Every input reads half of its range until told otherwise |
| `bat32-timer.js` | Timer unit 1, as interval timers | Manual, chapter 6 | Other modes stop the run |
| `bat32-watchdog.js` | The watchdog | Manual, chapter 14; its clock's usual speed from the datasheet | The wait can be a third shorter or longer on a chip. A restart is not modelled: the run stops |

Clock control, noise filters and the choice of a serial line's pins only keep what is written. The 48 MHz are given, not worked out. An instruction takes 2 cycles, a guess, as elsewhere.
A setting that is not modelled stops the run with a message, and so does an address no part owns.

**How it is checked**
- `test/bat32.test.js`: each part alone, with values worked by hand from the manual.
- `test/batterychip.test.js`: 2.19 from power-on against `test/battery-boot.json`, a recording of the same program in the [boot probe](#the-battery-in-the-probe), made by
  `python -m sim.battery_boot`. The same: every pin's setting, both line speeds, the saved settings, the flash pages written at a first and at a second start, all four
  replies on both lines byte for byte, and the bootloader's greeting. The probe's chip was written before, without a manual, and answers at once, so the two are different
  code; but both rest on the same register list and driver code, so this cannot show a mistake in those.
- For that comparison the pins the program reads are held at 0, because the probe has no pull-ups. It matters for PD04 ([what it changes](bms/reference.md#chip-wiring)).
- The watchdog stops the run 4.37 s after the idle task is held up. The other ten newer programs start and give their names; the older nine stop at parts that are not here.
- The parts were broken on purpose in 49 places. The tests caught 37 at first; tests were added until all were caught.

**Two additions to the engine it shares with the other chips.** `machine.stall(cycles)`: the processor stands still while time goes on. `system.line`: a chip can say that an
interrupt's line is still up. Neither is used by the controller's or the display's chip, and the 20 s benchmark ends at the same digits as before.

**The idle loop is passed over in one go** (`bat32-idle.js`). The program never waits for an interrupt: with no work it goes round a loop of 84 instructions that looks at a few flags and serves
the watchdog. When a round is seen to change nothing (the same registers and flags, no other use of the chip, no transfer, all of RAM the same), the machine passes as many whole rounds as fit
before the next clock event (`machine.spin(steps)`, a third addition to the shared engine). About 91 to 95% of the instructions are passed over. A test compares 1,500 states of a run with
and without it: all the same. `idle.on = false` switches it off.

### A real pack
KingSong's battery program with the parts it measures and switches: `realpack.js`. `realPack(image, { below, cells })` gives a pack; `join(rig, board, line, pack)` puts it on one of the controller's two
battery lines in a rig. The pack may have been on before the wheel is: the rig counts each machine's time from when it was added.

| File | What it is | Rests on | Made up, or left out |
|---|---|---|---|
| `cells.js` | 20 groups of cells in a row, each with its own charge | The wheel's published size, half in each pack: 10 Ah | **Made up:** a straight line from 3.0 to 4.2 V, 0.012 ohm a cell, as in the small `Battery` of [motor.js](#motor-and-battery); 40 ohm to drain a cell |
| `i2c.js` | A device on a two-wire bus whose master moves two pins by hand | The bus's rules as the DVC1124's datasheet [17] gives them | It never holds the clock back |
| `dvc1124.js` | The battery chip: it measures cells, current and temperatures, holds the two switches, and cuts by itself at far too much current | Datasheet [17]: address, check bytes, scales, steps and ranges of the limits, what is cut. **Which register is which: from 2.19 itself** ([bms/chips.md](bms/chips.md#dvc1124)) | **Made up:** a 1 milliohm shunt (it fits), which current limit is for which direction (likely), 10 kilohm thermistors, readings without delay (the real chip's are up to 0.22 s old). Left out: its first-stage limits, its own cell voltage limits, timed waking |

The pack starts in the bootloader, as a real one does; that passes on to the program after about 12 ms. Two voltages the program checks its switches by are given on its converter's inputs 0 and 26:
10 V while the switch is on, 0 while it is off (made up; the program wants more than 8 V and less than 6). `pack.plug(true)` puts a charger on pin PC05. `pair(rig, first, second)` joins two packs by their slow lines.

Because the registers' places come from the program, this model **cannot show a mistake of the program about them**. Not here either: the pack's button, the load's input, the
humidity sensor, the clock and the log memory. A pack alone has its current set by hand (`chip.carry(amps)`); on a wheel it comes from the [supply](#the-wheels-two-batteries).

**How it is checked**
- `test/dvc1124.test.js`: cells, bus and chip alone, by hand from the datasheet's scales and steps.
- `test/realpack.test.js`: 2.19 with these parts. Its measurements reply equals that of our small `Pack` with the same cells, within a few mV. Then each fault is caused in the cells, the current or the
  temperatures, and must set the flag recorded for it from the single functions (`pack-frames.json`), after the time in [bms/overview.md](bms/overview.md#3-checks-and-faults), and switch the output
  off or leave it on as that page says. Balancing drains the right cells.
- The same file, on controller 2.55's own line 3, with our small pack on line 4: all four messages are asked for and answered, and the wheel stands ready with no warning. An empty cell makes the controller tilt
  the pedals back after about 20 s; a hot pack makes it warn and leaves the pedals level, as in its [fault table](controller/reference.md#battery-faults).
- All eight programs that know this battery chip (2.14, 2.17 to 2.19, 3.14, 3.16 to 3.18) read the cells and switch the output on; the test runs 2.19 only, unless started with `KS_VERSIONS=all`.
  2.03, 3.04 and `KSS16pA` run but have no code for it and report zeros (tried once by hand).
- The new code was broken on purpose in 62 places. The tests missed 24 at first; two of those were conditions that could never matter, and were taken out, and tests were added for the others but one: the pull-up set on the data line at the start changes nothing, as an open pin reads 1 anyway.

### The wheel's two batteries
The wheel has two batteries, each behind a pack of its own, on the controller's lines 3 and 4. `supply.js`: `new Supply(batteries, rig)` stands where a single `Battery` can stand in a `Drive`.
Each battery has its own charge, volts, ohms and current. It is either a `Battery` of `motor.js`, for the small packs that the page starts with, or a real pack, whose program can switch it off.

- **`halves()`** gives the two small ones: each half the size of the single one (10 Ah) with twice its resistance (0.24 ohm). When both have the same charge they do exactly what the one did: the 20 s benchmark
  ends at the same digits.
- **Unequal batteries even out:** the fuller one feeds the other, and gives more of what the motor draws.
- **One can be taken out,** with its pack: `supply.fit(n, false)`. Then the wheel has half the capacity and twice the resistance, and all the current goes through the other one. What the controller does then is in
  its [reference](controller/reference.md#riding-on-one-battery).
- **A real pack that switches its output off** gives nothing more. When no output is on, the wheel has no supply: the motor drives nothing, and the controller's chip stops 20 ms later (`board.supplied(false)`);
  then only a charger powers it.
- **In the page's worker:** the message `{ battery: { line: 3 or 4, fitted: true or false } }`; the last battery cannot be taken out. The choice is kept from ride to ride; both are in at the start. Each state has
  `batteries`, two of `{ line, fitted, on, volts, amps, level }`: amps out of the battery, negative while it is charged; level from 0 to 1. `main` and `fed` are what `amps` is made of: the current out through the main lead, and the charger's into it.
- **In the page:** a button on each battery's box in the [Architecture drawing](#the-two-batteries-in-the-drawing).

**What is known of the wiring:** KingSong's note for battery 1.92 speaks of parallel batteries ([changelog](bms/changelog.md)). **Made up:** both meet at the controller with nothing between them but each pack's
own switch; the output switch lets current in even when it is off, through its diode (0.7 V), so braking always finds a way; the charger has its own way in, through the charge
switch, and its current is shared equally by the packs that take it; the controller has no other source of power; the wheel turns freely when the supply is cut.

**Real packs hand their messages over once in a millisecond** (`BEAT`), ten times less often than the rig's usual beat, as each stop of the chips costs. Each byte arrives exactly 1 ms after it was sent
(`SerialWire`, `steady`). Without that the bytes came in bunches with small gaps, and the controller, which takes a gap for a message's end, lost the packs' answers.

**How it is checked** (`test/supply.test.js`, `test/packs.test.js`, `sim/web/test/batteries.test.js`)
- The sharing by hand, with stand-in packs: alike, unequal, one off, one out, none on, with a charger.
- **A ride of 6 s on two real packs is the ride on the small batteries:** the same speed, volts and charge within 0.04 km/h, 0.02 V and 0.001%.
- Both packs too hot, one pack too hot, too much current, both cut while riding, and charging: what comes out is in [bms/overview.md](bms/overview.md#4-switching-the-output-off).
- One battery out, with the small packs: all 20 controller versions.
- A real pack taken out with its battery is silent, and answers again once it is back.
- 23 faults were put into this code one at a time. The tests found 15. Checks were added for the other eight, and each of those is now found too.

**Speed.** Node, processor time for 10 s of the benchmark ride, three times in turn on 27 December 2026 with a load near 12 at the end (`node sim/bench.mjs 255 10 cpu 113 packs`; `none` in place of 113 for our display model):

| | Small packs | Two real packs |
|---|---|---|
| Our display model | 2.7 to 3.2 s | 2.9 to 3.7 s |
| KingSong's display program 1.13 | 3.3 to 3.8 s | 3.5 to 4.3 s: **2.4 to 2.9 times real time** |

So a real pack costs a few hundredths of one processor core. With a load of 30 and more everything took two to three times as long. A browser: next section.
Before the idle loop was passed over, a pack alone cost 8.5 to 10% of a core.
With real packs the 20 s benchmark ends elsewhere, 3.881570 km/h and 35.939453 m, as their answers come at other moments; without them it ends at the same digits as before.

#### In the page
At a battery pack's box of the Architecture drawing, "Battery firmware" runs KingSong's battery program in both packs, in place of the small ones. **It is off when the page opens.**

- **Which programs:** the eight that know the simulated battery chip, 2.19 first (`batteryFiles()` in `firmware.js`), if this copy of the project holds them and the bootloader. The other 12 cannot be chosen.
- **The packs start before the wheel is there.** A pack needs about 15 s of its own time until it is settled. When a ride is made ready, the worker lets both run that long on their own, as fast as the
  computer can, and the page says so meanwhile. In Chrome that took about 0.2 s more than a ride without them.
- **So the controller never finds a pack silent at the start.** 2.55 first asks a pack about 1 s after power-on, and gives up on one that stays silent for some 24 s
  ([reference](controller/reference.md#riding-on-one-battery)). The settled pack answers the very first question within 0.1 s. A pack that is taken out for longer than that, then put back, is not asked again until the wheel is switched off and on; its
  battery feeds the motor all the same. Such a pack does not hear that the wheel is in use, so it likely goes by its stricter rules for standing still even while riding (not run).
- **They live on** when the wheel is switched off and on, stood up again or restarted: each new board joins the same two packs. Before the first power-on of a ride their time stands still.
- **The level, the charger and taking a battery out** work as with the small packs. If a pack's chip stops, the page says so and the ride goes on; if its program uses a part that
  is not modelled, the whole ride stops with a message, as with the controller's program.
- **Not on the page:** a way to cause a fault in a pack, such as heat; what a pack has in its memory; the pack's fault light.

**It keeps up with real time**, with KingSong's display program 1.13 riding too. Chrome 159 without a window, on the page itself (3D picture at 60 a second), 27 December 2026, load near 6 at the start:

| Battery packs, with display program 1.13 | Ride against the clock | Work for 20 ms of the ride |
|---|---|---|
| Emulated, three rides | 1.00 | 4.1, 4.5 and 6.6 ms |
| Battery firmware 2.19, four rides | 1.00 | 6.4, 5.7, 4.7 and 7.0 ms |

Each is the middle of 21 readings, one a second, of the Performance panel while riding at the tilt-back speed; the highest work seen was 8.6 ms. `bench.html?version=255&seconds=20&display=113` ran at 4.6 times real time, and
with `&packs=1` at 4.0. Not measured: a slower computer, or a browser with a window.

**How it is checked:** `sim/web/test/batteries.test.js` rides in the worker with each of the eight programs (2.19 only, unless started with `KS_VERSIONS=all`): both packs feed the motor and answer the controller, nothing is warned of, and one taken out
falls silent. Another ride starts on the stand and is switched on, off and on, then charged. A pack's chip that stops is reported. The choice was made, and ridden with, in Chrome.

## Motor and battery
Step 5 of the plan.

| File | What it is |
|---|---|
| `motor.js` | `Motor`: a three-phase motor with permanent magnets, as resistance, inductance, flux and pole pairs. It takes the three phase voltages, or an open bridge, and the wheel's speed, and gives the phase currents, the torque and the Hall sensors' state. `Battery`: cells in a row with one resistance; its voltage falls with the charge taken out and the current drawn. `S16`: the values for this wheel |
| `drive.js` | `Drive` joins them to the board. Once in every PWM period it takes timer 1's three outputs as the bridge's voltages, moves the motor, the load and the battery on by that period, and sets what the program's sensors would show: phase currents, battery current and voltage, and the Hall pins, each changed at the right moment inside the period. `FreeWheel` is a flywheel with friction; `Roller` turns the motor at a set speed |

**Where the values come from.** Resistance (0.046 Ω), flux, pole pairs and wheel size are the ones KingSong's program
itself works with: see [Motor](controller/reference.md#motor). They are not measurements, and the resistance rests on a
likely unit of current. **Made up:** the inductance (0.1 mH), the battery's resistance (0.12 Ω), the flywheel, the zero
level of the battery-current sensor. The battery is 20 cells, 84 V
full, 1,480 Wh, as KingSong states for the wheel. The motor has no saturation, no iron loss and no cogging, the bridge no
dead time and no voltage drop, and nothing heats up.

**How it is checked**
- `test/motor.test.js`, against formulas: a motor held still is a coil and a resistor (63.2% of volts/ohms after L/R seconds);
  torque is 1.5 × pole pairs × flux × the current a quarter turn ahead of the magnets; open wires show flux × electrical
  speed; power in is heat plus shaft power; the Hall sensors step 4, 5, 1, 3, 2, 6 and the other way backwards.
- `test/drive.test.js`, with KingSong's program, all 20 versions: standing still each reads 84 V, no current and no speed;
  tilted forward each pushes forward; the torque fits the formula; on a roller at 10, 30 and 50 km/h each reads the speed
  within 1% and follows the rotor within 15°, with no Hall errors; the program's own figure for the generated voltage fits
  the model; in the air the wheel runs up to the speed where the motor generates the battery's voltage.

**Found on the way:** the program's unit of phase current is likely 0.035 A and not 0.01 A. The first rides with a rider
showed it: the program's own limit on battery current cut in at a quarter of its setting and the rider fell. Also: a Hall change must come at its own moment inside the PWM period. Changed only at the period's end,
the program's speed read up to 9% wrong at 50 km/h in the versions with 12,000 periods a second.

**Speed:** a riding board runs at about twice real time (72 million instructions a second on the computer used here). The search for
the next interrupt took a third of the time until its answer was kept between changes.

## Charging
A made-up charger beside the battery model, so that what KingSong's controller program does while charging can be run.
What the program does is in [controller/reference.md](controller/reference.md#charging); this section is about the model.

| File | What it is |
|---|---|
| `charger.js` | `CHARGERS`, the ones to choose from, and `Charger`: plugged in or not; a voltage it charges to and a current it can give. It gives its full current until the battery's terminals come near its voltage, then (its voltage − the terminals' voltage) / the battery's resistance. It takes nothing back. Two chargers act as one that gives the sum. `timeLeft()`: seconds until the battery model is at 99.9 % |
| `board.js` | `charger(plugged)` sets pin B12, which the program reads to know of a charger. `charging` is true while the program holds pin C1 low |
| `drive.js` | Given a charger, it adds the charger's current to the battery model in every PWM period, as long as `board.charging` is true, and shows the current on converter input 10 |
| `pack.js` | `reads(volts, amps, charge)`: the stand-in pack reports these, spread evenly over its cells, in place of its fixed readings |

**The chargers**

| In the page | Figures | Where they come from |
|---|---|---|
| Stock charger | 84 V, 5 A | KingSong's page for the S16 Pro gives a 5 A charger, two charging ports and 4 to 5 hours [1]; KingSong Europe gives 84 V, 5 A and two GX12-4 ports [2]; two shops the same [3] [4] |
| Two stock chargers | 84 V, 2 × 5 A = 10 A | KingSong: up to 10 A with two chargers [1] |
| Fast charger, 10 A | 84 V, 10 A | A FreeMotion charger in a shop [5]. **No fast charger sold for the S16 Pro was found.** This one is not listed as fitting it, and has a GX16 plug where the wheel has GX12. That it could be used is made up |
| Too strong, 15 A | 84 V, 15 A | Made up, to show the program's limit of 12 A at work |

From empty the stock charger takes 4.2 hours in the model, inside KingSong's 4 to 5. Whether one port of the wheel can carry 10 A is not known.

**From KingSong's program** (read in 2.55, then run on all 20 versions): pin B12 tells it of a charger, pin C1 is how it
stops the current, and input 10 is where it measures the current, 17 units for each step of 4,096.

**Made up:**
- How a charger's current falls off near full, and so the last part of the time to full. No charger was measured.
- The 15 A charger, and that a 10 A charger could be plugged into one port: see the table below.
- That pin C1 switches the charging path, so that a high pin stops the current at once and wholly. What the pin switches on the board was not seen.
- The rest level of the current sensor: half of the converter's range. The program accepts a rest level between 1,082 and 3,246 steps.
- That a charger gives the board its supply, so that plugging one into a wheel that is off starts the program. This is likely and not shown: the program then holds its own power, which fits.
- In the page, each stand-in pack reports its own battery's voltage spread evenly over 20 cells, its current
  each, and its level. They have no cells of their own, balance nothing and switch nothing off. No pack protects the battery here:
  what a real pack does when charging is in [bms/overview.md](bms/overview.md#5-charging), read in its program and not simulated.
- Nothing heats up, and the battery model takes any current.

**Without a charger given, a ride is as before:** `Drive` leaves input 10 alone, and the benchmark ride ends at the same
speed, place and lean to the last figure (`node sim/bench.mjs 255 20`).

**How it is checked**
- `test/charger.test.js`, against the formula: no current when unplugged or when the path is switched off, the full current
  far below the charger's voltage, less near it, none above it.
- `test/charging.test.js`, with KingSong's program, all 20 versions: what is listed in the controller's reference with "run".
- `test/pack.test.js`: a pack given readings reports them.

**In the page** the **Charger** panel has the choice of charger, a button to plug it in or take it out, and what matters while
charging: the current, the battery's level and voltage, the time to full, the motor, and what KingSong's program does. The Charger box
of the [Architecture drawing](#the-architecture-panel) has the same choice and button. Whether a charger is in is taken from the ride
itself in both places, so they cannot disagree. The level can be set by hand in the panel or at either battery's box, for both at once, so that
there is something to charge; nothing on a wheel can do that.

- **A charger goes in only while the wheel is parked on its stand,** switched on or off, and with one in, the wheel cannot be
  stood up. Otherwise the button is off and the panel says why. **This is the page's rule, not the program's:** KingSong's program goes
  on balancing when a charger is plugged in ([reference](controller/reference.md#charging)).
- To choose another charger, take the first one out. A new ride starts with none in.
- After error 23 the panel keeps the number for as long as the current stays stopped; the program takes it off the display for about a
  second in every ten (run in 2.55 with 15 A, for 40 s).
- The code: `sim/web/charging.js` (the words), `worker.js` `supply()` (the rule), `app.js`. Tests: `sim/web/test/charging.test.js`
  (the words, and 2.55 with each charger: plugged in on the stand, taken out, then ridden) and `engine/test/charger.test.js`.
- Seen in Chrome on 2026-12-26 with 2.55, starting at 50 %: 5.0 A with one stock charger, 10.0 A with two and with the
  fast one, the level rising; 15 A stopped with error 23; Space refused with the cable in; then out, switched on, and ridden to over 30 km/h, where the
  button was off. The same state on the drawing. The panel in a window of its own was not seen: the browser blocked the window.

**Source:** [1] [KingSong S16 Pro](https://www.kingsong.com/products/kingsong-s16-pro), KingSong. [2] [KingSong S16 Pro](https://kingsongeurope.com/product/kingsong-s16-pro/), KingSong Europe.
[3] [KingSong S16 / S16 Pro](https://www.neverwheelup.com/product/kingsong-s16-s16-pro/), NeverWheelUp. [4] [KingSong S16 Pro](https://oneride.eu/en/electric-unicycles/761-kingsong-s16-pro-electric-unicycle.html), OneRide.
[5] [FreeMotion 84V/10A](https://zoomride.com/product/freemotion-84v-10a-fast-charger-3-pins-gx16/), ZoomRide. In [sources.md](sources.md) these are [54] and [64] to [67].

## Wheel and rider
Steps 6 and 9 of the plan, in `wheel.js`.

**Forwards and backwards** it is a pendulum standing on a wheel that rolls without slipping: the textbook equations of a
wheeled inverted pendulum, with air drag and rolling resistance. The wheel is the tyre and the motor's turning part. The
body is everything that tilts: shell, batteries, pedals and a rider standing stiffly on them. The motor pushes the wheel
forward and the body back by the same torque. The rider rides by `lean`: how far the weight is ahead of the shell's own
upright line.

**The page's rider keeps their own balance** (`poise` in `engine/wheel.js`, `POISE` in `engine/rider.js`; since 2026-12-26). Before, the
lean was counted from the shell, so pedals that tilted took the rider's whole weight along. Seen with 2.55 and the 88.5 kg man, run in
the simulator: after a short lean, upright again, the wheel went on from 15 to over 17 km/h; and after a 9.7° lean to 48 km/h, upright again,
tilt-back dragged the rider back to -18°, through a standstill and into reverse at 35 km/h. That was our model's fault and not KingSong's program's.
Now the page's lean is how far the weight is ahead of the **vertical**. The equations are the same; what follows is
**made-up behaviour, not physics**, and none of it was measured on a rider:
- **Ankles:** when the pedals tilt, the rider answers within about a quarter of a second, as far as 12°.
- **Tilt-back beyond 12° takes the weight back.** So a rider who leans on is slowed. We chose this because a rider who stayed
  upright on any pedals would not be slowed by tilt-back at all: only weight behind the axle brakes. A rider who leans on
  against it (the forward key held) goes up and down between about 20 and 30 km/h on a new wheel (3° lean, 2.55), as the program raises and lowers the pedals.
- **A lean that is only kept gives way to tilt-back.** Above 15 km/h, pedals that come back take away a forward lean with no key held, all of it at 4° back.
  Any forward lean gains speed on and on, so before this one press of the key ended in that up and down. Now it settles at about 25 km/h
  with the pedals 3° to 4° back (3° and 4.2° leans, 2.55; 2.40 alike). A 9° lean still swings for over a minute, more and more gently.
- **After a stop out of tilt-back the pedals are still back,** 7° at 2 km/h, and come level over some 15 s (2.55, about 0.5° a second). The rider
  stands upright, the wheel stands still and the motor pushes only 1 N·m, so this is the program's own tilt running out and not our rider: read in the code and run alone, it takes
  25 s from 8° to level at any speed ([how fast the tilt-back goes away](controller/reference.md#how-fast-the-tilt-back-goes-away)). The pedals then stand about 1° forward for a while: the program's too.
- **Upright at walking pace** (below 5 km/h) the rider leans a little against the roll until the wheel stands still.
- **Asked to stop** (Space held) the rider leans up to 5° back until it stands still, and does not roll back.
- **Upright at speed it only rolls out,** by drag and the made-up rolling resistance: about 0.1 km/h less each second at 6 km/h, 0.2 at 14 and 0.7 at 40 (run, 2.55). To
  stay exactly upright while slowing, the motor has to push a little, so it rolls out longer than the resistance alone would give.
- **The swinging pedals of 2.37 to 2.53** (below) are still there from about 18 km/h on: 2.37, 2.46 and 2.50 were looked at.
- The test rides, the benchmark, the rides without a rider and `sim/bluetooth/run.sh live` do not use this: there the lean is still counted from the shell.

**How it is checked:** `web/test/riding.test.js`, `engine/test/wheel.test.js`; ridden in Chrome on 2026-12-26 with 2.55 and the 88.5 kg man, at about 0.7 of real speed, before
the last merge of main: two short taps to 8.4 km/h, Space held to a stop, switched off onto the stand, switched on, ridden to
10.5 km/h, stopped, parked with L, stood up, 47 km/h with tilt-back to 13°, stopped from there; and steering both ways and backwards; no errors. With main merged in and the average female: 19 km/h, a stop, switched off, on again, parked with L.

**Sideways** it is simpler and less of it is physics. While the rider balances, the lean to the side follows the angle
the rider asks for, and the wheel turns at the rate of a banked turn: g × tan(lean) / speed, fading out below walking
pace. When the rider stops balancing, everything falls over as one piece about the tyre's contact with the ground. That is up to the fall: from there on see [A crash](#a-crash).

**The motion sensor** shows what a sensor at the axle would: the tilt, the push of speeding up, the turning rates, and in
a banked turn no pull to the side.

**Made up:** the test rides' rider (80 kg on a wheel of about 30 kg, the weight 0.75 m above the axle, 12 kg m²), the drag, the rolling
resistance, how fast the rider changes lean, and the speed below which leaning stops turning the wheel. The rider does
not react to anything: no bent knees, no stepping off, no correcting when the pedals move. Turning does not change the
forwards-and-backwards equations. The tyre never slips and the road is flat; only the page's [dirt road](#the-dirt-road) is not.

**Riders with a weight and a height** are in `rider.js`, for the page. `ridden(rider)` puts the rider on the wheel's
shell and gives the values `Wheel` takes, and the mass the suspension carries:

- the mass that tilts = shell + rider;
- its centre above the axle = (shell × its centre's height + rider × the rider's centre's height) / the mass;
- its inertia = each one's own, plus each one's mass × (its distance from the shared centre)²;
- the drag = 0.4, taken for a rider of 80 kg and 1.75 m, × √(weight × height / (80 kg × 1.75 m)).

**All of the scaling is made up and simple.** The rider's centre is taken to be 0.56 of the height above the soles. The
rider's own inertia is mass × (height / 4)². The pedals' top is 0.05 m below the axle with the rider at rest: judged from
KingSong's picture of the wheel from the front [54], not measured. A dealer gives a pedal height of 230 mm [91]; ours are 50 mm
below the axle, 179 mm above the road. Whether the 230 mm is with a rider on is not said.

**The wheel weighs 33 kg** under the page's riders (the owner's figure, 2026-12-26). It is a review's weight for the
S16, 73 lb [56], used here for the S16 Pro. KingSong's page gave 31.8 kg for the S16 Pro when read again on 2026-12-26 [54]; the owner's 33 kg is kept. **How the 33 kg are split
is made up:** 8 kg turn (motor, rim, tyre) and 25 kg are the shell, with its centre 0.1 m above the axle and 0.6 kg m² of
its own.

| Rider | Weight | Height | Mass that tilts | Centre above the axle | Inertia about it | Drag | Sag |
|---|---|---|---|---|---|---|---|
| Average female: the page's default | 74.9 kg | 1.626 m | 99.9 kg | 0.670 m | 23.8 kg m² | 0.373 | 22.2 mm |
| Average male | 85.5 kg | 1.758 m | 110.5 kg | 0.746 m | 30.6 kg m² | 0.414 | 24.6 mm |
| Custom, as an example 6 ft 1 in and 195 lb | 88.5 kg | 1.854 m | 113.5 kg | 0.793 m | 35.0 kg m² | 0.433 | 25.2 mm |
| Custom, shortest and lightest | 30 kg | 1.20 m | 55 kg | 0.385 m | 7.0 kg m² | 0.203 | 12.2 mm |
| Custom, shortest and heaviest | 180 kg | 1.20 m | 205 kg | 0.558 m | 22.8 kg m² | 0.497 | 45.6 mm |
| Custom, tallest and lightest | 30 kg | 2.30 m | 55 kg | 0.721 m | 28.2 kg m² | 0.281 | 12.2 mm |
| Custom, tallest and heaviest | 180 kg | 2.30 m | 205 kg | 1.099 m | 88.5 kg m² | 0.688 | 45.6 mm |
| No rider: the wheel alone | none | none | 25 kg | 0.100 m | 0.6 kg m² | 0.100 | 5.6 mm |
| The test rides' rider (`RIDDEN`, `SPRUNG`): 80 kg on a 30 kg wheel, set by hand | 80 kg | not given | 102 kg | 0.750 m | 12 kg m² | 0.400 | 22.7 mm |

- **The page's list,** in the owner's order (2026-12-26): average female, the default; average male; custom; no rider. Until
  then the first and default rider was a man of 6 ft 1 in and 195 lb, the owner's figures. He can be entered as Custom. **Notes on
  this page of tries made before that change, where they say "the default rider", mean him.**
- **The two averages are the same kind of figure, from one report** [55]: the mean weight and height of women and of men aged 20 to 29 in the
  United States, measured from 2015 to 2018. Women: 74.9 kg and 162.6 cm, tables 3 and 9. Men: 85.5 kg and 175.8 cm,
  tables 5 and 11. The four tables were read again for this. One small difference: pregnant women are left out of the
  weights. The owner asked for ages 20 to 29 and named no country; the United States was our choice, and **the owner has since
  said to keep it** (2026-12-26). For all ages from 20 up the report gives higher weights: 77.5 kg and 90.6 kg.
- **Custom** takes a height of 120 to 230 cm (4 ft to 7 ft 6 in) and a weight of 30 to 180 kg (67 to 396 lb). **The limits
  are made up:** the owner asked for them a bit wider than the first 140 to 210 cm and 40 to 150 kg (2026-12-26). Over 120 kg the panel says that it is more than the load KingSong
  gives [54]. It starts as the average female, until something else is entered.
- **The formulas over that range.** The centre of the weight is always 0.56 of the height and the spread always a quarter of
  it, whatever the weight or the build, so a heavy rider and a light one of one height differ by weight alone. Nothing turns over or
  jumps: more weight or more height always gives more inertia, more drag and a higher shared centre. Real bodies differ more: where a heavy person carries the
  weight, and that a woman's centre is likely a little lower than a man's, are left out.
- **No rider** is the 33 kg wheel by itself: 8 kg turn, and only the 25 kg shell tilts and rides on the spring. Its drag,
  0.1, is **made up**, like the shell's other figures. The keys still move the weight ahead or to the side, as a push on
  the wheel would. **The sideways balance is not real here:** the model keeps the wheel up sideways as if a rider did it.
  A real wheel with nobody on it would likely fall over.
- **What 2.55 does with them at low speed** (`test/rider.test.js`): let go, all stand upright. Leaning 2° forward for
  3 s, the average female reaches 3.2 km/h, the average male 3.4 and a man of 6 ft 1 in and 195 lb 3.5; the four riders at the ends of the limits
  2.1 to 4.6. Leaning 3° back for 3 s brings each nearly to a stop (between 0.8 km/h backwards and 0.6 forwards); the wheel never tilts more than 1.9°. With no rider it stays upright and in place when let go, and with the weight put the
  same 2° ahead and 3° behind it creeps at 0.2 and -0.5 km/h and tilts 0.3° at most.
- **On all 20 versions**, run once by hand in the simulator on 2026-12-26 and not a test: with no rider every version
  stayed upright, with no fault, and the average man rode on every one (2.9 to 3.4 km/h after 3 s on the 2° lean).

**The test rides still have their own rider, and why.** The owner asked for the test rides to carry the page's default rider,
then the man of 6 ft 1 in. It was tried on 2026-12-26 (`RIDDEN` and `SPRUNG` worked out by `ridden()` from him) and **held back, because
the rides changed in kind, not only in their numbers.** Run in the simulator, all 20 versions, the rides of
`test/findings.test.js` and `test/limits.test.js`:

- **No version dropped the rider, and none raised a fault.** Standing, riding off and slowing down were as before.
- **2.54 and 2.55 rode smoothly, as before.** Their figures moved by up to 2 km/h: the top speed on a 6° lean rose by
  1 to 2 km/h, and the first beep with the voice off came at 19.1 km/h, where it had been 18.1.
- **2.37 to 2.53 swung their pedals at speed.** Four versions were followed half second by half second on the ride with
  a 6° lean. In 2.40 the pedals swung over 2° to 5° within each half second from 18 km/h on; with the test rides' rider
  they were steady to 22 km/h and then swung over about 1.5°. In 2.50 and 2.53 they swung over about 3° from 23 km/h.
  In 2.55 they did not swing. The other versions were not followed; by their end results they group as 2.37 to 2.41, 2.42 to 2.53, and 2.54 with 2.55.
- **What that did to the findings' rides:** "the pedals begin to come back" was at 18 to 25 km/h (it was 23 to 25, and
  the finding is 24); 2.37 to 2.41 reached 40 km/h on a 6° lean before the tilt-back won (it was 35) and ended the ride
  at 33 km/h (28); with a 30 km/h setting and the voice on, 15 of the 20 versions beeped, first at 28 to 33 km/h, where none
  had beeped; the first beep of 2.37 to 2.41 with the voice off came at 18.2 km/h (it was 19.2).
- **Which value does it:** the inertia alone, as far as 2.40 shows. With the test rides' 102 kg and 0.75 m and only the inertia raised from 12
  to 35 kg m², 2.40 swung the same way; with the default rider's weight, height and drag and the inertia left at 12, it
  did not. The woman's 23.8 kg m² made 2.40 swing as well.
- **What it means is not known.** The rider here is one stiff piece with the shell, so the pedals have to turn all of
  the rider with them. A real rider's ankles give, and the pedals turn far less than that. So a stiff rider of 35 kg m²
  may be further from a real one than the old made-up 12, and the swinging may be the model's and not the wheel's.
  Nothing here says a real wheel does this. The findings in
  [docs/controller/reference.md](controller/reference.md#what-simulated-rides-showed) were made with the test rides'
  rider and stand as written.
- **So the page's ride is not the tests' ride.** The page's two averages have 2.0 and 2.5 times the test rider's inertia, a custom rider 1.0 to 5.4 times, and
  on the versions up to 2.53 the page's rides swing at speed as described. The suspension in the page carries the chosen
  rider; in the tests it carries 102 kg.

**How it is checked**
- `test/rider.test.js`: the figures in the table against sums worked by hand; the wheel's 33 kg; that `RIDDEN` and
  `SPRUNG` are unchanged; the limits' four corners in proportion; and 2.55 carrying both averages, the man of 6 ft 1 in and the four corners: upright when let go, forward on a 2° lean, slower on
  a 3° lean back, never tilted more than 6°; and 2.55 balancing the wheel with no rider. **No test rides the other 19 versions with these riders.** The trial above
  was run once by hand and is not a test.
- `test/wheel.test.js` and `test/sideways.test.js`, against results worked out by hand: a small tilt grows as
  cosh(t × √(m g l M / (M J − (m l)²))); energy is kept while falling; at the right angle for a torque the wheel holds the
  angle and gains speed at torque / (radius × M); drag and rolling resistance; a full circle of radius speed² / (g tan(lean))
  ends where it began; falling sideways grows as cosh(t × √(M g h / J)); the sensor's readings in each case.
- `test/ride.test.js`, with KingSong's programs, all 20 versions: let go, each keeps the rider upright and in place;
  with a 2° lean each rides forward; with a 3° lean back each slows; the wheel never tilts more than 6°.
- `test/findings.test.js`: seven findings from the controller pages shown on a ride or on a bench, each in all 20 versions.
- `test/limits.test.js`: five more rides in all 20 versions, with a display connected and the beeper's pin watched: the
  speed warnings with the voice on and off, a 30 km/h setting on a battery at 65 V, the battery falling to 58 V, and a serial
  number that fits 2.55's region rule. The settings are made from the phone's line, as the app would.
- `test/turning.test.js`: a turn, a fall to the side, and the lean at which the motor is cut, all 20 versions.

What these runs showed about the programs is in [controller/reference.md](controller/reference.md#what-simulated-rides-showed).

## Suspension
`engine/suspension.js` is one weight (the shell, the pedals and the rider) on a spring and a damper, above a wheel that
follows the road exactly, with hard stops. `engine/linkage.js` puts the shock behind a linkage, with the figures KingSong
publishes. The plan for more, and what the sources say, is in [suspension-plan.md](suspension-plan.md).
**Nothing here was measured on a wheel, and on the paved road it moves the picture only:** the controller's program, the motion sensor and
the ride do not feel it, and that road's bumps do not slow the wheel. On the [dirt road](#the-dirt-road) it acts on the ride.

| | Value | From |
|---|---|---|
| Travel at the wheel | 88 mm | KingSong [54], [90] |
| Travel of the shock | 51 mm | KingSong's page for the S16, not the Pro [90]: likely the same |
| Spring | 750 lb, taken as 750 lbf/in = 131.3 N/mm | KingSong [54], [90]; the unit is ours: likely, not known |
| Leverage: the shock's movement for each mm at the wheel | 51 / 88 = 0.580, the same all the way | Worked out; that it is even is **made up** |
| Spring as the wheel feels it | 131.3 × 0.580² = 44.1 N/mm | Worked out |
| Preload | 0 mm of spring | **Made up**; whether the shock has a collar is not known |
| Damping at the wheel | 1100 N·s/m going in, 2200 coming out | **Made up**: about a quarter and a half of the 4416 N·s/m at which the average male would just not bounce |
| What rides on the spring | The rider and a 25 kg shell | The shell is **made up** |

- **How the linkage works** (`Linkage`). With the wheel pushed in by `used`, the shock is pushed in by `shock(used)`, and
  `ratio(used)` is how fast the one moves with the other. The spring's push at the wheel is its force × the ratio, because
  the work at the wheel is the work at the shock. KingSong gives only the two ends, so the ratio is taken to change in a
  straight line about its average, by a `progression` that is 0 by default: above 0 the suspension gets stiffer as it
  goes in. The page has no slider for it.
- **Sag.** The average female, the default (99.9 kg with the 25 kg shell), sinks 980 N / 44.1 N/mm = 22.2 mm, 25 % of the
  travel; the average male (110.5 kg) 24.6 mm, 28 %; the wheel with no rider (25 kg) 5.6 mm, 6 %; a custom rider from
  12.2 mm (30 kg, 14 %) to 45.6 mm (180 kg, 52 %), so nobody who may be entered rests on the stop. With the other reading of "750 lb", as the force with the shock pushed right in,
  the default rider would sink 45 mm.
- **The test rides are not changed.** They and the benchmark keep `SPRUNG` (80 mm, 25 N/mm, 400 N of preload: all made
  up), and the suspension does not act on the ride in either.
- **Checked:** `test/suspension.test.js` (the sag, the period of the bounce, the stops) and `test/linkage.test.js` against
  results worked by hand: the pound an inch, the stiffness at the wheel, the preload, the sag of 113.5 kg and of the average female, that
  pushing the wheel through its travel puts the same energy into the spring whatever the leverage curve, the period of
  the bounce on the linkage (0.314 s), and a spring changed while riding. `web/test/worker.test.js` sends the page's
  settings to a running ride and checks where it comes to rest. The linkage code was broken on purpose in six places;
  each was caught, and so was a worker that drops the spring's settings.
- **Looked at in Chrome** on 2026-12-26, before the Road choice moved to the Scene panel: the panel's sliders and
  readouts (550 lb/in with 4 mm of preload showed 32.4 N/mm and 27 mm of sag, as worked by hand), and a ride over the
  bumps at 20 to 47 km/h, where the wheel went 15 to 35 mm in and the bar and the picture followed. With the stiffest
  spring and most preload it stood fully out, and the drawing held together at 88 mm. At 47 km/h it hit the stop once.
- **The ride is not slowed.** `node sim/bench.mjs 255 20 cpu` ends as before, `3.909044 km/h, 35.984297 m, pitch -0.013232633`,
  in 12.2 ms of processor time for 20 ms of ride (15.1 ms before the change, on a busier computer). The benchmark's own
  suspension is `SPRUNG`, so this shows only that the changed `step` costs nothing that can be seen.

### The dirt road
The owner's wish (2026-12-26): a dirt road parallel to the paved one, with bumps and jumps that grow until they are too big, and
then the same again. `engine/track.js` is its shape, `engine/dirt.js` what happens on it, `web/dirtroad.js` what is drawn.

**Where.** Its middle is 8 m to the right of the paved road's, and it is 4 m wide. Where the wheel is across the scene says what
it rides on: up to 3.2 m either side of the middle line the paved road, with the Scene panel's choice of bumps; from 6 to 10 m to the
right the dirt; from there on to the right [the desert](#the-desert); between the two roads is level grass, and to the left of the paved road a strip of grass and then [hills with moguls](#the-hills). No kerb anywhere. Grass and dirt roll as easily as the paved road here, which is made up. Until this
change the paved road's bumps went on for ever to both sides, without being drawn there; now they end with the road.

**The series.** Six sizes, 10, 22, 34, 46, 58 and 70 cm. Of each size first a bump, then a jump, one every 20 m from 50 m
ahead of the start; after the last one 60 m, and the next series. A sign beside each gives the height: yellow for a bump, orange for a jump. The shapes are **made up**:

- a bump is a rounded hump, 1 m long and four times its height more;
- a jump is a ramp that curves up and ends 1 in 3 (18°) at a lip, with a face of 45° behind it.

**The rider's knees** (`engine/knees.js`, the owner's wish of 2026-12-26). On the dirt road the rider is a weight of their own above the shell, on a spring
and a damper with a limited travel. All of it scales with the rider, and **all the figures are made up**: standing, the knees give 3 % of the height (4.9 cm for
the average female, so her spring is 15.1 kN/m); they bend by 10 % of it at most (16.3 cm); the damping is half of what would just stop a bounce. In the air the legs straighten and the
feet stay on the pedals. On the paved road the rider is one stiff weight, as before.

**Thrown off.** A landing that bends the knees right through throws the rider off: nobody is on the wheel, it lies on its side, and "Reset" goes on from there. **This
rule is made up.** With the average female it comes at about 3.4 m/s, a fall of 0.6 m, when the suspension is nearly or quite on its stop too. A wheel whose pedals tilt 45° is down as well, as on the paved road.

**How "too big" was found.** It is the first size that throws the rider off, for 2.55 with the page's average female, who
[keeps her own balance](#wheel-and-rider), and the suspension as the page starts it, ridden at about 15 km/h. Run in the simulator on 2026-12-27, one series:

| | Speed onto it | In the air | Comes down at | Suspension used, of 88 mm | Knees bent, of 163 mm | Pedals tilt up to |
|---|---|---|---|---|---|---|
| Bump, jump of 10 cm | 17.9, 15.9 km/h | 0.17, 0.17 s | 1.0, 0.9 m/s | 43, 49 mm | 83, 90 mm | 2, 2° |
| 22 cm | 15.1, 15.1 | 0.34, 0.37 | 2.1, 2.2 | 59, 60 | 116, 118 | 4, 4 |
| 34 cm | 15.1, 15.2 | 0.45, 0.46 | 2.8, 2.8 | 73, 73 | 141, 142 | 6, 4 |
| 46 cm | 15.1, 15.1 | 0.52, 0.48 | 3.3, 3.2 | 83, 81 | 159, 156 | 8, 3 |
| **58 cm: too big** | 15.1, 17.1 | 0.57, 0.57 | 3.7, 3.7 | 88, 88 | right through: thrown off | 9, 7 |
| 70 cm: one size past it | 16.5, 16.8 | 0.60, 0.57 | 4.0, 3.9 | 88, 88 | right through: thrown off | 22, 6 |

(After each fall the ride began again behind the obstacle.) **It depends on the speed.** At 10 km/h she stayed on over everything but the jump of 70 cm. At 20 and 25 km/h 34 cm still went well and
46 cm threw her off, bump and jump. The average male at 15 km/h: thrown off from 58 cm on too.

**With a lean that is kept, as the page's keys give it.** 10 and 22 cm, bump and jump, one at a time, with leans of 2°, 5° and 10° kept, and with 5° let go just before: at 20, 25 and about 30 km/h the 22 cm ones
were ridden over every time, 24 of 24. `web/test/jumps.test.js` rides the four small ones in the page's worker, with the lean kept and with Space before them.

**What is physics.** On the dirt road the wheel (8 kg), the shell (25 kg) and the rider move up and down each on its own, with the
suspension and the knees between them, in steps of one PWM period.
- *On a slope* gravity slows and speeds the ride, and the rider's rising and falling makes the body heavier and lighter as it balances. The motion sensor feels the shell's.
- *Leaving the ground.* The ground can only push. When it falls away faster than the weight and the suspension bring the wheel down, the wheel is in the
  air. The suspension pushes it down until it hangs at the end of its travel.
- *In the air* everything falls together, and gravity turns nothing. Nothing holds the tyre, so the motor spins the wheel freely. It turns the **shell alone** the other way (0.85 kg m²
  about the axle, made up): a weightless rider's feet hold no pedal.
- *The rider in the air* leaves the lip still turning forward, 60° a second on a jump of 22 cm at 25 km/h. **Made up:** they bring the legs back under their weight, to the lean they ride with, as a swing
  does that just does not swing past (12 a second: most of it is done after a quarter of a second). That takes no ground: the feet go one way and the weight the other.
- *Landing.* The wheel's own fall ends at once; the rest goes into the suspension and the knees. The feet have the pedals again: rider and shell tilt as one.
- The wheel is round: it rolls over a lip and does not reach into a corner.

**What is made up,** besides the knees and the rule above. The tyre does not give, and grips at once at any speed: a wheel that lands spinning too fast gives the ride a push, it does not skid. On the ground the rider still tilts backwards and forwards
with the shell as one stiff piece, apart from the ankles, and bending the knees does not bring the weight nearer to the axle.
In the air the wheel keeps its direction and its lean to the side goes on. A jolt is felt by the sensor and the balance over 5 ms.

**Off a kerb nothing happens, as riders know.** A plain drop of 12 cm from level ground at 15 km/h, 2.55 with the average female (run in the
simulator): 0.12 s in the air, the wheel's speed changes by less than 0.1 km/h, and the pedals move by 0.2°. The owner has ridden such drops many times without any tilt-back.

**A steep face, and a fault of our model that is mended** (2026-12-27). A bump's face pushes the wheel up and back, the body tips forward, and the program answers with a lot of torque
(over 200 N·m on the 46 cm bump). What is left of it as the wheel leaves the top spins the free wheel up. Until this date the rider was one stiff piece with the shell in the air too. To bring the
pedals level the program then had to turn some 70 kg m² against a wheel of 0.2, and raced the wheel: to 62 km/h on a 12 cm bump with the first, stiff rider, and with the rider who
keeps their own balance to 61 km/h *backwards* over the 46 cm bump at 15 km/h. That landed at 15 km/h, stopped short, and tipped the pedals up to 37° forward.
That was our made-up rider's fault, not KingSong's program's. With the feet weightless the program levels the shell at once:

| Bump, at 15 km/h, average female, 2.55 | Pedals tilt, rider stiff in the air | Pedals tilt now | Wheel's speed in the air, before and now |
|---|---|---|---|
| 12 cm, by itself | -5° to 2° | -1° to 2° | 30, 18 km/h |
| 34 cm, in the series | -8° to 17° | up to 6° | 51, 25 |
| 46 cm, in the series | -12° to 37° | up to 8° | 70, 33 |

At 20 km/h the pedals stayed within 10° up to 34 cm. The 12 cm bump's 22° to 45° that a script had shown for such a rider, before the knees and with quicker ankles, is not seen: 2° at 10, 15 and 20 km/h.
Tried and left out: a tyre that skids when it has to push harder than 0.7 of its load. By itself it did not help; with the weightless feet it changed the pedals by a few degrees at most and "too big" not at all.
**The rider who fell on jumps** (mended 2026-12-27, reported by the owner from the page). With only the shell turning in the air, the rider went on turning as they had left the lip and did nothing about it.
Over the 22 cm jump at 25 km/h with a kept lean of 5° they went from 11° to 38° ahead of the wheel in 0.43 s. The pedals were level as it landed and the program did all it could (180 N·m), but no motor catches
that: the pedals reached 45° and the wheel was down. It happened from 20 to 25 km/h on, on the 22 cm bump too with more lean; the knees were never bent through. The series test, at a steady 15 km/h, did not show it.
The legs above mend it: the same jump now keeps the pedals within 9° and the rider within 11°.

**None of this is measured on a wheel or a rider,** and it is not a warning or a promise for riders. The other versions were not tried.

**In the page.** The Suspension panel's last rows give the last obstacle: its kind, size and the speed onto it; the longest time in the air there and how far
that went; how fast the wheel came down on the ground; the most travel used, with a warning if it hit the stop; how far the knees bent; and whether the rider stayed on or was thrown off, and why. The drawn rider's knees
bend and straighten with the model's (`web/crouch.js`). "Hit the stop" above them counts all of them in the ride.
The wheel's soft shadow is not drawn on the obstacles.

**Checked:** `test/dirt.test.js` against sums worked by hand: the flight off a lip 0.4 m high going up at 1 m/s (0.398 s, 1.59 m, down at
2.91 m/s); energy kept over a long hill; how far a fall pushes an undamped spring in, and that it reaches the stop from 1.30 m/s
on; the wheel's spin and the body's turning in the air, and how spin and speed meet on landing; level dirt rides as the paved road does; and off the dirt every number is the
same to the last bit; gravity turns nothing in the air; there the motor turns the shell and not the rider, who brings the legs back under the weight; how far a landing bends the knees, the three weights' common movement in the air, and that a hard one throws the rider off. `test/dirtride.test.js` has the 12 cm kerb,
and the ride of the table, about a minute: the rider must first be thrown off one size before the last, and on the smaller sizes the pedals stay within the 12° that her ankles bend. `web/test/obstacle.test.js`
steers from the paved road over the grass to the first bump and back in the page's worker. `web/test/scene.test.js` checks that what is drawn has the shape that is ridden.
**Looked at in Chrome** on 2026-12-27 with 2.55 and the average female: the up key tapped three times and the lean kept, steered along the dirt by a script that pressed the side keys. She rode over all six
bumps and jumps of 10, 22 and 34 cm at 22 to 28 km/h and was thrown off by the 46 cm bump at 24 km/h. Before that, on 2026-12-26 and before the rider's own balance and the weightless feet, with 2.55, the page's keys pressed by a script, at a tenth to a third of real time: the rider stayed on
over the bumps and jumps of 10 to 46 cm and was thrown off at the 58 cm bump (16.2 km/h, 0.58 s in the air, down at 3.7 m/s). The Suspension panel said why, the wheel lay
on its side without a rider, and "Stand it up" put both back, riding. The drawn knees bent on landing and were almost straight in the air. No errors came from the page.

### The desert
The owner's wish (2026-12-27): past the dirt track, to the right, a desert, a bit sandy and uneven; to the left of the paved road, grass (since then a strip of it, and [hills](#the-hills)). `engine/desert.js` is the
ground, `engine/dirt.js` rides it as it rides the dirt road (knees, leaving the ground, being thrown off), `web/land.js` draws it. **All of its figures are made up.**

**The ground.** It starts at the dirt road's right edge, 10 m from the paved road's middle. The first half metre is level, and over the next 7.5 m it takes on its shape little by little, so there is no edge to feel.
The shape is five waves that cross each other, on and on without repeating soon:

| | From crest to crest | Crest above the middle |
|---|---|---|
| Two long ones: the dunes | 38 and 23 m | 24 and 10 cm |
| Three short ones: the uneven ground | 7.5, 4.3 and 3.1 m | 5.5, 4 and 2.4 cm |

Together it is never steeper than 1 in 5. **Soft:** the sand holds the wheel back with 4 % of the weight, on top of the 1 % of every road here (about 42 N for the average female). Outside the [soft patches](#soft-patches) the sand does not sink in, and nowhere does it slide or grip less.

**What a ride over it shows** (run in the simulator, 2.55, the average female, 20 s with the speed held as well as the lean could):

| Speed | Suspension used, of 88 mm (22 at rest) | Pedals tilt | Longest time in the air |
|---|---|---|---|
| 10 km/h | 19 to 25 mm | -0.4° to 1.1° | none |
| 15 km/h | 15 to 30 | -0.7 to 1.3 | none |
| 20 km/h | 8 to 38 | -1.1 to 1.6 | none |
| 25 to 27 km/h | 0 to 49 | -10 to 0, most of it 2.55's own tilt-back of a new wheel | 0.08 s |
| up to 32 km/h | 0 to 59 | -17 to 0, the same | 0.23 s |

She stayed on in all of them. Upright from 15 km/h the wheel lost 4.2 km/h in 6 s on the sand and 1.0 on the pavement. Holding 25 km/h took about 5° of lean. Other versions and the other riders were not tried.

**Drawn.** The hills are one sheet whose corners are at the very heights that are ridden, every half metre near the wheel and further apart away from it; between corners it is within 1 cm there. The fine ripples are paint, and the
stones, bushes and tufts of grass are for the eye: the wheel rides through them. The camera goes up and down with the dunes, not with the bumps. The grass on both sides is green with blades now and has no lines every 5 m any more.
It adds four drawing calls: at most about 22,000 triangles of sand and 5,000 of stones and bushes, or 3,000 of grass. They are made anew every 8 m, one of the four in a picture, 0.2 to 6 ms each in Node on a busy computer.
A picture 2,726 dots wide took about as long as before by the clock (5 to 10 ms, both with much scatter), with the painted sand left out where hills lie over it; before that was done, the sand took about half as long again.

**Checked:** `engine/test/desert.test.js` (no step at any edge, the slopes, the softness by a sum worked by hand, the rides at 15 and 25 km/h, sand against pavement), `web/test/land.test.js` (drawn height against ridden height,
no holes, nothing moves when the sheet is made anew, a ride in the page's worker from the paved road onto the sand and back). Looked at in Chrome on 2026-12-27 with 2.55 by day, at dusk and at night with the headlight, onto the sand and
back over dirt and grass; there the lean went further than meant and she rode the sand at up to 48 km/h, 0.30 s in the air, without falling.
A fall on the sand is in the worker test too, and was seen in Chrome: the wheel lay on the dunes and the rider stood on them, with both shadows.

#### Soft patches
The owner's description of real rides (his word, 2026-12-27): sometimes the wheel gets stuck in the desert and falls to the side while the rider keeps going forward without it, and it can even stay
standing in the sand. **All figures here are made up** to look like that; none was measured.

**Where:** about every other square of 16 m has one round patch, 1.2 to 2.4 m in radius, none nearer than 20 m to the paved road's middle. The pattern is fixed and repeats after 1,024 m. They are drawn **paler and smoother** than the
sand around them, the deeper the paler, from the same table that is ridden. A wheel sinks up to 8 cm into the deepest.

**What it does to a wheel:** the sand holds it back with up to 12 % of the weight at a crawl, and with much more the faster it goes: up to 1.3 times the weight from 14 km/h on. KingSong's program pushes against that with all the motor has.
Where that is not enough, the wheel is stopped and the rider's weight goes on. Once the rider's weight is 20° ahead of the vertical, the rider goes on without the wheel, as in [a crash](#a-crash): down and sliding, or running it out below 12.6 km/h.

| Rides with 2.55, the average female, straight at the middle | What happened |
|---|---|
| Deepest sand, up to about 10 km/h at a small lean | She stays on; the wheel comes to a stand in it, or nearly. A lean of 6° from a standstill gets out, 4° does not |
| Deepest sand, in at 12 to 16 km/h | She stays on and comes out at 5 to 13 km/h |
| Deepest sand, in at about 17 km/h or more | She goes on without the wheel, which stops within about 0.5 m |
| Shallower sand (half as soft), in at 20 to 32 km/h | She stays on; it drops by 3 to 5 km/h on the way |

**Falls or stands:** the sand props the wheel up like a wedge that gives way when it is pushed too hard, and the leaving rider's feet push it, more the faster it was. So it depends on the ride. Tried in four of the deepest patches, in at 17 to 26 km/h, looked at
6 s after the rider left: ridden into straight, it stood in all 12 rides; with a lean of 6° to the side as it went in, it fell over in 9 of 12.
A wheel on its own [veers and falls](#a-crash) elsewhere; one that the sand holds does not veer.

**What KingSong's program (2.55) does with a wheel that stands stuck, with nobody on it:** it does not notice. It goes on balancing, level to within a few degrees, with about 0.1 to 2 N·m and next to no current. In two runs it did so for more than 10 and for about 105 s without a beep or
an error; the wheel swayed slowly to the sides, then went over, and at that the program cut the motor and beeped once. The slow swaying comes from our made-up sand.

**In the page:** the orange bar says that soft sand stopped the wheel, how fast it went in, and whether it stands or fell; Readings says "stuck in the sand, still balancing". The corner button says **Reset** for both, not "Stand it up": the ride with this rider is
over. Reset stands wheel and rider up at the same spot, in the patch, with the program started anew; lean well forward to get out.

**Checked:** `engine/test/desert.test.js` (the fixed pattern, the slopes at the rim, and with 2.55: standing, falling, slowly through, shallow sand), `web/test/land.test.js` (in the page's worker: into a patch, Reset, and out), `web/test/scene.test.js` (painted from the engine's own table).
Looked at in Chrome on 2026-12-27 by day and at night: the page drew moments of two rides that had been recorded from the page's worker in Node (a wheel left standing, and one that fell), because the computer was too busy to ride live there.
Not tried: other versions and riders.

### The hills
The owner's wish (2026-12-27): "to the left of the road is a bit of grass and then it goes into hills and moguls". `engine/hills.js` is the ground, `engine/dirt.js` rides it as it rides the dirt road and the desert, `web/land.js` draws it.
**All of its figures are made up.**

**The ground.** The strip of grass is level, from the paved road's edge to 12 m from its middle: 8.8 m wide. From there the ground rises little by little, and from 54 m on the hills are whole: three waves that cross each other, 96, 61 and 41 m
from crest to crest, up to about 9 m above the road and never below it. They get as **steep as 1 in 2.6 (38 %, 21°)**. About half of the ground has **moguls**: bumps in rows, 4 m from one to the next in a row, each row shifted by half of
that, 24 cm from hollow to crest. With them the ground is up to 52 % steep for a metre or so. **Grass holds the wheel back** with 2 % of the weight on the strip and 3.5 % on the hills, on top of the 1 % of every road here. The grass between the two roads does not.

**Plain slopes with 2.55** (the average female, on a slope without moguls or grass, run in the simulator). By hand the motor has to give the weight's part along the slope, 107.9 kg × 9.81 × sin(slope) × the wheel's radius, and it does:

| Slope | Up at 15 km/h | Up at 25 km/h | Down at 15 km/h | Down at 25 km/h |
|---|---|---|---|---|
| 10 % | lean 2°, 28 N·m, 7 A, drive 25 % | 3°, 31 N·m, 13 A, 40 % | brakes with 20 N·m, 4 A back into the battery | 18 N·m, 6 A back, pedals 6° back |
| 20 % | 4°, 51 N·m, 16 A, 30 % | 5°, 54 N·m, 25 A, 47 % | 43 N·m, 7 A back | 41 N·m, 12 A back, pedals 8° back |
| 30 % | 6°, 73 N·m, 26 A, 35 % | 9°, 76 N·m, 39 A, 53 % | 65 N·m, 8 A back | 63 N·m, 17 A back, pedals 12° back |
| 40 % | 8°, 94 N·m, 37 A, 41 % | 15°, 96 N·m, 55 A, 61 %, with warning 20 and beeps | 86 N·m, 9 A back | not tried |
| 50 % | all of the 10° that the arrow keys lean: 14 km/h, 112 N·m | with 15° the speed was not kept, and she fell | 104 N·m, 9 A back | not tried |
| 60 % | with 10° it slows, stops and rolls back. With 11° (Shift and the arrow keys) it gets up, with warning 20 and beeps | not tried | 121 N·m | not tried |
| 80 % and more | she fell where the slope began | not tried | 149 N·m, at 80 % | not tried |

- **What limits a climb here is the rider's lean first,** not the motor: its torque can never be more than the leaning weight balances.
- **The speed was held** at 15 km/h up and down as far as the lean was enough. The program keeps the pedals level to within about 3° of level, not along the slope: a bit forward up a slope, a bit back down it.
- **At 25 km/h** the pedals go back as well: that is 2.55's own tilt-back of a new wheel, from 24 km/h, and has nothing to do with the slope. Below that no slope up to 50 % brought a tilt-back or a warning.
- Braking put current back into the battery. The battery was full and nothing came of it here; whether the model's battery takes that as a real full one would, was not checked.

**Rides over the hills with 2.55** (the same rider, about 200 m at 70 and 90 m from the road, the lean kept within 10°):

| Speed asked for | Where | Speed | Pedals | Suspension used, of 88 mm | Longest in the air | |
|---|---|---|---|---|---|---|
| 15 km/h | hills without moguls | 12 to 20 | -2° to 3° | 21 to 23 mm | none | stays on |
| 25 km/h | hills without moguls | 20 to 31 | -15° to 3°, tilt-back | 20 to 25 | none | stays on |
| 10 km/h | with moguls | 7 to 13 | -2° to 3° | 15 to 34 | none | stays on |
| 15 km/h | with moguls | 13 to 22 | -4° to 5° | 0 to 68; 5 to 39 on the gentler line | 0.35 s | stays on |
| 20 km/h | with moguls | 16 to 28 | -5° to 16° | 0 to 86 | 0.43 s | stayed on, both times, with beeps. Asked for 18 she was thrown off once |
| 22 and 25 km/h | with moguls | up to 31 | -15° to 12° | all of it | 0.45 s | thrown off, after 140 and 125 m |

So a hill alone hardly moves the suspension, and the moguls use all of it from about 15 km/h on. Downhill the wheel gets faster than asked for, and that is where she comes off. The motor turned up to 100 % of its drive on the moguls at 20 km/h.

**Left out:** that a pedal can touch the ground on a steep slope, that a wheel standing across a slope wants to slip down it, and that wet or long grass is slippery. A rider or a wheel that has gone down lies where it stops; the slope does not pull a fallen rider on.

**Drawn.** One more sheet, made like the sand's, with corners every half metre near the wheel; at most about 26,000 corners and 52,000 triangles, made anew every 8 m in 3 to 6 ms in Node. The tufts stand on the hills too. The moguls' crests are painted drier and paler and their
hollows darker, so that a rider sees them coming. The camera goes up and down with the hills, not with the moguls, and stays above them.

**Checked:** `engine/test/hills.test.js` (no step at any edge, the slopes, the rows of moguls, the grass's hold and the motor's torque on a slope by sums worked by hand, plain slopes, the hills at 15 km/h, a fall on a hill),
`web/test/land.test.js` (drawn height against ridden height, a ride in the page's worker up into the hills and back). Looked at in Chrome on 2026-12-27 with 2.55: a live ride by day from the road into the hills, at 0.14 of real time on a busy computer, and at more
places, also at night, moments of a ride recorded from the worker. Not tried: other versions and riders.

### A crash
`engine/crash.js` (the wheel) and `engine/faller.js` (the rider), since 2026-12-27; `web/fallen.js` draws them. **This is a picture of a fall, our own model. It does not say
what a real wheel does, and nothing at all about what a fall does to a person. No crash was measured.** Before this, everything stopped dead when the wheel went over.

**When it starts** has not changed on the dirt road: pitch 45° either way, 80° to the side, or a landing that bends the knees right through. On the paved road, and on grass and sand, it now
starts at 43° to the side in place of 80°: just past the 40° at which KingSong's program cuts the motor at low speed. With 80° the pedal and the shell would already be
inside the road. The test rides give the wheel no crash, and there it still stops dead.

**The wheel** is one stiff body of 33 kg, free in all directions, with the tyre turning in it on its axle: Euler's equations of a turning body, with the tyre's own turning in them. The
motor pushes the tyre one way and the shell the other for as long as KingSong's program drives it. The road pushes on the tyre's lowest point and on 38 corners of the shell, the stand and the pedals,
each as a stiff spring with a damper, and friction rubs against the way each point slips. So it rolls on, skids, bounces, spins, or goes end over end. A pedal pushed from below folds up.
- **From the owner,** who has seen real wheels crash (his word on 2026-12-27, not a measurement): a wheel that shoots out from under its rider falls over very fast, sometimes spiralling to the right
  or left, sometimes tumbling; and on its own it rolls on a bit, but not far. The first form of this model was wrong in both: it ran on for up to 140 m, balanced on its tyre and stand.
- **From sources:** the shell's friction on the road is 0.45. Motorcycles that slid on asphalt slowed by 0.45 g on average in 15 crashes and 0.48 g in 14 tests [151].
  That a falling machine **digs in** when it strikes, and that what sticks out wears down as it slides, is also seen with motorcycles [150].
- **Made up, to do what the owner saw:** a pull to one side on a wheel that rolls with nobody on it. It grows with the time it rolls (400 rad/s² for each second), so the wheel leans, curves off that way and drops. Which side,
  and how strongly, looks like chance but is worked out from the wheel's place and speed, so the same fall goes the same way again. And a drag of 1.3 times the ground's push, besides the friction: the shell digs in and the tyre scrubs. That is about three times what the
  motorcycles' tests give; with their figure alone the wheel went much too far. It fades out below 1 m/s.
- **Also made up:** how much a hard strike digs in and turns the wheel over (up to 2 more on the friction) and how it wears off. **The flips come from this figure:** without it our wheel only skids along on its nose. And the
  tyre's friction (0.8), the corners (read off our own drawing), the stiffness and damping, what a corner loses as the wheel turns over it, how the
  shell's inertia is shared out, the hub's drag (0.5 N·m), and the small push (45 N·s) with which rider and wheel part.
- **Left out:** the suspension's movement, parts that break, the posts beside the road, and rider and wheel hitting one another. A wheel that stops on an edge is tipped to its side, and one still
  moving after 12 s is slowed more and more, so that a fall always ends.

**The rider** is a stiff rod with a weight that tips over and slides, with friction 0.6 (a paper on simulated pedestrian throws uses that figure [152]). Up to 12.6 km/h, a jog, she runs it out and stays up. That limit, how she runs, every bend of the
arms and legs, and that a body rolls about its long axis from about 22 km/h on are made up.

**What came out,** with the average male, KingSong's program left out and no motor. The way the wheel went over, how far it slid and how often it went end over end:

| Speed | Forwards | Backwards | To the side |
|---|---|---|---|
| 10 km/h | 1 m, no turn | 1 m, no turn | under 1 m, no turn |
| 30 km/h | 2 m, a third of a turn | 3 m, a third | 2 m, half a turn |
| 40 km/h | 3 m, half a turn to 1 turn | 4 m, a third | 3 m, about 1 turn |
| 50 km/h | 4 m, 1.5 to 2.5 turns | 7 m, none | 6 m, about 1 turn |
| 60 km/h | 6 m, 1.5 to 3.5 turns | 10 m, none | 9 m, 1.5 turns |

**With KingSong's program driving on** it goes up to twice as far: 8 to 11 m after falls forwards at 45 to 57 km/h, against 4 to 6 m for the same falls with the motor dead. The program goes on balancing for about half a second after the
rider is off, and at 50 km/h that alone is 7 m. In the first form of the model the same three falls gave 29 to 40 m with the motor and 15 to 27 m without: so the motor was a good part of it, but not all.
A small change in how a fall starts changes the number of turns and the way it lies. So do small changes to the made-up figures: do not read anything into one fall.

**What KingSong's program does in a crash** is its own: see [controller/reference.md](controller/reference.md#what-simulated-rides-showed). Its motion sensor is given the tumbling
shell's true turning and pull (cut off at the range it sets, ±500°/s and ±2 g) and its Hall sensors the tyre's true turning.

**In the page:** the fall plays in the wheel's time. The camera looks between wheel and rider from the side it had, moves off as they part, and stays with the wheel when that
goes on more than about 10 m without the rider. Readings keep showing the wheel's true speed over the ground, tilts and motor. When both lie or stand still, the orange bar says what happened, and "Reset"
stands the wheel up where it lies. The state has `crash` while the wheel is down: the axle's place, the shell's three axes, the tyre's angle, the pedals' folds, and the rider's place, tilt and limbs.

**Checked:** `engine/test/crash.test.js`, against sums by hand: the time to tip over sideways from rest, as a stiff pendulum on a round tyre; a slide with its friction and drag summed up; energy that never rises without
the motor, but for the counted push that tips a wheel standing on an edge; no flip at 5 km/h and at least half a turn at 50; a runaway after a fall backwards that is down within 1.2 s, off to one side, and to different sides in different falls; no more than 6 m at 30 km/h and 12 m at 60; rest on a side within 25 s from 35 starts between 0 and 60 km/h; the sensor in free fall and at rest; a rider at 5 km/h who stays up and one at 30 who slides about
speed² / (2 × friction × g). `engine/test/crashride.test.js`: four crashes with KingSong's program, each no longer than a quarter of a metre for each km/h. `web/test/crash.test.js`: the drawing, and a crash and a Reset in the page's worker.
**Looked at in Chrome** on 2026-12-27 with 2.55, driven by a script. With the wheel's present shape: a forward fall at speed and a Reset, and stills of falls forward, back and sideways without the program.
With the shorter runs, a fall forwards at 44 km/h from a lean with the Shift key: the wheel went 7.6 m and lay behind the rider, who slid 14 m.
With an earlier shape of it: a forward fall at 50 km/h, the average female thrown off by the 58 cm bump at 16 km/h, and a sideways fall at 3 km/h. The computer was busy, so they ran at 0.3 to 1.0 of real time. No errors.

## Recordings and the 3D view
Step 8 of the plan. `sim/web/` is a page that rides the simulator live:

    python3 tools/serve.py     # in the top folder of the repository
    # then open http://localhost:8000/

- **What it shows:** the wheel and a rider on a road, with readings, charts, and a camera to drag around. Our own small
  WebGL renderer, no library. The wheel is our own drawing made to look like the S16 Pro; see "The models" below.
- **Ride it yourself** is what the page starts with: it runs a controller program live, in a worker, with the motor, the
  battery, a battery pack on each line, the display, the wheel, a rider and the suspension. KingSong's programs are not in
  this repository. Served from the top folder of a copy that has fetched and decrypted them, the page lists the versions it
  finds in `firmware/controller/` (from `manifest-decrypted.csv`) at the controller program's box in the **Architecture**
  panel and gets the newest ready, 2.55 (see [Which version the page starts with](#which-version-the-page-starts-with)), parked and switched off (see [below](#parked-on-its-stand)). Otherwise it says that no controller program was found, opens that panel at that box and
  asks there for a controller file. It takes one as KingSong's update server gives it, or one already made readable by
  `tools/decrypt_controller.py`, and does not ask which: `sim/web/image.js` undoes the cipher in the browser
  ([encryption.md](controller/encryption.md)), checked against the Python tool's output for 2.55. The page's words do not
  mention the cipher. The program stays in the
  browser. **Serve it only to your own computer** (`tools/serve.py` listens on 127.0.0.1 only, and tells the browser to keep no
  copy of the files, so that a changed page is never mixed with old scripts): the server gives out the whole folder, KingSong's
  files included.
- **Recorded rides are set aside for now, and will come back.** It used to play three recorded rides of 2.55 and showed them
  when it found no firmware. The panel, the bar at the bottom and the playback are taken out. `sim/record.mjs`,
  `engine/recording.js`, their tests and the three files in `sim/web/rides/` stay; they were made with the test rides'
  rider. See [Future](#future).
- **Rider:** the **Rider** panel offers Average female, first, Average male, Custom and No rider, and shows what each makes of the
  wheel's values ([above](#wheel-and-rider)). The choice changes the ride, not only the picture: the wheel's
  values and the suspension's load are made for that rider.
  - **The rider can be changed during a ride,** with no new ride and no restart of the program, while the wheel goes slower than
    **4 km/h**, forwards or backwards (the owner's limit, 2026-12-26; `swap` in `web/worker.js`). The weights change from one moment to the next; the speed, the
    tilt and the lean stay as they are. That is **made up**: a real change of rider pushes the wheel about. KingSong's program is
    not told, and finds out as it would on a real wheel, from what the wheel does.
  - **The suspension moves to the new load by itself,** over its spring and damping, as it does when a rider steps on or off. It is not put there at once.
  - **At 4 km/h or faster nothing changes.** The panel says to slow down, and the list and the custom figures go back to the rider who is on the wheel.
  - **No rider,** chosen while the program balances the wheel: the rider is gone, and the wheel stays up, or rolls on, by the motor
    alone. No hand is needed. With the motor off it goes onto its stand. A rider chosen while the program balances an empty wheel is on it at once.
  - **On its stand, held up by a hand, or fallen:** nobody is on the wheel, so nothing moves. The new rider is the one who steps on when it is stood up.
  - **Checked** by `web/test/swap.test.js` with 2.55: from 80 kg to 180 kg and to 30 kg while rolling below 4 km/h, never tilted 6°, with no gap or restart;
    refused above 5 km/h; no rider and back at a standstill; on the stand, off and on; after a fall. Seen in Chrome the same day, also with an
    empty wheel rolling at 3 km/h that a rider steps onto. The other 19 versions were not tried.
  - **Custom** has a build, a height and a weight. Either centimetres or feet and inches may be typed, and either kilograms or
    pounds: the other follows. A value outside the limits is refused in words, and the last good one is kept. The browser
    remembers the custom rider's figures (not which rider was chosen: a visit starts with the average female).
    A change of the figures takes effect as any other choice of rider does. `web/custom.js` has the limits, the units and the memory.
  - **The figure** (`web/rider.js`) stands with its knees a little bent and its arms loose, in a helmet and dark glasses, feet flat on the
    pedals. There are two builds, female and male: hers has narrower shoulders, wider hips and a narrower waist. The build changes the
    picture only. Lengths go with the height; thicknesses with the square root of the weight for each metre of height; widths
    halfway between, and a waist grows faster than a chest. **All the proportions are made up, judged by eye.** Against
    sums over the shapes, the two averages take 71 and 86 litres for 74.9 and 85.5 kg, about what a body takes.
    The feet are a group of their own, so they stay on the pedals while the rest leans about them; before, the toes went
    through the pedals. With "No rider" no figure is drawn.
- **After a fall** both views show the wheel tumbling and then lying, and the main view the rider too: see [A crash](#a-crash). "Reset"
  or a new ride brings the wheel upright and the rider back. An old recording has no crash in it: there the picture (`lying` and `toppled` in `web/model.js`) still
  lays the wheel flat on the side it leaned to, with nobody on it.
- **The wheel alone:** the **Wheel** panel is a second, small view of the same ride without the rider, from nearer and
  lower, with its own camera to drag. It is a second copy of the renderer on its own canvas, drawn only while the panel is
  open. A switch to hide the rider in the main view would have been less code; a second view was chosen because the owner
  asked for an additional view, and it lets the spring be watched while the rider is watched in the main view.
- **Battery and display programs** can be chosen in the same panel, from the project's own lists. **Only the controller's
  program really runs.** The battery and the display are our models of battery program 2.19 and display program 1.13
  (above); choosing another only changes the name and version they report to the controller. The panel has a choice
  between an emulated one and "KingSong's program" for each; the second is switched off, because running those two programs
  themselves is not built yet.
- **Parked on its stand,** where a ride starts and where the lift switch puts it: see [Parked on its stand](#parked-on-its-stand).
- **Controls:** a held arrow key leans the rider further, up to 10° forward or back and 40° to the side. The lean forward or
  back stays when the key is let go (the owner's choice), the lean to the side dies away, and Space stands the rider upright
  at once and, held, brings the wheel to a stop. Every press leans the rider by at least 1°, however short: before, a press shorter than a frame did nothing.
  The figures are in `sim/web/keys.js`; the lean is counted from the vertical ([Wheel and rider](#wheel-and-rider)). (`sim/web/keys.js`, `test/keys.test.js`; made-up figures for the feel of the keys).
  Until 2026-12-26 the limit was 20°: two taps left about 12° to 15° behind, which the wheel could not hold with the
  default rider from a standstill. It dipped its pedals and fell (seen in Chrome, 2.55).
  A press with Cmd, Ctrl or Alt is a browser shortcut and no key of the ride. Every held key and button is let go when the window
  loses the keyboard, when the page goes out of sight, and at such a shortcut, because the browser does not tell of the release then
  (`sim/web/held.js`, `test/held.test.js`).
  The keys do nothing while the wheel is being made ready or stood up. The power
  button and the switch under the handle work while they are held; what happens then is the program's own doing. Switched off at a
  standstill, the rider steps off and it goes onto its stand. "Stand it up" puts a fallen wheel upright and still, with the rider straight, the motor without current and the suspension at rest, and switches the controller off and on again with a hand on the wheel until it balances: after a fall the program keeps the motor off, so a wheel only set upright fell again at once (`test/stand.test.js`). The restart is ours; what a rider does on a wheel after a fall was not looked into.
- **Display and lights:** the Display panel and the model show what the controller's live-status message asks for: the
  number on the 16 x 16 screen, the battery bar, and the light strips (red at the third alarm speed, red when braking,
  amber when turning). The rules are the ones read in the display program ([overview](display/overview.md)); the digits,
  the padlock and the riding and standing colours are our own, and music mode and the moving effects are left out. Which
  turning bit is the left side is not known; the first is drawn on the left. KingSong's product page calls the screen a
  "32 × 32 Ride Display" [54]; the display program we read keeps 16 x 16 dots ([reference](display/reference.md)). The two
  disagree and we have not found why: see [Not known](#not-known).
- **Headlight:** the controller's own doing. The page shows the brightness the program gives timer 4's fourth output
  ([reference](controller/reference.md#the-headlight)), with a pool of light on the road. A short press of the power button
  steps through on, half, off. The light sensor follows the time of day with two made-up levels, dark and bright, so in
  the automatic mode the light comes on at night.
- **Chart:** the last minute of the ride, from the same readings.
- **Sound:** off until the speaker in the page's bottom left corner is pressed; pressing it again turns it off. The same
  switch is at the Beeper's box in the Architecture panel, with a choice of speaker for the beeps (Chrome and Edge only; the
  browser lists other speakers only after it has been allowed a microphone: "List my speakers" asks, listens to nothing and
  lets the microphone go at once). The voice always uses the default speaker.
  Seen in Chrome: the switch in both places. Not tried: a second speaker. A beep for each time the beeper's pin goes high, and the browser's own
  voice for a voice message. Both are stand-ins: the beeper's pitch is not known, and the wheel's speech is not in
  KingSong's programs, so the voice says the message's number and what it is for. With the display firmware the number is the one [the voice chip's stand-in](#the-voice-chip) read off the
  display's pins; with the emulated display it is the one in the controller's message. There is one count of messages, so none is said twice.
- **Suspension:** the **Suspension** panel has the spring in pounds an inch, its preload in millimetres of spring, and
  the damping going in and coming out; it shows the spring as the wheel feels it, the sag in mm and percent, how far the
  wheel and the shock are pushed in, and how often it hit the stop. A bar shows where it is between fully out and the
  stop, with a mark where it rests (`gauge.js`). Under the list are the rows for the [dirt road](#the-dirt-road). It starts on KingSong's figures: see [Suspension](#suspension). The road, smooth, bumpy
  or rough, is chosen in the Scene panel, for the paved road. There it moves the picture only. In the picture the shell, the pedals and the rider ride up and down on it, and the spring at the back
  gets longer and shorter by the wheel's whole movement: the drawing has no linkage yet, so the drawn spring moves more
  than the model's shock does.
- **Time of day:** a slider for the sky and the light (`sky.js`): sunrise at 6, noon overhead, sunset at 18. It starts at this
  computer's own time and follows its clock until the slider is moved; **Follow the clock** goes back to that.
- **Performance:** the panel shows how fast the ride runs against the clock, frames a second and the computer's work
  for each 20 ms of the ride. Below 0.9 of real time the page says "slow motion" at the bottom. A slow ride shows the same
  things happening, only more slowly.
- **Work the page saves** (branch `web-performance`). The page's own work was looked at apart from the engine's:
  - *Measured in Node:* one 20 ms step of 2.55 took 10.7 ms, and the rest of the worker's loop next to nothing: the
    suspension's 20 small steps 0.4 µs, building and copying the state about 10 µs. The page's own arithmetic for one
    picture (poses, matrices, dots, lights, sky) took 35 to 65 µs against a WebGL that does nothing (12 to 21 µs after
    the change to the renderer below), out of the 16,700 µs a picture has at 60 a second. The computer was busy with
    other work, so the times are rough. So neither is what makes a ride slow: that is the engine's speed in the browser.
  - *The worker's loop:* behind the clock it ran three steps before it sent a state, so the picture moved a third as
    often as the ride was worked out; it now sends one for each step. Between turns it asked for a timer of 0 ms, which
    browsers stretch to 4 ms for a timer that keeps asking for itself: it now takes the next turn through a message
    channel (`pace.js`), after the page's waiting messages. That wait was at most 4 ms in each three steps, about 5 % of
    a ride at 0.7 of real time; **the gain was reasoned, not measured.** In Node the new loop keeps real time as the old did.
  - *The renderer:* a shape drawn many times running (the posts, their lamps, the display's dots) is handed to WebGL
    once, and a colour or glow that has not changed is not sent again. One picture with "25" on the display took 1532
    WebGL calls and takes 598, counted in Node against a stand-in for WebGL that also checked that the same things are
    drawn in the same places (`test/scene.test.js`). How much time that saves in a browser was not measured.
  - *The panels:* a cell, the Display panel's dots and its strips are written only when they change, and the rider's
    lean is sent to the worker only when it moves. Small, and not measured.
  - *The glass:* a button inside a panel no longer blurs what is behind it a second time: 14 blurred pieces over the
    moving view where there were 24. The panels looked the same by eye in Chrome. Now there is one blurred piece in all.
  - *In Chrome:* the changed page was run once with 2.55, through a browser tool, on a computer busy with other work.
    It rode at 0.67 of real time with 31 ms of work for each step, so the loop lost nothing to waiting; a lean from the
    keys reached the worker while it was behind; no errors. **The old and new loops were not compared in a browser**:
    the computer was too busy. In a second try the worker's thread got almost no processor time, at a low priority; the
    window may not have been in front.
  - *What limits the drawing* was measured later: the blur behind buttons and panels. See
    [What limits the drawing](#what-limits-the-drawing). Left alone: the screen's full sharpness, and up to 120 pictures a second.
- **Architecture:** a drawing of what the simulator is made of, lit where something passes: see
  [The Architecture panel](#the-architecture-panel).
- **Phone link** (in the Controls panel, off unless switched on): joins the wheel's Bluetooth line to a real radio on this
  computer, so that a phone app talks to the wheel in the page. It needs `sim/bluetooth/run.sh page` running, which prints the key to
  paste; the panel gives the steps. No phone has been tried with it: see
  [bluetooth-feasibility.md](bluetooth-feasibility.md#12-the-wheel-in-the-3d-page-behind-the-radio). With it off, the page opens no socket.
- **The models.** The wheel and the rider are two lists of parts (`wheel.js`, `rider.js`); the view, the pose and the
  saved file take either or both. Each part moves with one of six groups: the tyre's turning, the fork that stays on the
  axle, the shell that rides on the suspension, the spring stretched between those two, the rider's feet on the pedals, and the rest of the rider.
  - **The wheel is our own drawing, made to look like the S16 Pro.** It was drawn from the six product pictures on
    KingSong's page and the figures given there: a 16 x 3.0 tyre, 88 mm of travel, a linkage and a spring [54]. On 2026-12-27 it was
    brought closer to six drawings in KingSong's manual, which the owner supplied [160]. **Nothing was
    traced or copied, and no model, drawing or picture of KingSong's is in the repository.** The sizes were judged by eye
    against the tyre, so they are not the wheel's real sizes. KingSong's name and marks are left off. It is made of 67
    simple shapes, so it is a likeness, not a copy.
    - **From the manual's drawings, by eye:** the outline from the side (the boxes, caps that run on to a point at the back, a roof that slopes
      down to the rear; the top is now 38 cm above the axle at rest, 5 cm lower than we had it), a body about 22 cm wide, the slanted shock with its coil, preload ring
      and red rebound knob, a speaker behind each box, the lamps' rounded housings, the front handle, the trolley handle under the front of the roof,
      the power button between two charger sockets below it, the tyre's blocks, the stand, and pedals that fold up on the stand.
    - **The owner's word** (2026-12-27): the chargers and the power button are at the front, the lift switch at the back. The pictures do not show the switch plainly:
      its place at the rear edge of the roof, its size and its colour are guessed.
    - **The display is drawn larger than the real one on purpose** (the owner's wish, 2026-12-27), to be read while riding: 12 cm square, over 79 % of the roof's flat part. It is
      1.9 times as wide as we had it (6.4 cm, a size judged by eye from the product pictures; the real size was not measured), and its 16 × 16 dots stand 7 mm apart, not 3.5. From above it reads well. From the main view's
      starting place, 4.6 m off and only 13° above the road, it is seen nearly edge-on and the digits cannot be read; the camera has to be higher and nearer.
    - **Guessed:** all colours; how wide the parts inside are; which end of the shock is up; the rear mudguard, which here stays with the axle so that the
      shock clears it; the pedals (53 cm from tip to tip, about 47 in the drawing), left as they were because the riders' feet are placed on them; the
      tail light, which the drawings do not show plainly, so it is still from the product pictures. The USB port is left out.
    - **Drawn simpler than it is:** the shock's lower end stays with the axle. It shortens by about 6 cm over the 88 mm of travel (KingSong gives 51 mm), and
      the links beside it stretch with it, which real ones do not.
    - **The cost:** 67 drawing calls and 9,600 triangles for the wheel, 46 and 5,500 before. Small parts that belong together are one shape. In Chrome a ride with both
      views open was drawn 106 times a second (2026-12-27, one 3 s count).
  - **It is kept as a model file,** `sim/web/models/s16-pro.gltf`, which the page loads with our own small reader in
    `gltf.js`. `node sim/web/models/build.mjs` writes the file from `wheel.js`; change the drawing there and run it again.
    A test fails if the file and the drawing differ. The reader reads what our writer writes and no more.
  - **The rider** is built in code for a height and a weight; the scaling is made up.
  - "Save both as a glTF file" in the About panel writes the wheel and the rider on it for other 3D programs.
    The format is written from memory of the standard, and **no file of ours was opened in another program.**
- **The look** follows a page the project's owner liked, [40] in [sources.md](sources.md#related-projects): a dusk sky,
  glass buttons and floating panels. Only its style sheet was looked at; no code or pictures were copied.
- **The camera** starts a quarter of the way round from straight behind the wheel (0.45 rad; it was 0.9 until 2026-12-26, the owner's choice).
  The Wheel panel has buttons for the front, top, rear and side views, and "3D" for the slanted view it opens with; a view turned by hand counts as 3D.
- **A dragged panel stops at the window's bottom edge** as it does at the sides, and keeps its size (the owner's wish, 2026-12-27). Before, it could
  be dragged down until only its heading was left, and shrank on the way. **The Display panel is open from the start,** in the bottom right corner,
  as far from the edges as the speaker is in the bottom left; the notices' strip ends to the left of it. Seen in Chrome: it opens there, and
  a drag far down stops with the whole panel in the window.
- **Shift with the lean and steer keys** goes much further and faster (the owner's wish, 2026-12-27, to try crashes from a rider's mistake):
  up to 35° forward or back and 75° to the side, at twice the speed, and 3° for a single press. Without Shift the limits stay 10° and 40°;
  a lean left past them stays until the other key or Space takes it back. All made up (`sim/web/keys.js`, `test/keys.test.js`). Not tried in a browser.
- **The third button's words follow the wheel** (the owner's wish, 2026-12-27; `sim/web/corner.js`): "Stand it up" on the stand or on the way
  there; "Park" while the program balances the wheel, greyed above 3 km/h; "Reset" after a fall, when the simulated chip has stopped, or when the wheel is off with nothing
  holding it. Park does what a rider does by hand: it brakes to a standstill with the lift switch held, the program stops the motor,
  the rider steps off and the wheel goes onto its stand; then the switch is let go. It gives up after 8 s. Space is unchanged: it never parks.
  The fall messages say "Reset" too. Tests: `sim/web/test/corner.test.js`,
  and the Park ride in `sim/web/test/pause.test.js`. Not seen in a browser.
- **The wheel's buttons are also in the bottom left corner,** beside the speaker: Power, Lift switch and Stand it up (the owner's wish,
  2026-12-26). They are the same buttons as in the Controls panel. The page's messages name the button, not a key: "Hold the power button", not "Hold P".
- **Out of sight, the ride waits** (the owner's choice, 2026-12-26): when the page's tab is hidden the worker stops stepping, and goes on from
  where it was when the page is seen again (`test/pause.test.js`). A phone linked to the page hears nothing meanwhile, and panels
  popped out into their own windows stand still too. Not tried in a browser yet, only in Node.
- **The page opens with every panel closed** (the owner's choice, 2026-12-26): only the row of buttons, the sound button and the
  message at the top show. Controls, Readings and Display used to be open. The keys are listed in the Controls panel.
- **How it is checked:** `sim/web/test/` checks the matrices, the shapes (every face looks outward; volumes against sums
  worked by hand), the poses, the spring's ends, the rider's height, how a fallen wheel lies and that nobody is on it, the glTF file written and read back, the model file
  against the drawing, the display's picture and lights, the sky, the rate meter, the suspension's bar, the lists of
  programs, the renderer's calls (against a stand-in for WebGL) and the helpers of `pace.js` without a browser. On
  2026-12-26 the page with the new models was looked at in Chrome with 2.55: the wheel
  in the Wheel panel from four sides and in the main view, both riders riding, the bar moving over the bumps, and the
  page with no firmware in reach, with no errors in the console. After the faster engine and the page's saved work were merged in, it was looked at
  again the same way: both views drawn by the renderer that hands a shape over once, both riders riding, the bar moving,
  no errors. Looked at again on 2026-12-26 with 2.54: all four choices of rider, a forward fall with the default and the average
  man and a sideways fall with no rider, and "Stand it up" after the default man's fall; no errors. The first look showed the
  fallen wheel propped on its pedal in the air, so the pedal under it is now folded. The riders drawn anew were looked at in Chrome the same day with 2.55: both
  averages from several sides, one leaning 17° forward and one 17° back, both builds at the four corners of the limits, and in the page itself rides with both averages, a custom
  man of 210 cm and 110 kg, a custom woman of 145 cm and 48 kg, and no rider; typing 6 ft 1 in and 195 lb gave 185.4 cm and 88.5 kg, 20 lb was refused, and the
  figures were there again after loading the page anew. No limb was detached and no foot went through a pedal; the first look showed the arms standing off the shoulders, since corrected.
  Saving the glTF file from the page was not tried. **How good the likeness is, is for the owner to judge.**
  Earlier, before these changes, the live mode was run in Chrome with 2.55: riding about 25 s after the file was chosen, the arrow keys leaned
  the rider and the wheel sped up, with no errors. **It ran in slow motion, at 0.2 to 0.4 of real speed;** the page now says so
  when it cannot keep up. A plain loop took 4.2 times as long in a worker of that Chrome window as in Node on the same
  computer, so the browser, not the page, was slow. The window was driven by a browser tool and may not have been in front;
  a window in front is faster: see [In a Chrome window](#in-a-chrome-window). It was not tried in Firefox or Safari, or on a phone.

**Broken on purpose.** The motor, drive, wheel, rider, recording and 3D-model code, and the faster interrupt bookkeeping, were
broken in 43 places. Tests caught 37. Four of the six misses showed gaps: the ground under a wheel falling sideways, looking up a
recording's exact row, where a part sits in the exported 3D file, and the battery-current sensor. A test was added for each and
now catches it. One miss made no difference to any result. One is a guard in the 3D file's padding that no shape reaches.

### The Architecture panel
The **Architecture** button opens a drawing of the simulator as the page runs it: 42 boxes and 32 lines
(`sim/web/architecture.js`). It is there so that nobody takes a model for the real thing.

**The display is drawn as the ride has it.** The page starts with "Display firmware" at the display's box, on the newest
display file this copy holds (the owner's choice); without one it starts with "Emulated display 1.13". With the emulated display the
drawing is as described below. With the display firmware it changes from the next new ride: 56 boxes and 38 lines, with a
second chip drawn beside the first. See [With KingSong's display program](#with-kingsongs-display-program).

**Two layouts of the same drawing** (`sim/web/layouts.js`). The button **Layout: new** in the panel's heading goes over to the other one at once, and its
name changes to **Layout: old**; open cards and the ride go on. The browser remembers the last one looked at. `START` in that file says which comes first: the new one.

| Layout | Where things lie | Lines that cross, with the emulated display / the display firmware |
|---|---|---|
| New (2026-12-27) | The inputs along the top, the outputs along the bottom, the chips in the middle, the other parts at the sides | 4 / 5 |
| Old | As it was, with the places beside each part in `architecture.js`. For the second battery the Charger box went lower | 26 / 27 |

The lines are about as long in all as before (3 to 4 % longer). What a part is, how it is joined and what lights it is written once, for both.

**Nothing moves when the display is changed.** In each layout a part has one place and the view one size, whichever display is chosen. The emulated display stands where the
display firmware's box is, and "Screen and lights" stays; the second chip comes into room kept for it. For this the old layout was changed in one thing: with the
emulated display, that box and its screen are now at the left, and the picture is as wide as with the display firmware. Tests: `test/architecture.test.js`, each layout in both ways.
Seen in Chrome at 1239 x 755: no box moved by a point when the display was changed, in either layout.

**The firmware choices are on the drawing,** at the part each one changes. There is no Firmware panel any more. A box
that carries a choice has a button marked ▾ with what the ride has now. The button, or a click on the box, opens a card beside
the box with the choice: the lists of programs are written out, so a second click picks one.

| Box | Shows | Choice |
|---|---|---|
| KingSong's own controller program | The version riding, such as "2.55 (KS-S16Pt)" | The version, from the files found; or a controller file chosen by hand, which starts a ride at once and then is an entry of the same list, "your file": every new ride has it until another is chosen (`sim/web/programs.js`) |
| The emulated display, or KingSong's display program when that rides | "emulated, as 1.13", or the program's version | The emulated display or KingSong's program; what the emulated display reports as; for KingSong's program, which file |
| Each battery pack | "emulated, as 2.19", or the battery program's version | The emulated packs or KingSong's battery program, for both; what the emulated ones report as; for KingSong's program, which file. See [In the page](#in-the-page) |
| Each of the two batteries | "level 60 %" or "not fitted" | Taken out or put back, with its pack; and the level of both. Work at once |
| The charger, the beeper | "not plugged in", "sound off" | The charger, the page's sound. They work at once |
| The microphone, only with KingSong's display program | "a fixed level", "a test tone", "a test sweep" or "yours: listening" | [The sound the display hears](#the-microphone), and the wheel's music light. Works at once, in the ride that is running |

A program or a model chosen here takes effect at once: a new ride starts with it, the box shows the new choice, and the
drawing changes to the matching view. The **Start a new ride** button in the card starts the same choices again. If the page finds no controller
file, the Architecture panel opens with the controller program's box chosen, the box says "no file yet: click here",
and the file chooser is in its card. "Start a new ride" with no program to start says the same again. A file that is not a
controller program is refused at that box and, for ten seconds, in the bar at the bottom; the ride that runs goes on, and its own words
come back in the bar afterwards (`sim/web/banner.js`).

The selects are the Firmware panel's own, moved with their ids; the code that reads them is unchanged. Which box
carries which choice, and what a box says, is in `sim/web/choices.js` (tests: `test/choices.test.js`). **To put
another control on a box** that already has a choice, add it inside that box's `<div class="choice" data-choice="…">`
in `index.html`. For a box with no choice yet: give the part `choice: '<name>'` and `line: <which line of the box shows
it>` in `architecture.js`; add a `.choice` div with that name and a `<span id="note-<name>">`; add the name to
`CHOICES` in `choices.js`; and, if the box should show the choice as text, a case in `label()` and in `picks()` in `app.js`.

Seen in Chrome with 2.55 and display 1.13 (2026-12-26): each box's choice opened; choosing KingSong's display program
and controller 2.54 gave the two notes, and after "Start a new ride" the notes went, the drawing changed to the view
with the display's chip, the choice stayed open at the display program's box, and the controller's box read 2.54. With
the page served without the firmware folders, the panel opened at the controller's box with the file chooser. With
the panel in a window of its own, the display's choice and "Start a new ride" worked the same. Not tried: choosing a
file with the browser's own chooser, which needs a person. On 2026-12-26 a script put files into the page's file field instead: 2.54 by hand stayed
through a change of the packs, of the display and "Start a new ride", with and without a list; a file of zeros was
refused in both places.

**Using it.** The drawing fills the panel and keeps its size whatever is clicked. Scroll over it, or press + and −, to come
nearer or go back; drag to move it once it is nearer; **Whole** shows all of it. Pointing at a box or a line says its name and numbers in the panel's
heading. A click opens a card beside it with what it is, its numbers and its choice; a second click on the box, the card's × or Esc
closes it. With the keyboard, Tab goes through the ▾ buttons and then the boxes, and Enter opens the card. Space does not: it
belongs to the ride. The lines cannot be reached with the keyboard. Which part of the drawing is in sight and where a card goes is in `sim/web/viewport.js`
(tests: `test/viewport.test.js`).

**The cards stand by themselves** (`sim/web/cards.js`; tests: `test/cards.test.js`):

- Any number can be open. A new one goes beside its box, clear of the others while there is room; the one touched last lies on top.
- A card can be dragged by its heading. It stays where it is when the drawing is zoomed or moved, and stays open and live when the panel is closed.
- Its ↗ opens it in a window of its own, live as in the page. A click on its box then brings that window to the front. ↙ puts it
  back in the page; × or closing the window closes the card. These windows are not offered again after a reload, unlike the panels'.
- Boxes that carry the same choice share one card, because the choice's controls exist once: the two battery packs, and the
  emulated display and the display firmware. The card turns to the box that was clicked last.
- With the panel in its own window, a card opens there, beside its box. If that window is closed, its open cards go into the page.

**A fault, mended (2026-12-27): an empty card.** A click on a box opened its card at once, but the title, the words and the
card's place were written only with the next picture of the page. A browser draws no pictures for a page that is wholly covered
or out of sight, as the page can be behind the panel's own window. A box with a choice then still showed its controls; an input
such as the rider's lean or the light sensor has none, so its card was empty, or had the words of the card before. A card is now
filled as it opens. Repeated in Chrome by holding back the page's pictures, not by covering the window. The ride itself still
waits while the page is out of sight, so the numbers stand still then. The number fields in the Rider panel also no longer ask
the browser for its list of old entries, which can come up with nothing in it; that list was not seen here.

#### What is in the chips' memory
Each emulated chip has a **Flash** box and a **RAM** box, the controller's always and the display's while the display firmware runs. Each opens a card of its own, so
the two can be open side by side. Flash is what a chip keeps with the power off, RAM what the program works with while it is on. The Flash box lights when the program
writes to flash, and the controller's also when the page sets the odometer. The RAM box never lights: the program writes to RAM all the time and nothing counts that; the map shows what changes.

| Card | Shown | How it is known |
|---|---|---|
| Flash | One square for each page of 2 KB, filled as far as it is used; an edge lights when the page is written | Read from the emulated chip |
| Flash | The parts of flash: bootloader, firmware, time switched on, saved values, both copies of the settings, update mark, odometer, free room | Places: [controller](controller/reference.md#where-the-settings-are-kept) and [display](display/reference.md#layout) reference. What is in each now (the copies agree, the last odometer record, a mark): read from the chip |
| Flash | Writes of 2 bytes, erases of a page, and when the last was, in this ride | Counted when the flash controller has finished each one. An odometer set by the page is marked "by this page" |
| RAM | One square for every 256 bytes: still 0, in use, or changed since the last look. With the power off, what it held last, and a note that a real chip loses it | Read from the chip |
| RAM | How many bytes get starting values or zeros, and where the main stack starts | Read from the program's file |
| RAM | How deep the main stack has been | The deepest place that is no longer 0, so the least it can have been |
| RAM | Odometer, trip and time switched on, with their addresses | Read from RAM, only for the 20 known programs |
| RAM, controller | The settings of the Wheel settings panel by name, and where the block and the headlight's mode lie | `sim/web/store.js`, for the 20 known programs; three names only from 2.54 |
| Flash, controller | That the program saves a changed setting, that the panel reads this copy while the wheel is off, and that the odometer set there is written by the page | `sim/web/store.js`, `odometer.js` |
| Flash, controller | The chip that this browser keeps | `sim/web/chips.js`: its flash after a new wheel's first power-on. A ride works on a copy |
| Flash, controller | The external flash, the display and the packs | From the docs, not from the ride |

How much memory the wheel's chips have is not known. The programs use addresses in the first 256 KB of flash, so the map shows that much; the emulated chips
have more, which stays empty. Every page has its own square, so the map has no zoom: in a window of its own the squares grow with it.

**How:** `sim/web/memory.js` looks, in the worker, and `memoryview.js` draws. Twice a second of the wheel's time, only while such a card is open; a look took
0.07 ms (2.55, in Node). Nothing in `sim/engine/` was changed: the counts are taken where the flash controller hands its finished work to the memory. Tests:
`test/memory.test.js` (the parts make up 256 KB and lie at the docs' addresses; a changed setting is 136 writes and one erase on each copy; an odometer set by
the page marks its pages; what each card holds). Seen in Chrome with 2.55 and display 1.13: all four cards, the controller's two side by side, and a change of the ride mode.

**Kinds of box,** told apart by colour and by outline, with a key under the drawing:

| Kind | Looks like | Which |
|---|---|---|
| KingSong's own program, run as it is | Orange, filled, thick outline | The controller program, with its version. The only one, unless KingSong's display program is chosen, or "Battery firmware" for the packs: then those too |
| An emulated part, or a model of our own | Blue, thin outline | The processor core; the parts of the emulated STM32F103 (serial lines 1, 3 and 4, SPI buses 1 and 3, timers 1, 3 and 5, the two converters, the two transfer controllers, the pins, flash, RAM, the watchdog, the clocks); the emulated ICM-42688-P motion sensor; the emulated external flash; the emulated display and battery packs; a stand-in for the voice chip; and our own models: the motor, the battery, the wheel and rider, the suspension; the screen and light strips as the page draws them; the power hold, the beeper and the headlight as the page follows them |
| An input: yours, made up or fixed | Violet, rounded like a pill | The rider's lean (the keys), the power button, the lift switch, the charger (yours to plug in; made up), the light sensor (from the time of day in the Scene panel; its two levels, dark and bright, are made up), and the converter inputs with nothing behind them (the temperatures and two of unknown use at half of the range, the reference at 1.2 V); with KingSong's display program also the microphone (fixed, made up, or yours) |
| Real, outside the simulator | Green, long dashes, rounded | The phone app and this computer's own Bluetooth radio, only while the **Phone link** in the Controls panel is on ([bluetooth-feasibility.md](bluetooth-feasibility.md#12-the-wheel-in-the-3d-page-behind-the-radio)) |
| Not modelled, or not connected | Grey, dashed | The Bluetooth module on serial line 1, unless the **Phone link** is on, and timers 4 and 8 with the other plain registers |

**The Wheel settings panel is not drawn:** it is no part of a wheel (the owner's choice, 2026-12-27; before, it had a box and three lines). What it does is
said in the cards of the parts it uses (`sim/web/store.js`, `odometer.js`, `worker.js`):

| Card | Says | Count |
|---|---|---|
| Serial line 1 | Every change but the odometer arrives here as a command, on pin B7. The box lights | `settingsSent` |
| RAM | While the wheel is on, all that the panel shows is read here: the settings, by name, and the counters. A change is put here first, then saved in flash | `settingsRead` |
| Flash | While the wheel is off, the settings, the odometer and the time in all are read here. An odometer set in the panel is written here by the page; the box lights then | `settingsFlashRead`, `odometerSet` |

Flash does not keep the headlight's mode and flashing, so they are not known while the wheel is off. For a file that is not one of the 20 known, nothing is read.
The Readings panel also reads RAM, for its dials. Test: `sim/web/test/worker-settings.test.js`.

**What the names say.** "Emulated" and a part number means that the part's registers or signals are followed, from its maker's
document. It does not mean that the wheel has that part:

| Name in the drawing | What is known of the wheel |
|---|---|
| STM32F103, "likely, or a GD32F30x", "emulated here" (controller) | Likely this, or a GD32F30x |
| STM32F103, "likely, or one like it; emulated here" (display) | Likely this, or a compatible chip |
| Emulated ICM-42688-P | The motion sensor is likely this or one of the MPU-6000/6500 kind; which is not known |
| Emulated TM1629A | Likely, from the signals; the chips' marking is not known |
| Emulated WS2812B-style | The signals are like a WS2812B's; the LED type is not known |
| Emulated display, emulated battery pack | Not a chip: they answer as display program 1.13 and battery program 2.19 do |

What we made ourselves is not called emulated: "our physics" (motor, wheel and rider, suspension) and "made-up model" (battery).

**A chip is drawn as a package:** an outline with pins on its edges, a dot at pin 1, the part's number as a marking with "likely"
under it, and a dim die behind. The die is our own drawing, of no chip in particular; there is no photo. Each part inside lies near
the pins it uses.
- **The named pins are from the docs:** [the controller's](controller/reference.md#board-wiring) and [the display's](display/reference.md#chip-wiring).
  Each stands where its line leaves the chip. A test compares them with those pages.
- **The pins without a name, their number and their order are made up.** The package of the wheel's chips is not known.
- Two lines leave a chip without a pin of their own: the look into the memory, which is no wire, and the listening display,
  which hears the controller's pin PB5. That PB5 carries the data out is from general knowledge of the STM32F103.
- Of the five fixed converter inputs, PB0 and PC3 are named at the line. The third is PC1, named at the charger's port; the other two are inside the chip.

**Numbers on the drawing,** written up to four times a second: volts and amps on each battery's box and where the two meet, the amps on the line from there to the motor,
torque on the line from motor to wheel, speed and lean on the wheel's box, the lean on the rider's line, the charger's amps into each battery,
the headlight's brightness, bytes a second on serial lines 1, 3 and 4 (each way by itself, with an arrow) and on the SPI
buses to the motion sensor and the display, and "high" or "low" for the power button (PC13), the lift switch (PA11), the power hold (PA12) and the charger's port (PB12, PC1).

**Light runs the way things pass.** A line that is lit has dashes moving along it. A line with an arrowhead at each end has two
rows of dashes, and each lights by itself with its own arrowhead: the pack's answer apart from the program's question, current from the battery apart from current given back.
The two rows of an SPI bus always light together, as each byte out brings one back. The dashes run faster for more: with the
logarithm of the count a second, or of the size of a current, a torque or a speed. Something that is only on or off runs at one slow pace. The paces
are picked for the eye and are not the speed of anything. With "reduce motion" set in the system the dashes stand still.

**An arrowhead shows which way things pass:** it lies at the end that receives. A line with one at each end passes something
each way: serial lines 3 and 4, serial line 1 while the phone link is on (otherwise nothing answers there), the SPI buses to the motion sensor, the display and the external flash, the charger's port (B12 in, C1 out), the
current from each battery to where they meet, and on to the motor (braking gives it back), and the motor and the wheel (torque out, speed back). All others
go one way. Each arrowhead lights with its
own way. Each link in `architecture.js` says it with `flow: 'one'` (from its first box to its second) or `flow: 'both'`.

**The lines** are named for what they are: serial lines 1, 3 and 4; SPI bus 1 with its select pin A4, SPI bus 3 with D2
for the display and A15 for the external flash; PWM to the motor; the Hall signals back; the phase currents, the battery's
voltage and current, the charger's current, the light level and the five fixed levels into the converters; the pins of the button (C13), the
lift switch (A11), the power hold (A12), the charger's port (B12 in, C1 out), the beeper (B8) and the headlight (B9); and, between our own models, the current,
the torque, what the motion sensor feels, the lean, the wheel's place on the road, the charger's current into the
two batteries, and what each pack reports of its own battery. The card
says of each box what it leaves out, in the words of this page: for one, that the two packs only report what the batteries have,
and protect nothing.

**What lights a line or a box is counted in the running simulator,** not scripted. The worker puts counters on the
board it rides (`sim/web/counters.js`):

| Counted | How |
|---|---|
| Bytes on each serial line, each way | In front of the line's `sent` and `feed`. "From the far end" is counted when the pack puts its answer on the line, not as each byte arrives |
| Requests a pack answered, and the last one's command | In front of the pack's `receive` |
| Bytes, reads, writes and erases of the external flash | Counted by its model, read at each sample |
| Bytes on SPI bus 1; bytes on SPI bus 3 while the display is selected; messages the display took, and the last one's kind | In front of each bus's `exchange` and the display's `select` |
| Measurements by the converters, by input | In front of each converter's `input` |
| Changes of the Hall pins; writes to flash | In front of the board's `hall` and the flash controller's `program` |
| Instructions run, interrupt handlers started (timer 1, converter, timer 5, transfers), times the watchdog was served | Counts the engine keeps anyway, read at each sample |
| Motor outputs on, torque, current, voltage, speed, lean, the levels of pins C13, A11 and A12, the headlight's brightness, the light level | Read at each sample |
| Each battery: in the wheel or not, its volts, its current and level, its main lead's current, the charger's current into it | Read at each sample from the supply |
| Whether the charger is plugged in, its current, and whether the program has stopped it (pin C1) | Read at each sample |
| Whether the motion sensor's readings or the suspension changed | Compared with the sample before |
| Beeps, and changes of the lean from the keys | By the worker itself |

A counter only adds one and passes the call on, and nothing in `sim/engine/` knows of them. While the panel is open the
worker posts the totals after every fifth step: ten samples in a second of the wheel's time. With the panel closed it
posts none. The page (`sim/web/activity.js`) lights a line when its count has grown since the sample before, keeps it
lit for 0.15 s, so that a steady flow does not flicker, and then lets it fade to 1/e in each 0.4 s. A level, such as a
held button or the motor outputs, lights for as long as it is on; current, torque and speed count as on above 0.05 A,
0.05 N·m and 0.05 km/h. Pointing at a box or a line shows its numbers, and a click its description too: so
many a second of the wheel's time over the last second, or the level now. The boxes and lines are SVG (`sim/web/drawing.js`),
written only when a light changes by a tenth or a number changes. The moving light is on a canvas over them, drawn 30 times a second. Nothing is drawn while the panel is closed.

#### The two batteries in the drawing
The owner's wish (2026-12-27): two batteries, as there are two packs, and a ride on one. The model is [The wheel's two batteries](#the-wheels-two-batteries).

- **Each battery has a box and three lines:** to its own pack (what that reports), to the box "Supply: where both meet", and from the charger. Each lights by that battery's own
  current, so with unequal batteries one can be seen feeding the other. From the supply go the line to the motor, with the current of both, and the one to the converters. That the two meet there is made up, and its card says so.
- **A battery is taken out, or put back, at its box:** at once, also while riding, and a new ride keeps it so. It and its pack are then drawn grey and dashed, "not fitted", in the same places, and their lines are
  dark. The last one cannot be taken out: its button is off, and the card says why.
- **The card** says what the program does with one battery, from the [controller's page](controller/reference.md#riding-on-one-battery). A test holds its figures against that page.
- **The serial line of a pack that was put back stays dark:** 2.55 has stopped asking it, if it was out for half a minute.
- **The Readings and Charger panels show the two as one:** the current of both, and the level and the voltage of what is fitted.

Tests: `test/architecture.test.js`, `choices.test.js`, `counters.test.js`, `batteries.test.js`. Seen in Chrome at 1239 x 755 with 2.55 and display 1.13: both layouts; a ride with 7.3 A from each, then
line 3's battery taken out at some 30 km/h, all of the current through the other, warning 27 in the Readings panel, the battery put back, the other one taken out, and a new ride that started without it. No box moved. Also a charge at 60 % with one battery out: 5 A into the other.

#### The voice chip
The owner asked for it to be wired in, with a card (2026-12-27). Until then its box said "not modelled".

**The stand-in** (`sim/engine/voicechip.js`) listens on pins A0 and A1 of the display's chip and works out the number from the lengths of the pulses:
three times number x 2 ms on A0 while A1 is high ([how the program sends them](display/reference.md#voice-messages)). It keeps the last number and a count.
- **Made up:** that a number counts when A1 falls; that all three pulses must say the same number; and that each may be off by half a millisecond.
  A train that does not fit is counted apart, as unclear; none came in the runs.
- **Not known:** which part the wheel has, and what it says. It plays nothing here.

**In the drawing** its box is there with either display, in the same place, and shows the last number. With the display firmware its line comes from pins A0
and A1 and lights with the pulses. With the emulated display, which has no pins, the line comes from that box and the number from the controller's message (our choice, so that
the numbers can be seen either way). The card says how a number gets there, the last one, how many in this ride, and the numbers whose use is known (`NUMBERS` in `sim/web/sound.js`;
a test holds them against [troubleshooting.md](troubleshooting.md#sounds)).

**Checked:** `sim/engine/test/voicechip.test.js`: with controller 2.55 and display 1.13, switched on and the power button pressed three times, the controller's messages held 1, 23, 23 and 24, and the
stand-in read the same four, none missed; all 11 display versions send 6, 11 and 24 so that it reads them. `test/counters.test.js`: with the display's own chip the controller's
message alone counts nothing. Seen in Chrome at 1239 x 704, both displays and both layouts, on a busy computer: the same four numbers, each given to the browser's voice once
(the sound itself was not listened to). Not tried there: the speed alarm (11) and the charger (6, 8).

#### With KingSong's display program
When a ride runs [the display's own program](#the-display-on-its-own-chip), the box "Display: emulated" and its line
to the page's picture are not drawn. In their place:

| Box | Kind |
|---|---|
| KingSong's display program, with its file's name | KingSong's own program, run as it is |
| The display's chip, as a frame, an emulated STM32F103: the emulated processor a second time; SPI bus 2 as a slave; ports A and B; timers 1 and 3 for the strips; the converter and timer 2 for the microphone; the transfer controller; timer 6, flash and clocks | Emulated |
| The screen's four LED drivers (emulated TM1629A); the four light strips (emulated, WS2812B-style); the screen and lights as the page draws them | Emulated, or our own |
| The small emulated display, which here only listens on the wire, for the words under the page's picture. It answers nothing | Emulated |
| The microphone: a fixed level, or what was chosen on this box: a test tone, a test sweep, or "yours: listening" while the computer's microphone is used | An input |

The lines: SPI bus 3 from the controller's chip to SPI bus 2 of the display's; the same bytes to the listening model, and
its words to the page; pins A0 and A1 to the voice chip; twelve pins to the LED drivers; four timer outputs to the strips; the dots and the colours to the
page; the microphone's input. A test demands that every part of the engine's display chip (`displaychip.js`) is drawn,
under its name there, and only in this picture.

Counted for these, in the same way, and all 0 in a ride with the emulated display:

| Counted | How |
|---|---|
| Instructions of the display program; its handlers started (transfers, timer 2, timer 6); rounds of colours the strips took | Counts the engine keeps anyway, read at each sample |
| Changes of the twelve pins to the LED drivers | In front of the screen's `pin` |
| Changes of pins A0 and A1, and the voice messages read off them | In front of the voice chip's `data` and `enable`, and its `played` |
| Measurements of the microphone's input | In front of the display chip's converter `input` |
| Whether the display program holds its supply pin high | Read at each sample |
| Bytes on SPI bus 3 while the display is selected; the controller's messages and the last one's kind | As before, through the model that listens: its `select` tells when the display is selected |

Seen with controller 2.55 and display 1.13 in the page's worker, run in Node (`sim/web/test/worker.test.js`), standing
still: 32 million display instructions a second, 2,000 timer 6 and 9,997 timer 2 interrupts, 1,356 strip rounds and 42,328
microphone readings a second, the supply pin high, and on the controller's side the same 1,050 bytes and 5 messages a
second on the wire as with the emulated display.

**Seen with 2.55** (run in the simulator, in Node and in Chrome): standing still, the lines to both packs, both SPI
buses, the PWM, the phase currents and the other converter inputs are lit, and the Hall, torque, current and lean lines
are dark. Rolling lights the Hall, torque, current and motion lines, and now and then the external flash's. Serial line 1
blinks: the program sends about 6 bytes a second to a Bluetooth module that is not there. The lift switch and the power
button light their pins while held; a short press lights the headlight. The numbers: 36 million instructions, 16,000
timer 1 interrupts, 2,000 beats, 30,000 bytes on the motion sensor's bus, 1,050 on the display's with 5 messages, 2.5
requests to each pack, and 7 servings of the watchdog, each in a second.

**What it costs.** With the counters on, the 20 s benchmark ride of 2.55 ended in the same place to the last digit, and
took the same processor time within what the runs differ by among themselves: 4.25 to 4.88 s with counters against 4.30
to 6.37 s without, seven runs of each, taken in turn on a busy computer. The busiest counter sees about 320,000
converter measurements a second. Engine files were not changed. In Chrome the worker's time for a 20 ms step read 22.7
to 23.8 ms with the counters and 22.1 to 23.4 ms without, panel closed, and the page drew 120 pictures a second with the
panel open and closed; the computer was busy, and the ride ran at 0.74 to 0.86 of real time in both.

**How it is checked.** `sim/web/test/architecture.test.js`: every box names files of the simulator that exist; every
box inside the chip is a part of the engine's chip under that name, and every part of the engine's chip is drawn; every
signal the drawing names is one the counters count; the packs are drawn on the lines the worker plugs them into; lines
bend only at right angles, end on their boxes and cross no other box; names fit their boxes. The arrows are checked against what
each count or level counts, the pins that the engine drives and those it reads, whether something answers on each bus, and, between our own
models, a motor, a battery and a load moved by hand; turning any one arrow round, or giving it a second head, fails a test (each was tried). `counters.test.js` uses
each part of a real board by hand and checks each count. `activity.test.js` checks the light and the rates against
values worked by hand. `worker.test.js` runs the page's worker whole with 2.55, in a thread: no samples while the panel
is closed, a sample every 0.1 s when asked, the rates above, nothing heard on the phone's line, and Hall changes once
the rider leans. It needs the controller files. How the panel looks was judged by eye in Chrome at one window size
(1339 x 783) with 2.55: the drawing, the key, pointing and clicking, the keys for lean, lift and power, and no errors
from the page in the console. The arrowheads and the new names were looked at there too, with 2.54 (1339 x 732), in both ways the
display is drawn. In a window of its own the panel's lines and heads were read from the page, lit; the window itself was not seen.

**Looked at in Chrome after the owner's review** (2026-12-26, 2.55, display 1.13, some with 2.54): page sizes 1239 x 704, 1363 x 732 and
1920 x 1080 (the last two in a frame inside a page, scaled down), parked and riding, with our display and with KingSong's program;
420 x 704, parked; zoom, drag, the keyboard, the charger, the level, the sound, a change of version. Before, at 1363 x 783, the drawing went from 484 to 384 points high on
a click, the × was 61 points above the panel after scrolling, and the ▾ was 5 points wide. Now the drawing keeps its size, the button is at least
19 points high, and at 1363 x 732 with KingSong's display program the box names are about 9 points (7.3 before, as the owner measured).
In a window of its own the sizes were read from the page and a version was changed there; the window itself was not seen.
**Cost:** one computer, very busy, wheel switched on: 74 to 96 pictures a second with the panel open and 87 to 92 closed; before the change 75 to 80 and 80 to 86,
with the wheel off. That is within what the runs differ by. With main's single sheet of glass merged in (a less busy moment, wheel on its stand): 98 to 120 open, 82 to 120 closed. The panel's own code took 9.7 ms of each second, against 3.5 ms before.

**Not shown, or not checked**
- At a phone's width the whole drawing is too small to read, and the ▾ buttons cover their boxes: zoom in. With the header
  taking more than half of a small window, panels lie over its last rows.
- The links inside the chip, between the program and each part: the frame stands for them. The clocks never light:
  nothing is counted there.
- The serial number and the first power-on that calibrates the motion sensor happen before the ride, on boards that are
  not counted. Flash is only said to start from them.
- The light strips' data from timer 8 and the sound of the beeper are not modelled, so they are not drawn as links.
- A line that the program uses all the time, such as the converter inputs, is always lit. That is true, and tells little.
- The beeper's line was not seen lit in Chrome: no beep came in the minute it was watched. The test of the counters
  covers the count.
- Not tried: Firefox, Safari, a phone, a touch screen (two fingers do not zoom; the buttons do), a screen reader. Nothing was tested on a wheel.

**Found on the way** (2.55 and 2.37, run in the simulator): converter 2 measures input 0 sixteen times in every PWM
period and the program does not read the result. KingSong's code was read for it since: the program does start that
list, by a write that changes nothing, and the model follows the chip's manual. See
[Board wiring](controller/reference.md#board-wiring).

### Parked on its stand
The owner's wishes (2026-12-26): the wheel leans back onto its stand when the lift switch stops the program, with nobody on
it; a ride starts there, switched off, with the program loaded; and no new buttons.
The owner on the real wheel (2026-12-26): parked, no part of the wheel itself touches the ground; it rests on a stand at its
back.

**The angle is 64°** (`STAND` in `sim/engine/wheel.js`, the only place that holds it). The owner confirmed it for a real S16 Pro on 2026-12-27. KingSong's
manual draws the same [160]: the box's front edge runs 26° above level (measured on the picture). Until then the page used the owner's first "about 45 degrees".
The simulated physics has no stand as a body: the shell stops at that angle. In the drawing the stand's foot is where the manual has it, and the tyre and the foot are on the road.

- **At the start** (opening the page, "Start a new ride", or another program chosen) the wheel rests 64° back with
  nobody on it, switched off. While the page says "Getting the wheel ready" it fetches the program, takes a new chip through the first power-on with its
  calibration, and gives it a serial number; after the first time it takes a [kept copy](#the-kept-chip) of that chip instead. **Nothing of the program runs after that until the power button is pressed;** then it starts from
  power-on, as a chip does, with no loading left to wait for. Keys pressed before the wheel is ready are ignored.
- **That first calibration is done upright,** before the wheel is put on its stand: at 64° the program waits and
  does not calibrate, and at less than 60° it would take the lean for level ([reference](controller/reference.md#the-lift-switch-and-the-stand)).
- **To ride:** hold P for two seconds, press Space. In the other order it works too: a hand holds the wheel upright until it is switched on.
- **To park:** hold the lift switch (L) at a standstill. If the program stops the motor, the rider steps off and the wheel
  goes back onto its stand. If it does not, as when rolling, the wheel rides on and the page says so. Nothing is forced.
- **Switched off with the power button,** at a standstill or up to 3 km/h: the same. The program stops the motor when the button is let go, and the power goes
  about 2.5 s later (run, 2.40 and 2.55). Until 2026-12-26 the page waited for the power to go, so for those seconds nobody
  held the wheel, and with the least lean it fell with its rider. From the stand, P and Space start it as at the start of a ride.
- **Switched off while riding:** the program refuses (P held for 4 s from 2.5 km/h up to 15 km/h, 2.55; 2.5 and 15 km/h, 2.40). If the motor stops above 3 km/h for any
  other reason, nobody steps off in time and the wheel falls: we kept that, as it is the honest result.
- **The hand waits after a start.** Just started, the program has the motor's outputs on for about a second, then off for 0.4 s, before it
  balances (run, 2.55; 2.40 alike). In the first 5 s the hand therefore lets go only after 1.5 s of a quiet motor.
- **To pick it up:** let the switch go and press Space, or "Stand it up". A hand brings it upright, KingSong's program starts by
  itself, **with no restart**, and when the motor has stopped pushing against the hand, the hand lets go and the rider is back.
- **What is made up:** all but the angle: with nobody on it and no motor
  the shell's weight is taken 2° behind upright, so it goes backwards; it takes about 0.8 s and stops dead, with no bounce or sliding; the hand
  turns it up at 45° a second and lets go when the motor has pushed less than 2 N·m for 0.3 s; a wheel leaning more than
  20° to the side falls instead. The suspension carries the 25 kg shell as if it stood upright. The pedals are drawn folded up.
  On its way back the wheel passes 45°, where a wheel with a rider on counts as fallen, because a pedal touches the road; a loose one does not.
- **Falls stay falls:** with a rider on, or sideways, or forwards. What follows in the page is [A crash](#a-crash).
- **The level calibration** from the Wheel settings does not end on the stand, where the program would only wait: a hand holds the wheel upright from
  the program's restart until it balances again.
- **How it is checked:** `engine/test/wheel.test.js` (tipping back against the pendulum formula, the sensor at rest),
  `web/test/park.test.js` (the start, parking, refusing while rolling, picking up, switching off at a standstill and while riding, with 2.55), `web/test/riding.test.js` (the keyboard rides: speeding up, stopping, tilt-back, parking and riding again, with 2.37, 2.50, 2.54 and 2.55), `web/test/model.test.js` (the
  picture and the shadow). Seen in Chrome on 2026-12-27 at 64° with 2.55: switched on, stood up, ridden, parked with the lift switch and with Park, switched off at a
  standstill. Seen on 2026-12-26, then at 45°, with 2.55: the start, power and Space, L at a standstill, the wheel on
  its stand in both views, picking it up, and L at 3 to 11 km/h, which the program refused; no errors. On a busy computer
  getting ready took over 30 s, not ten.

### Which version the page starts with
The page starts with **the newest controller file, 2.55** (the owner's choice, 2026-12-26). For a while it started with
the newest file on KingSong's main list, `KS-S16P`: 2.54. The selector still says each version's standing.

- **Nothing of KingSong's calls 2.55 a test version.** The saved answer of KingSong's server
  (`firmware/controller/release-notes.json`) gives all 21 entries the same `status` 1 and `useRange` 1. What sets 2.53
  and 2.55 apart is only their list's name, `KS-S16Pt`. That the `t` means "test" is this project's guess
  ([versions.md](controller/versions.md#what-the-list-names-may-mean)); so is taking `KS-S16P` for the riders' main list.
  One list has KingSong's word for it: the note of `KS-S16PB` 2.48 says "test".
- **So each version in the selector says how its standing is known** (`sim/web/status.js`, `test/status.test.js`):
  "stable (main list)" for `KS-S16P`, "test (guessed)" for `KS-S16Pt`, "test (KingSong's note)" for `KS-S16PB`,
  "unknown (side list)" for `KS-S16Pdb` and `KS-S16Pdig`. The words under the selector say that KingSong calls no
  version stable. A file chosen by hand has no standing.
- **The display's files** follow the same rule: `KS-S16DIS` is the main list, `KS-S16DISdb` a side list; the page
  starts with 1.13, as before. The battery's list is not tagged: its names are too many to sort by name alone.
- The tests and benches that name 2.55 still use 2.55.

Seen in Chrome (2026-12-26), under the earlier rule: the page started with "Live · 2.54 (KS-S16P)", with 2.55 first in the selector as "test (guessed)".

### The Changelog panel
The **Changelog** button, and a button of that name at each box's choice in the Architecture panel, opens a panel with
two parts that are never mixed, for the controller, the display or the battery:

Most of KingSong's controller notes are in Chinese. Under each such note's heading the panel gives this project's own
English first, marked "(our translation)", then KingSong's words as written
(`docs/controller/release-notes-en.json`; `test/notes.test.js` checks that every Chinese note has one).

- **KingSong's own notes** (orange bar): word for word as KingSong published them, mostly in Chinese for the controller,
  with the list's name and the day of each note. The controller's come from `firmware/controller/release-notes.json`
  (the note's own time on the server, as a day in UTC; it can differ from the upload day in the file's address), the
  display's and the battery's from the `intro` and `created` columns of their `manifest.csv`. These files were already
  part of the project; nothing more of KingSong's was copied.
- **What this project found** (blue bar): the page `docs/<part>/changelog.md`, as it is, with its own words on how each
  thing is known. Our translations of KingSong's notes are in its tables, so they are ours too.

Opened from a box, the panel shows the version that box has: only that version's notes of KingSong's, and its rows
marked in our tables. "All versions" shows every note. The page reads the files from the local server when the panel
opens, as it reads the firmware lists. A small reader (`sim/web/markdown.js`) turns the pages' Markdown into HTML:
headings, paragraphs, lists, tables, bold, slanted, code and links, with every character escaped first and links
only to pages. `sim/web/notes.js` reads KingSong's notes; `sim/web/changes.js` is the panel. Tests:
`test/markdown.test.js` (which also reads the three changelog pages whole), `test/notes.test.js`.
**Without the local files** the panel says in plain words that they are not here.

Seen in Chrome (2026-12-26): the three parts from their boxes at 2.54, 1.13 and 2.19; a link to a heading moved within
the panel; "All versions"; the panel in a window of its own; and, served without the files, the plain note. Not
tried: the links to other pages, which open the Markdown file itself in a new tab.

### The Wheel settings panel
The settings that KingSong's app offers, for the wheel in the ride: pedal angle, ride mode, speed alarms and tilt-back, lights and
their colours, voice, units, idle time, the lift switch, the level calibration and the factory settings. No Bluetooth is involved:

- **Read from memory.** What the panel shows is read straight from the simulated chip's memory, ten times a second while the panel is
  open: the program's working copy while the wheel is on, the copy in flash while it is off. A ride starts switched off, and then the
  panel shows what the [made chip](#the-kept-chip) has in flash, says so, and is greyed out: the program takes changes only while it runs. Until
  2026-12-26 it stayed on "Reading the settings…" there. So a change by a real phone on the
  [phone link](bluetooth-feasibility.md#12-the-wheel-in-the-3d-page-behind-the-radio), or a factory reset, shows up here too.
- **Written by KingSong's program.** Each control puts the app's own 20-byte command on the input of serial line 1, so the
  program's own checks and side effects apply. If the new value is not in memory within 1.5 s of the wheel's time, the panel says that the wheel
  did not take it and puts the control back. The panel never writes in memory or flash itself, but for the odometer: see below.
- **One queue into the line.** The panel and the phone link share it (`sim/bluetooth/inbox.js`). It puts whole messages on the line one
  after another, so both can be used at once. A linked phone also gets the program's answers to the panel's commands.
- **Nothing answers in the Bluetooth module's place.** The program does not need it to take commands: see
  [Settings from the app](controller/reference.md#settings-from-the-app).
- **Which versions:** the place of the settings in memory was checked for all 20 controller files, 2.37 to 2.55. A file is known by its
  checksum. For any other file, a changed one included, the panel says that it does not know where the settings are: the controls stay grey and only the buttons
  work. Pedal strength, acceleration assist and tilt-back by motor load exist only in 2.54 and 2.55; the panel says so in the others.
- **The odometer** and the other counters come first, under "Distance": the odometer, the trip, its top speed, and the time switched on, this trip and in
  all. They are read from memory like the settings; while the wheel is off, the odometer and the time in all come from flash. The panel also says how fast an alarm
  or tilt-back the program takes at this distance: 50 km/h up to 5 km in 2.55, 60 after it. What was read and run: [The odometer](controller/reference.md#the-odometer).
- **Setting the odometer is the page's own doing, not the wheel's.** The program has no command for it, so a real wheel does not offer it; only the
  factory settings put it to 0. `sim/web/odometer.js` writes the record straight into the simulated chip's flash. If the program is running, the
  worker starts it again at once, as it would write its own number back: on its stand the wheel is switched off and on, and one that balances at a standstill is
  stood up afresh. It is refused while the wheel rolls or has fallen, is held by a hand, with the lift switch held, or with a charger in. **So to raise the speed limit: set 5.1 km or more, then the
  alarms and tilt-back under "Speed".** The program itself takes or refuses those.
- **Lock and password** are not controls here, but the panel says if the wheel is locked or has a connection password. With a
  password the program takes no changes after a power-on until a phone has logged in
  ([more](bluetooth-feasibility.md#10-what-a-phones-commands-change-and-what-survives)).
- **Many settings are taken only at a standstill,** as on the program's own terms: see
  [Settings from the app](controller/reference.md#settings-from-the-app). Tilt the pedals with an upright rider and the wheel rolls
  away: after that, it takes no more of these until it is stopped.
- **A new wheel refuses high speeds** for the alarms and tilt-back, up to 2 or 5 km: [the speeds by version](controller/reference.md#the-odometer).
- **The settings are kept** in the simulated wheel's flash when it is switched off and on during a ride, except the headlight's mode and flashing. A new ride starts with a new wheel.
- **The level calibration** restarts the controller's chip. The page restarts it when the program asks, and a hand holds the wheel.
  Then hold the power button: the program calibrates and switches off after about 9 s. Hold it once more to ride. With KingSong's
  display program running, the display is restarted too: a simplification.
- **Left out on purpose:** the lock, passwords, the serial number, the ageing test and updates.
- **Not in app 1.3.9:** pedal strength, acceleration assist, load tilt-back, headlight brightness, the two light styles and miles. Controller 2.55
  takes the commands; the newer app sends the same command numbers, but its screens were not matched to them one by one.

**Code:** `sim/web/settings.js` (the bytes of each command), `store.js` (where each setting is in memory, for each version), `remote.js` (what
is known and whether a change was taken), `remotepanel.js` (the controls), `sim/bluetooth/inbox.js` (the queue), `odometer.js` (the odometer's record in flash).

**How it is checked** (`sim/web/test/`): `store.test.js` runs all 20 versions with nothing on the Bluetooth line. It compares what the store reads
with what the program answers when a phone asks for the same setting, before and after changing every one, and looks again when the wheel is
off. `settings-program.test.js` gives all 26 settings to 2.55, looks at the addresses read in its code, and does it again after a power
cycle. `odometer.test.js` sets the odometer at and just past the threshold and asks for speeds, compares the counters with the wheel's messages `A9`, `B9` and
`F6`, and looks at what is saved; `odometer-ride.test.js` sets it in the page's worker on a wheel that is off, on its stand, balancing and rolling. `settings.test.js` compares the bytes with ones taken by hand from the app's code. `settings-display.test.js` checks what the program
then tells the display. `worker-settings.test.js` takes the level calibration the whole way in the page's worker, and reads the settings on a parked wheel that was never switched on. `remote.test.js` covers the
panel's state. `sim/bluetooth/test/inbox.test.js` and `worker-link.test.js` have a phone and the panel write at the same time.

**Found on the way:** in Node, a ride that was behind the clock kept messages to the worker waiting, once for 58 s of the wheel's time, so
the worker's tests failed on a busy computer. The worker's "go on at once" (`soon` in `pace.js`) now uses Node's own call there.
In Chrome, messages came through at a tenth of real time as it was.

Seen in Chrome (2026-12-26, the computer very busy, so the ride ran at about a tenth of real time). With 2.54: the panel filled in; the third alarm,
the headlight, the idle time and a colour were changed and shown back; factory settings put them back; after "Switch off" the panel showed what the
wheel kept, greyed out. With 2.41: an alarm was changed, 45 km/h was refused, and the panel said so; pedal strength was marked as not in that version. With
a 2.54 file changed in one byte the panel said that it does not know where the settings are. The Architecture drawing showed the panel, its two lines and
the module that is not connected. **Not checked:** a real phone beside the panel, the panel in a window of its own, the calibration button
pressed in the page (its steps are tested in the worker), Firefox and Safari. The light strips drawn for our own display model do
not use the chosen colours; KingSong's display program does get them, but the strips were not looked at with it.

### The program's own readings
The last three rows of the Readings panel are not the simulator's measurements but what KingSong's program itself works with:

| Row | What it says |
|---|---|
| Speed limit | The limit in force, and the one that is set if it is higher. Only while the wheel balances: the program does not work it out at other times |
| Motor drive | How hard the motor is driven, in % of its full drive, and from where the pedals tilt back for it |
| Warnings | The error numbers that are on now, also while riding, when the wheel's own screen shows none |

- **Under the rows the same in full words,** only when there is something to say: why the limit is lower and from what speed the pedals tilt back, and for each
  warning what it means and how it sounds. They are here and not in the Wheel settings panel, so that a rider has them in one place.
- **Read from the chip's memory,** by `dials()` in `sim/web/store.js`, because the program sends them on its Bluetooth line only to a connected
  phone. Works in all 20 versions; for any other file, and while the wheel is off, the rows show a dash.
  Addresses: [reference.md](controller/reference.md#the-limit-now-the-motor-drive-and-the-warning-bits).
- **The cause "likely for a cold battery"** is what is left when neither a low battery nor the Hall sensor nor the version's own top explains it.
- **Speed alarms are not warnings here:** their beeps set no bit. For older versions some warnings are given without their sound, as it was read in 2.55 only.
- **Code:** `sim/web/dials.js` (the words). Tests: `dials.test.js`, `dials-ride.test.js`.

### Where panels lie
Every panel is a heading and a body, and only the body scrolls, so the × and the ↗ stay in sight. `sim/web/panels.js` puts a panel
below the header as high as that is now, moves it up if it is too tall for its place, and cuts it to the room there is. A panel can be
dragged by its heading, but its whole heading stays in the window. When the window or the header changes, the panels
follow. The panel opened or touched last lies over the others. Notices are in a strip at the bottom of the page, beside the wheel's own buttons; panels leave the strip free. Tests: `test/panels.test.js`. In Chrome all 14 panels were opened at 1239 x 704 and their bodies
scrolled to the end: both buttons were in sight and on top in each.

### Panels in windows of their own
Every panel's heading has a small ↗ button beside the ×: it opens the panel in a browser window of its own, sized to
the panel, which can be resized and moved to another screen. The panel leaves the page while it is out. It comes back
when the window is closed or its ↙ button is pressed. Several can be out at once, and the ride goes on in the page.

- **How:** the panel's own elements are moved into the new window (`sim/web/windows.js`), an empty page of the same
  origin opened by the click, and the page's style sheet is linked there too. Nothing is rebuilt and no panel's code
  is copied: the page's code goes on filling the same elements, so a panel out in a window is as live as one in the
  page, and what works for one panel works for all. The other way, a second page that builds the panel again and is
  sent the numbers, would need each panel's code twice, or a rewrite of all of them. The button is added by one piece
  of code to every `.panel` with an id; no panel is named, so a new panel gets it without more work.
- **Sizes:** `sim/web/popout.js` (pure; `test/popout.test.js`) works out the window's place and size from the panel's,
  allowing for the browser's zoom, and keeps which panels are out. In a window the Architecture drawing and the Wheel
  view grow with the window.
- **Keys:** with a popped-out window in front, the keys work as in the page (lean, P, L and the rest): the window
  passes them on, except while typing in a field or using a select. Keys held when the window loses the focus are let go.
- **"Draw only while open"** counts a panel in a window as open. Its nav button brings its window to the front.
- **Closing or reloading the page** closes the windows. Which were out, and where, is kept in the browser's storage
  for this page only (`ks-sim-windows`: panel names and window places, checked when read). After a reload the page
  does not open windows by itself, as browsers block that: a **Restore N windows** button appears among the nav
  buttons, with a × to forget them. Chrome allows one window for each click, so each click restores one, and the page says so.
- **The drawing's cards** use the same code: `find.add()` in `windows.js` takes any element with an id and a heading.
- **A blocked pop-up** is said in the page's banner, and the panel stays where it was.

Seen in Chrome (2026-12-26, with 2.55): Architecture, Wheel, Charts and Controls each in a window, live (lit lines,
the 3D wheel, the chart); the arrow keys and the Lift button worked from the Controls window; putting back, closing,
and restoring after a reload worked. **Not checked:** how the windows look, as the testing tool cannot take a picture
of them, so sizes and styles were read from the page instead; the other seven panels, which use the same code;
Firefox and Safari, where moving a WebGL canvas between windows may not keep its picture; a second screen; a phone.

## Future
Wanted, not built:
- **A better stance for the rider:** arms out, and knees that bend with the suspension. The owner liked it and put it
  off. Today the figure is stiff, and the suspension lifts it whole.
- **Recorded rides in the page again:** playing a recording, with its bar. They were switched off on 2026-12-26 to be
  come back to. The recordings hold only the motion, and were made with the test rides' rider; with riders to choose
  from, a recording would need to say which rider it had.
- **A rider of any height and weight.** `ridden()` and `riderParts()` already take any.

## Speed of a ride
A live ride must run at least as fast as the wheel: 36 million instructions a second, with over 30,000 interrupts a
second in 2.55, plus the chip's parts, the motor and the wheel. Two things make it fast enough. Neither changes any result.

- **Hot code is translated.** `sim/engine/core.js` still runs one instruction at a time in `step()`, and that stays the
  description of the processor that is checked against Unicorn. But when `run()` has come to the same address in flash
  3,000 times, `sim/engine/translate.js` turns the instructions from there on, up to 32 of them, into the text of one
  JavaScript function, and `run()` calls that function from then on. A function follows a branch or a call to a fixed
  address and the return from that call, so the program's idle loop, for one, is a single function. Whatever the
  translator does not know is left to `step()`: the supervisor call, exclusive access, saturation and a few others. A
  function ends early when an instruction reaches a register of the chip or writes to flash. When flash changes where a
  function was made from, every function is thrown away. Cores with the same program share the functions.
- **The processor is not stopped for nothing.** When the program changes an interrupt mask, which KingSong's idle loop
  does twice in every 13 instructions, the machine used to stop the processor, look for due events and a waiting
  interrupt, and start it again. Now the core asks the machine first (`core.masked`), and goes on if no interrupt may
  come and the next clock event is still the one the run was planned up to. In that case stopping changed nothing.
- **The idle loop is taken in one go.** About half of all instructions are the 13 that the program goes round when no task
  has work: interrupts off, add 1 to a word in RAM, interrupts as before, an empty function, and again. One round
  leaves nothing but that word, its flags and two registers that are the same each time. So the function of this loop adds up as many rounds
  as fit before the next clock event, and leaves what they would leave (`idle()` in `translate.js`). Nothing can come in between: only a clock event
  asks for an interrupt while the program uses no register of the chip, and the machine is asked first, as above.
  Only these very instructions are taken for the loop. All 20 versions have it, in one place (2.55: `0800d82c`).
- **A list of measurements that nobody looks at takes one clock event.** Converter 2 measures the same input 16 times in every
  PWM period, and [the program never reads the result](controller/reference.md#board-wiring). While a list asks for no transfer and no interrupt, the
  converter has one event at its end. If something looks at it or changes it before that, what is done by then is worked out from the time. One
  exception: a program that reads a result in the middle of such a list gets the input as it is at that moment, less than one conversion late, the first time;
  after that each conversion has its event again. KingSong's program does not read one.
- **A wheel that is off runs nothing:** see [The power](#the-power).
- Smaller: the search for the next interrupt looks only at the interrupts that are asked for, and is skipped when none waits.

**How it is checked**
- `test/translate.test.js`, on all 20 versions: wherever a running program comes to an address in flash, the function
  made from there is run on a copy of the processor's state and `step()` on another, and the two must end the same,
  byte for byte: over 1.5 million instructions of a new chip's start and 1.5 million of a ride, each address up to 12 times.
  Functions that reach a register are not compared this way.
- The same file rides each version twice, with the display and a pack on each line as in the browser: once the fast way,
  and once with `step()` alone and a stop at every change of mask, as before. The processor's state, RAM, the clock,
  the count of each interrupt and the wheel's place are the same at three moments.
- The single-instruction cases that Unicorn makes for the core (`test/fuzz.test.js`) are run a second time through the
  translator: of about 30,000 cases it translates over 20,000, and each leaves what Unicorn leaves.
- `test/translate.test.js` also runs the idle loop alone, with step() and in one go, over runs cut up in many ways, with its
  word about to go round and with interrupts masked; with any one bit of its instructions changed it is not taken for the loop.
- `test/converter.test.js` lets a made-up program do anything to a converter at any time, 3,000 times over, with one event
  for a list and with one for each conversion: flags, results, interrupts and transfers are the same.
- Small programs: a run cut into pieces gives the same as one run; a changed instruction or constant in flash is seen;
  a program that writes its own next instruction; a run never goes past the number of instructions asked for.
- Every other test of the engine runs on translated code as well, the findings and recordings among them. None needed a new expected value.
- A browser that forbids making functions from text (a strict content security policy) gets `step()` alone. That path
  is the old one, but it was not tried in such a browser.

**Measured** with `node sim/bench.mjs 255 20`: a new chip of 2.55 as the browser's worker makes it, switched on, then
ridden for 20 s with the rider leaning 3° forward and back. The ride ends in the same place, to the last digit, before and after.

| Where | Before | After |
|---|---|---|
| Node 26.15, the computer quiet (load average 5) | 10.3 to 10.6 s for the 20 s: 1.9 x real time | not measured: the computer was not that quiet again |
| Node 26.15, the computer less busy (load average 22), three runs | not measured then | 6.3 to 7.1 s for the 20 s: 2.8 to 3.2 x real time |
| Node 26.15, the computer busy, one run right after the other | 10.4 to 16.7 ms for each 20 ms | 6.4 to 8.2 ms: about 1.9 times as fast, 2.4 to 3.1 x real time |
| Chrome 159 without a window, in a worker (`sim/web/bench.html`), the computer busy | 12.7 ms for each 20 ms: 1.6 x real time | 5.9 to 6.4 ms: 3.1 to 3.4 x real time |

The computer was an Apple M4 laptop (4 fast cores, 6 slow) on which other programs were working hard most of the time:
its load average was between 8 and 250. So these numbers are rough, and the comparison side by side says more than
any one of them. In Chrome it was the headless browser started from the command line, not a window with the 3D view;
the page itself was measured later: see [below](#in-a-chrome-window). Making the new chip takes 5 to 6 s in Node, about as before: translating pays only
after a few seconds.

**The idle loop, the converter's list and the power, 2026-12-26.** Processor time for the same 20 s ride of 2.55 (`cpu`), three
runs of each in turn on the M4 laptop, load 9 to 50. All end in the same place, to the last digit.

| | Processor time, three runs | Clock events a second | Calls of translated functions a second |
|---|---|---|---|
| Before (with the [two faults](#two-faults-of-time) put right) | 7.0, 7.0, 7.5 s | 433,000 | 3.44 million |
| One event for a list nobody looks at | 5.3, 5.7, 7.2 s | 193,000 | 3.24 million |
| And the idle loop in one go | 4.6, 5.0, 6.4 s | 193,000 | 2.64 million |

The runs of one round are to be compared with each other: the third of each came when the computer was busier.
Tried after that and left out: functions of up to 64 instructions in place of 32 (6.4 to 8.9 s against 6.7 to 7.2 s: no gain to be
seen). A quicker way for a function that ends where it began was not built: that is 7 calls in a hundred.

**What was tried and did not help:** translating an address the fourth time it is reached. The browser's own compiler
then gets thousands of functions that are run only a few times each, and the whole ride ran five times slower than
before. Processor time (`node sim/bench.mjs 255 20 cpu`) is a poor measure here: it counts the compiler's threads too.

### In a Chrome window
Looked at on 2026-12-26 with 2.55 and our display model, on the M4 laptop with a load of 4 to 12. The question was why the page
took 21 to 27 ms for each 20 ms of a ride in a tab driven by a browser tool, when Node takes 6 to 8.

**The answer: Chrome gives a page that is out of sight the computer's slow processors.** macOS runs such a page's process
at background priority: `ps -axo pid,pri,%cpu,command` shows 4 for it, and 47 for a page in front. The tab of the browser tool was at
4 too while it rode, though the page itself was told that it was visible and drew 110 to 120 frames a second. So the
page cannot tell, and cannot ask for more. The older slow figures from such a tab (0.2 to 0.7 of real time) likely have the same cause.

| Where | Work for 20 ms of the ride | Against the clock |
|---|---|---|
| Node, flat out (`sim/bench.mjs`; the page's worker) | 5.7 to 7.9 ms; 6.9 ms | 2.5 to 3.5 x if let run |
| Node, the page's worker in step with the clock | 7.2 to 8.7 ms | 1.00 |
| Chrome without a window, the whole page | 7.5 to 11.9 ms | 1.00 |
| Chrome window in front, own fresh profile | 6.3 to 12.5 ms, one run 10 to 15 ms | 1.00 |
| The same with drawing switched off | 6.3 to 8.6 ms; with drawing 7.6 to 8.7 ms in the same ride | 1.00 |
| The same with a debugger attached to page and worker | 11 to 13.5 ms | 1.00 |
| The page hidden behind another tab, no window | 21 to 26 ms | 0.93 falling to 0.76 |
| The page hidden behind another tab, in a window | 25 to 44 ms | 0.75 to 0.47 |
| The browser tool's tab in the owner's Chrome | 25 to 40 ms | 0.60 to 0.73 |

- **What to expect:** in a window in front, real time with about half of the time to spare. A window wholly covered by another, or
  a tab behind another, may run in slow motion, and nobody sees it.
- **Not the cause:** the debugger, and the drawing (each a millisecond or two at most, within the noise). Code not yet translated or
  compiled costs a little: 12 to 13 ms in a ride's first seconds after a new chip was made, 9 to 10 later in the same run; never slow motion in front.
  In a profile of the worker the time was the chip itself; sending the state did not show.
- **In step with the clock costs more than flat out,** by about a quarter in Node. Likely the processor slows down or
  sleeps between the short pieces of work; not looked into.
- **A fault of ours, mended:** the ride used to owe all the time it had lost. After 20 s out of sight it ran at 1.9 to 2.4 times
  real time until it had caught up. The same would follow "Stand it up", which holds the worker up. Now at most a tenth of a second is made
  up (`Beat` in `pace.js`), and after the same 20 s it ran at 1.11 in the first second and 1.00 after that. The page also forgets its
  measured speed when it comes back into sight.

How it was measured: a Chrome with a fresh profile, with and without a window, driven over its debugging port; the page's own
`cost` and the wheel's time against the clock, averaged over 5 s pieces of a ride. Other programs were running, so
differences of 1 or 2 ms mean nothing.

### What limits the drawing
Measured on 2026-12-26 on the M4 MacBook Pro (its own 120 Hz screen, a full-size window, page zoom 110 %, so 2.2 dots for each
unit of the page), in a Chrome with a fresh profile. The review that asked for this saw 120 pictures a second fall to 51 with eight
panels open, while the script took 1.4 ms a picture.

**The answer: the blur behind the buttons and panels, not the sharpness.** Each blurred piece makes the graphics card stop, copy
and blur what is drawn so far, and go on. There were 14 for the buttons and one more for each panel. Each cause alone, on
the page as it was, in pictures a second (three tries of 2.2 s each, with the wheel on and standing still):

| Case | No panel open | Eight panels open |
|---|---|---|
| As it was | 70, 77, 85 | 42, 47, 58 |
| No blur at all | 120, 120, 120 | 118, 120, 120 |
| Blur behind the panels only, not the buttons | not measured | 71, 100, 118 |
| 1.5 dots in place of 2.2, blur as it was | 120, in the one try | 55, 62, 63 |
| 1 dot in place of 2.2, blur as it was | 120, in the one try | 73, 82, 66 |

- **The one try** was a first round with less other work on the computer. There no panel open gave 120 in every case, and eight
  panels gave 78. In that round, with eight panels: without the Wheel panel 85, with it open but its 3D view not drawn 79, without the Charts panel 80,
  without the panels' shadows 78, with the main view not drawn 81. So none of these is the cause.
- **Sharpness without the blur:** 120 at both 2.2 and 1.5 with eight panels. With twice the dots 74 to 112, and with three times 61 to 76. So
  the page's own screen is well within reach, and a much larger one may not be.
- **The script:** 1.1 to 1.5 ms a picture with eight panels, about a third of it the charts.

**What was changed:**
- **Later the owner chose no blur at all:** the panels are solid and nothing on the page is blurred. The sheet described next, `glass.js` and its test are gone.
- (As first mended) One sheet lay under all the panels, cut to their shapes, and had the page's only blur (`sim/web/glass.js`). It was cut again only when a panel
  opens, closes, moves or changes size. With no panel open there is no blur.
- The buttons and the speaker have no blur. They are a little darker instead.
- The sheet cannot blur one panel behind another. A panel that lies over another is nearly solid while it does, so that its words can be read.
- The charts are drawn when the ride has a new point for them, at most 20 times a second, and not for every picture.

Before and after, two windows of each, taken in the order before, after, after, before:

| Panels open | Before | After | Script a picture, before and after |
|---|---|---|---|
| None | 60 to 68 | 120 | 0.35 ms, 0.35 ms |
| Readings | 59 to 62 | 120 | 0.35 ms, 0.35 ms |
| Wheel | 56 to 64 | 103 to 120 | 0.5 ms, 0.6 ms |
| Eight | 43 to 46 | 103 to 120 | 1.2 ms, 0.9 ms |
| Eight and Architecture | 42 to 44 | 100 to 118 | 1.2 ms, 0.9 ms |

- **To the eye** (screenshots at noon and at dusk, old beside new): panels that do not overlap look the same. The buttons are a little darker, and a
  post or a line behind one is sharp. A panel over another has lost its see-through look and is dark all over, most plainly by day.
- **Not done, and why:** no limit on the sharpness, and no sharpness that changes by itself: on this screen it gained nothing once the
  blur was gone. A page that drew less sharply whenever the frame rate fell would also do so when other programs keep the
  processor busy, where it does not help. The Wheel panel's 3D view is drawn as often as the main one: it costs little.
- **How far to trust it:** other programs kept the computer very busy (a load of 27 to 200), so the figures jump about. The order of the cases
  was turned round for each try, and the blur made the difference every time. The owner went on working, so the window was not always in front:
  Chrome was told to draw a covered window as one in sight (`--disable-backgrounding-occluded-windows`).
- **Not checked:** Firefox and Safari, which may treat the cut sheet otherwise; a larger screen; battery power; a wheel on the
  move, though the view is drawn afresh for every picture either way.
- **Tests:** `sim/web/test/glass.test.js` for the sheet's outline and for which panel lies over which. In Chrome without a window: opening, dragging
  one over another, closing, a smaller window, and the Charts panel in a window of its own, where it went on being drawn.

### The kept chip
A new chip's first power-on takes 12 s of the wheel's time: 3 to 5 s in Chrome in front, and about 9 to 12 s in the browser tool's tab.
All that comes of it is the chip's flash. So the page's worker keeps that in the browser (`sim/web/chips.js`) and
starts the next rides from a copy.

| Until the wheel is ready, from the start of the worker | Before | After |
|---|---|---|
| Chrome without a window | 3.4 to 5.7 s, every time | the first time 3.2 s; then 0.04 s |
| Chrome window in front | 4.0 to 5.6 s, every time | the first time 3.6 s; then 0.06 s |

- **Where:** IndexedDB, database `simulator`, table `chips`, 256 KB for each chip. It holds KingSong's program with its saved
  settings, so it stays in this browser on this computer, like the file itself; it now stays there after the page is closed.
- **When it is made again:** for another controller file, another serial number, or a change to `chips.js`, `engine/board.js` or any file that
  one imports. The page reads those files and hashes them, so no version number has to be raised by hand. The chips of
  an older recipe are deleted when a new one is kept. A copy that does not match its own hash is made again.
- **What is not kept:** anything saved during a ride. The page never kept settings between rides, and still does not: a new ride
  starts with a new wheel, as the Wheel settings panel says. Only switching off and on, or "Stand it up", in the same ride keeps them.
- **To clear it:** "Forget the kept chips" in the Performance panel, which also says whether this ride's chip was kept or newly made.
- **Without storage** (Node, a browser that refuses it, a page neither from this computer nor over https) the chip is made every time, as before.
- **How it is checked:** `sim/web/test/chips.test.js`, with a storage in memory: made once, made again when it should be, a ride's changes do not
  reach it, and a ride of 2.55 from a kept chip ends as one from a chip made afresh (speed, place, tilt, registers, flash, to the last
  bit). In Chrome with the real storage: 10 s of the page's worker standing upright with a rider, 500 states, the same on a new and on a kept chip.
- **Messages wait:** what the page sends while the wheel is made ready is kept and handled in order after that.

## Plan
Each step starts with a failing test. Expected values come from a formula, a datasheet, or KingSong's own code as these pages describe it.

| Step | What | State |
|---|---|---|
| 0 | Boot probe: start the program, log its registers, find the board wiring | Done |
| 1 | One clock counted in processor cycles; events in order; the same run twice gives the same result | Done |
| 2 | The chip's core in JavaScript: every instruction, checked against Unicorn; then all interrupts with priorities, and the core, clock and bus joined into one machine | Done |
| 3 | The chip parts the probe showed are used: PWM timer, converters, transfers, serial lines, SPI, flash, watchdog | Done |
| 4 | Motion sensor, batteries, display and phone as simple devices; the program reaches "ready" | Done: every version reaches riding, with or without battery packs and display answering. The external flash followed on 2026-12-27 |
| 5 | Motor and battery, checked against formulas | Done |
| 6 | Wheel and rider, forwards and backwards only; the program balances a rider | Done |
| 7 | Rides with a pass or fail check for each finding; the same ride on all 20 versions | Done: the seven findings of `findings.test.js`, the battery faults at a standstill, and in `limits.test.js` the speed warnings, the low-battery limit, the low-voltage tilt-back and the region limit |
| 8 | Recordings and a 3D view in the browser | Done |
| 9 | Turning and falling sideways | Done, with a simple model of turning |

## Not known
- How fast a ride runs in the owner's own Chrome window with their profile and extensions, in front. A Chrome with a fresh
  profile keeps real time: see [In a Chrome window](#in-a-chrome-window). Why Chrome gives the browser tool's tab background priority
  while telling it that it is visible was not looked into; nor were Firefox, Safari or battery power tried.
- Why the same ride ends a little differently in Chrome than in Node: 3.902616 against 3.909044 km/h after the 20 s of the
  benchmark, before this work and after it. Each is the same every time. A likely cause is a mathematical function
  that the two give a last digit apart; it was not looked for.
- Whether the interrupt rules are right where neither KingSong's start-up nor [rp2040js](#a-second-opinion-on-the-interrupt-rules)
  uses them: priority grouping, the BASEPRI and FAULTMASK registers, a group of conditional instructions cut by an interrupt.
  Only our own tests check these.
- Whether KingSong's program makes a supervisor call while interrupts are masked, or leaves a part's flag up when a handler
  returns. Our machine gets both [wrong](#a-second-opinion-on-the-interrupt-rules).
- Whether timer 1's update really comes at the bottom of the count. The manual gives a rule for the timer's repeat count but not
  the mechanism behind it. Our reading of the mechanism fits the rule and puts the update at the bottom; a chip was not measured.
- Whether the chip parts match the chip where KingSong's program does not use them.
- Why the program leaves the tick at the most urgent priority. It is still so two seconds after power-on, with everything started (2.55).
- The motor's and the current sensors' real values. Until they are measured, a simulated ride can show what the program does with
  made-up inputs, not what a wheel does.
- What a rider's and the wheel's real figures are: where the weight's centre is, the inertia, the drag, the shell's weight
  and where it sits. All are made up but the wheel's 33 kg, and the page's two averages give 2.0 and 2.5 times the inertia of
  the test rides' rider.
- How a real wheel crashes: how often it flips, how far it goes and how it comes to lie. Nothing of [the model](#a-crash) was compared with a real fall.
- What a real wheel does off the ground: nothing of the [dirt road](#the-dirt-road) was compared with one. Also open: how much a real rider
  takes off a steep face, and so whether the wheel races behind one; how the versions before 2.55 take the jumps, and other riders than the average female there.
- The suspension's real parts: who makes the shock, whether it has a preload collar or damping knobs, how the linkage's
  leverage changes through the travel, the damping, and what "750 lb" measures. See the [plan](suspension-plan.md).
- Why KingSong gives 230 mm for the pedals' height when our drawing, judged from its pictures, has them 179 mm above the road.
- Whether the swinging of the pedals at speed with a rider of 24 to 35 kg m² (2.37 to 2.53, see
  [Wheel and rider](#wheel-and-rider)) is something a wheel does, or comes from the rider being one stiff piece.
- Why KingSong's page calls the screen 32 × 32 [54] when the display program keeps 16 x 16 dots. The page may count
  something else, or the program may drive more than we read.
- Whether the wheel's drawing has the real wheel's sizes. They were judged by eye from pictures.
- How a real rider changes a ride. The model rider is stiff and does not react, which matters most for tilt-back.
- How a real tyre turns when leaned. The banked-turn rule is the simplest that keeps a rider upright.
- Whether the parts of the battery's chip work as those of its sister chips do ([The battery's chip](#the-batterys-chip)), above all how a program asks for a transfer itself.
- Which chip the external flash of a real wheel is: see [the controller's page](controller/reference.md#the-external-flash).
- What the program does after a long silence from the battery packs or the display, and what it does with the packs' measurements:
  only the fault flags were tried.
- How a real pack numbers itself in its answers. The controller asks for pack 1 on both lines and takes only answers numbered 1.
- Why the real display program puts its reply on the bus in the second transfer after a message. Our `Display` model still
  sends it in the next one; the controller takes both.
- How fast a ride with the real display runs in a browser window. Headless Chrome managed real time, only just.

## Source
Our own code and runs. The chip parts follow ST's manual RM0008: [31] in [sources.md](sources.md#chip-documents). The LED decoders follow the TM1629A and WS2812B datasheets: [58] and [59] there. Sleeping at "wait for interrupt" follows ARM's ARMv7-M manual, from memory of it. The motion sensor follows its datasheet [39], and for how a message is read the MPU-6000's register map [68]. The idea of running whole firmware against a simulated wheel, a log for registers that are not modelled, and the
choice of 2 cycles an instruction follow EUC Studio: [30] in [sources.md](sources.md#related-projects). Its documents were read; no code was copied.
The second opinion on the interrupt rules is rp2040js: [33] in [sources.md](sources.md#tools). It was run, and what it did is saved; no code was copied.
The other emulators are [34] to [38] in [sources.md](sources.md#related-projects).
The wheel's look and KingSong's figures for it are from KingSong's product page [54] and pictures from its manual [160]; the averages' weights and heights from the CDC's
tables [55]; the S16's weight from a review [56]: all in [sources.md](sources.md#the-wheels-look-and-the-riders).
The crash's friction is from tests of sliding motorcycles [150] [151] and a paper on simulated pedestrians [152]: [sources.md](sources.md#the-crash).
The suspension's figures are from KingSong's pages for the S16 Pro [54] and the S16 [90], and a dealer's [91]: [sources.md](sources.md#the-suspension).
