# Simulator

A plan, and its first step. The aim is to run KingSong's whole controller program in an emulator, against a simulated motor, battery,
wheel and rider, so that findings such as [late tilt-back](controller/tilt-back.md) can be watched and tested as rides.

**Only the first steps exist: the boot probe, the clock, the processor core, the machine that joins them, the parts of the
chip that KingSong's program uses, and the motion sensor.** There is no motor, battery, wheel or rider yet. Nothing here says how a real wheel behaves.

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
after power-on. The probe now serves registers through Unicorn's memory-mapped I/O, which does not have the fault, and a test shows
both. The older scripts in `tools/` use only code hooks, which a test shows are not affected.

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

## Machine
`sim/engine/machine.js` joins the core to the clock, a bus and the interrupt controller. This is what the chip's parts will plug into:
a part takes a range of addresses on the bus, sets events on the clock, and asks for its interrupt.

| File | What it is |
|---|---|
| `system.js` | The interrupt controller and the tick timer. It decides which interrupt comes next by ARM's rules: asked for, switched on, not masked, and more urgent than every handler now running |
| `bus.js` | Passes each address to the part that owns it. Also the Cortex-M3's bit-band addresses, and plain registers for parts not yet modelled |
| `machine.js` | Runs the processor up to the next clock event, or until something changes which interrupt is due |
| `controller.js` | KingSong's program on the machine. Asked for `plain`, it models no part of the chip and uses the same six made-up answers as the probe |

**What it does that the probe does not:** all interrupts, with priorities. A more urgent interrupt breaks into a handler; a less
urgent one waits. The three mask registers and priority grouping work. An interrupt starts right after the instruction that asked
for it or allowed it. The probe only looked at each branch.

**How it is checked**
- The interrupt rules have 15 tests of their own, written from memory of ARM's manual. Unicorn does not model these rules, so
  there is no second opinion on them yet.
- Small programs with known results, the same ones the probe is tested with, and one more where three interrupts of different
  urgency meet.
- KingSong's start-up. All 20 versions run 20 million instructions and leave the board set up as the probe found: pins, serial
  speeds, timers, interrupts, the first bytes to the motion sensor. For 2.55, every one of the chip's registers ends with the same
  value as in the probe. The two were written apart, in different languages, on different processor cores.
- The new code was broken on purpose in 14 places. Tests caught 12. One of the other two showed a gap in the bit-band test, now
  closed; the last changes no result and only makes the run a little slower.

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
| `timer.js` | Timer 1, the motor timer | Counts up, or up and down, with divider, top value and repeat count. Update flag, interrupt and trigger output. PWM compare values, with buffering. Tells a watcher when an output rises |
| `converter.js` | Converters 1 and 2 | The list measured over and over with a transfer for each result, and the triggered list that breaks into it and ends with an interrupt. Sample times, alignment, offsets |
| `transfer.js` | Transfer controllers 1 and 2 | Copies between a register and memory when a part asks: both directions, three sizes, once or round and round, with flags and interrupts |
| `pins.js` | Ports A to D | Each pin as input, with or without a pull resistor, or as output. The board can drive a pin and follow an output |
| `serial.js` | Serial lines 1, 3 and 4 | Bytes out and in at the set speed, through transfers or one at a time, with "line idle" after a message |
| `spi.js` | SPI bus 1 | A byte out and a byte back, at the set clock |
| `watchdog.js` | The watchdog | Counts down on its own clock once started, and stops the machine when it runs out: restarting is not modelled |
| `flash.js` | The flash controller | Unlocking with the two keys, writing half-words to blank places, erasing a page, each with its time and flags. A write that breaks the rules is refused and counted |
| `timer.js` again | Timer 3, the Hall timer | A change on a Hall pin keeps the count so far and starts the count again |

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
  first bytes as in the probe, always with its select pin low, and both battery lines first send the same 60 bytes at 9,600 baud. On a blank chip the program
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
  working as a pair, copying from memory to memory, SPI as a slave, the pins' lock.

**Speed:** about 100 million instructions a second with 16,000 current measurements and 16,000 timer interrupts a second, close to
three times the real chip. The motor code that runs in the interrupt is the code for a wheel standing still with its motor off.

**No made-up answers are left** when the parts are used. **Still plain registers:** pin remapping, power control, the backup
registers, and timers 4 and 8, which the program sets up for [outputs not yet modelled](controller/reference.md#board-wiring).

## Devices on the board
Step 4 of the plan: what sits outside the chip. Done so far:

| File | Device | What it does |
|---|---|---|
| `sensor.js` | The motion sensor, as an ICM-42688-P or as the older MPU-6500 kind | Answers on SPI bus 1 while pin A4 is low: its identity, its settings, and 14 bytes of readings in the order and scale of its kind. A test or, later, the wheel model gives it the pull along each axis in g, the turning rates and the temperature |

**How it is checked**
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
- The older kind's registers are from memory of the MPU-6500's register list, which was not opened. Only what KingSong's program
  uses is there. The sensor has no noise, no offset and no delay, and no filter of its own.
- Which way the sensor is mounted in the wheel is not known. "Forward" here means along the sensor's x axis.
- The batteries, the display, the memory chip and the phone are not there yet, so the program runs with its warnings for them.

**Found on the way:** the program [starts without a sensor, but not without the slow crystal](controller/reference.md#board-wiring);
[how the controller reaches the display](controller/reference.md#board-wiring); a memory chip on the same bus; and a fault in our own transfer
controller. A serial line with nothing on the wire asks for its next byte while the first is still being stored, and got the
first byte twice. The first 60 bytes to the batteries hid it, being runs of equal bytes. The battery request showed it: its
second character was wrong and its checksum, which the program had worked out for the right text, did not fit.

## Plan
Each step starts with a failing test. Expected values come from a formula, a datasheet, or KingSong's own code as these pages describe it.

| Step | What | State |
|---|---|---|
| 0 | Boot probe: start the program, log its registers, find the board wiring | Done |
| 1 | One clock counted in processor cycles; events in order; the same run twice gives the same result | Done |
| 2 | The chip's core in JavaScript: every instruction, checked against Unicorn; then all interrupts with priorities, and the core, clock and bus joined into one machine | Done |
| 3 | The chip parts the probe showed are used: PWM timer, converters, transfers, serial lines, SPI, flash, watchdog | Done |
| 4 | Motion sensor, batteries, display and phone as simple devices; the program reaches "ready" | Motion sensor done; all versions start and keep running |
| 5 | Motor and battery, checked against formulas | |
| 6 | Wheel and rider, forwards and backwards only; the program balances a rider | |
| 7 | Rides with a pass or fail check for each finding; the same ride on all 20 versions | |
| 8 | Recordings and a 3D view in the browser | |
| 9 | Turning and falling sideways | |

## Not known
- Whether plain JavaScript is fast enough for a ride. The machine is two to three times as fast as the chip on start-up code, with no chip
  parts and no motor interrupt. If it is too slow with them, the processor core moves to WebAssembly and nothing else changes.
- Whether the interrupt rules are right where KingSong's start-up does not use them. Nothing but our own tests checks them.
| `timer.js` again | Timer 5 | The program's beat: 2,000 interrupts a second |
| `spi.js` again | SPI bus 3 | The bus of the display and a memory chip. Neither is modelled yet: every byte reads 0 |
| `clocks.js` | Clock control | Each clock source is ready when switched on, if the board has its crystal. Works out the speeds the program's settings give |
| `clocks.js` | The real-time clock | Divider and counter on the slow clock; second, alarm and overflow flags with their interrupt; values change only in set-up mode |
- Whether timer 1's update really comes at the bottom of the count. The manual gives a rule for the timer's repeat count but not
  the mechanism behind it. Our reading of the mechanism fits the rule and puts the update at the bottom; a chip was not measured.
- Whether the chip parts match the chip where KingSong's program does not use them.
- Why the program leaves the tick at the most urgent priority. It is still so two seconds after power-on, with everything started (2.55).
- The motor's and the current sensors' real values. Until they are measured, a simulated ride can show what the program does with
  made-up inputs, not what a wheel does.

## Source
Our own code and runs. The chip parts follow ST's manual RM0008: [31] in [sources.md](sources.md#chip-documents). The motion sensor follows its datasheet [39]. The idea of running whole firmware against a simulated wheel, a log for registers that are not modelled, and the
choice of 2 cycles an instruction follow EUC Studio: [30] in [sources.md](sources.md#related-projects). Its documents were read; no code was copied.
