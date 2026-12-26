# Simulator

A plan, and its first step. The aim is to run KingSong's whole controller program in an emulator, against a simulated motor, battery,
wheel and rider, so that findings such as [late tilt-back](controller/tilt-back.md) can be watched and tested as rides.

**Only the first steps exist: the boot probe, the clock and the processor core.** There is no motor, battery, wheel or rider yet, and
nothing here says how a real wheel behaves.

The simulator itself is written in JavaScript, in `sim/engine/`, so that it can run in a browser. It needs no packages; the tests run
in Node.js 22 or newer. The probe stays in Python: it is the reference that the JavaScript processor core will be checked against.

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
- **The motion sensor never answers** (every byte reads as 0), so the program waits for it and goes no further.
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
address goes to a "bus" that the chip's parts will sit behind. It starts and returns from interrupt handlers, but does not decide
when an interrupt comes: that is the next piece. It has no floating point and no faults, and stops on an instruction it does not know.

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

## Plan
Each step starts with a failing test. Expected values come from a formula, a datasheet, or KingSong's own code as these pages describe it.

| Step | What | State |
|---|---|---|
| 0 | Boot probe: start the program, log its registers, find the board wiring | Done |
| 1 | One clock counted in processor cycles; events in order; the same run twice gives the same result | Done |
| 2 | The chip's core in JavaScript: every instruction, checked against Unicorn; then all interrupts with priorities, and the core, clock and bus joined into one machine | The instructions are done. Interrupts and the machine are next |
| 3 | The chip parts the probe showed are used: PWM timer, converters, transfers, serial lines, SPI, flash, watchdog | |
| 4 | Motion sensor, batteries, display and phone as simple devices; the program reaches "ready" | |
| 5 | Motor and battery, checked against formulas | |
| 6 | Wheel and rider, forwards and backwards only; the program balances a rider | |
| 7 | Rides with a pass or fail check for each finding; the same ride on all 20 versions | |
| 8 | Recordings and a 3D view in the browser | |
| 9 | Turning and falling sideways | |

## Not known
- Whether plain JavaScript is fast enough for a ride. The core alone is about 2.5 times faster than the chip on start-up code. If the
  whole machine is not, the processor core moves to WebAssembly and nothing else changes.
- The motor's and the current sensors' real values. Until they are measured, a simulated ride can show what the program does with
  made-up inputs, not what a wheel does.

## Source
Our own code and runs. The idea of running whole firmware against a simulated wheel, a log for registers that are not modelled, and the
choice of 2 cycles an instruction follow EUC Studio: [30] in [sources.md](sources.md#related-projects). Its documents were read; no code was copied.
