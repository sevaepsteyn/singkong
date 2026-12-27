// The machine: the processor, the clock, the bus and the interrupt controller joined together. Parts of the chip are added to
// its bus; they set events on its clock and ask its interrupt controller (system.request) for their interrupts.
//
// Time is made up: every instruction takes the same number of processor cycles, CYCLES_PER_STEP unless the machine is given
// another. On the chip an instruction takes 1 to 12, and starting or leaving a handler takes 12 more, which are not counted here.
// Each machine has its own speed, in cycles a second (hz): the controller's chip runs at 72 MHz, the display's at 64 MHz.
// An interrupt starts between two instructions: after the one that asked for it or allowed it, or after the one during which a
// clock event asked for it. The chip is about as quick.
// Its processor is a Cortex-M3, or with `small` the Cortex-M0+ of the battery's chip (core.js, system.js).
// Sleeping: the "wait for interrupt" instruction does nothing, unless the machine was made with `sleeps`. Then the processor
// stops there until an interrupt is asked for that is switched on, masked or not, and the time up to the next clock event is
// skipped in one go. The skipped time is counted in core.steps as if instructions had run, so the clock keeps to the same
// rule, and an interrupt starts at the same cycle as it would after a loop of instructions that do nothing.
// Without power: after cut() no instruction runs any more, and the chip's parts do nothing: their clock events are gone
// (clock.js). run() then only passes the time, from one event of the world outside to the next, counted in core.steps as above.
// RAM and registers stay as they were, to look at; the chip does not start again. Power-on is a new machine with this flash.
// Not modelled: "wait for event", the deeper sleeps, faults, and restarting the chip: the program's own request sets system.resetAsked and nothing more, and a part
// that would restart the chip, such as the watchdog, stops the machine for good with stop(why).
// The same program and the same events always give the same run.

import { Clock } from './clock.js'
import { Bus } from './bus.js'
import { Core } from './core.js'
import { System } from './system.js'

export const CYCLES_PER_STEP = 2                     // a guess at the average

export class Machine {
  taken = new Uint32Array(256)                       // how many times each interrupt's handler was started
  stopped = null                                     // why the machine has stopped for good, or null while it can run

  rested = null                                      // called at the end of every run(), and with true just before the power goes: for a part that puts work off (feed.js)
  offAt = null                                       // the clock's time when the chip lost its power, or null while it has it
  slept = 0                                          // instruction times skipped while asleep, stalled, in an idle loop (spin()) or without power: they are part of core.steps too

  // cycles: processor cycles counted for each instruction. hz: processor cycles a second, for those who turn cycles into
  // seconds. sleeps: "wait for interrupt" stops the processor until an interrupt is asked for. small: a Cortex-M0+
  constructor({ cycles = CYCLES_PER_STEP, hz = 72_000_000, sleeps = false, small = false } = {}) {
    this.cycles = cycles; this.hz = hz
    const clock = this.clock = new Clock(), bus = this.bus = new Bus(), core = this.core = new Core(bus, { small })
    const system = this.system = new System(clock, core, { small })
    bus.bands = !small
    bus.memory = core
    bus.add(0xE000E000, 0x1000, system)
    // A register is used in the middle of an instruction: the clock must stand at the end of the instruction before
    bus.before = () => clock.advance(this.#start + (core.steps - 1) * cycles)
    core.watch = { entered: n => { this.taken[n]++; system.entered(n) }, returned: n => system.returned(n) }
    // The program changed an interrupt mask in the middle of a run. run() below would then fire the events that are due,
    // start an interrupt that may now come, and work out again how far the processor may go. None of that changes anything
    // if no interrupt may come and the next event is still the one the run was planned up to: then the processor goes on
    core.masked = () => this.stopped !== null || system.next() !== 0 || clock.next() !== this.#due
    // Asleep from the next instruction on; run() wakes it at once if an interrupt is already asked for
    if (sleeps) core.wait = () => { this.#asleep = true; core.attention = true }
  }

  // Copy a program into flash, or data into RAM
  load(address, bytes) { this.core.load(address, bytes) }

  // Start as after power-on, with the program whose table of handlers is at this address. The clock is not set back
  reset(table) { this.core.reset(table); this.#stalled = 0; this.#start = this.clock.now; this.#asleep = false }

  // The clock's time when the processor was last reset: the clock stands at start + core.steps * cycles between instructions
  get start() { return this.#start }

  // Seconds on this machine's clock
  get seconds() { return this.clock.now / this.hz }

  #start = 0                                         // the clock's time when the processor was last reset
  #asleep = false                                    // stopped at a "wait for interrupt"
  #stalled = 0                                       // instruction times the processor still has to stand still
  #round = 0                                         // the length of a loop that changes nothing, when the program has just been found in one
  #due = -0.5                                        // the time of the next event when the processor was last set running

  // Stop for good after the present instruction, for a reason: the chip would restart here, which is not modelled
  stop(why) { this.stopped ??= why; this.core.attention = true }

  // The processor stands still for this many cycles from the end of the present instruction on, while the chip's parts and the
  // world go on: the battery's chip does that while it writes its flash. Interrupts wait until it is over
  stall(cycles) { this.#stalled += Math.ceil(cycles / this.cycles); this.core.attention = true }

  // The program is in a loop of this many instructions that changes nothing: pass as many whole rounds of it as fit before the
  // next event. A part of the chip that can prove it says so, in the middle of an instruction (bat32-idle.js)
  spin(steps) { this.#round = steps; this.core.attention = true }

  // Take the chip's power away, in the middle of an instruction or between two
  cut() { if (this.offAt === null) { this.rested?.(true); this.offAt = this.clock.now; this.clock.cut(); this.core.attention = true } }

  // Has the chip lost its power?
  get off() { return this.offAt !== null }

  // Run this many instructions, or fewer if the machine stops. Returns the number run
  run(steps) {
    const core = this.core, clock = this.clock, system = this.system, cycles = this.cycles, from = core.steps, end = from + steps
    while (core.steps < end && !this.stopped) {
      clock.advance(this.#start + core.steps * cycles)                   // fires the events that came due during the last instructions
      if (this.stopped) break
      if (this.#asleep || this.offAt !== null) {
        if (this.offAt !== null || !system.wakes()) {                    // nothing has come: skip to the next event, or to the end
          const due = clock.next()
          let skip = end - core.steps
          if (due !== Infinity) skip = Math.min(skip, Math.max(1, Math.ceil((due - clock.now) / cycles)))
          core.steps += skip; this.slept += skip
          continue
        }
        this.#asleep = false
      }
      if (this.#stalled > 0) {
        const skip = Math.min(this.#stalled, end - core.steps)
        this.#stalled -= skip; core.steps += skip; this.slept += skip
        continue
      }
      const number = system.next()
      if (number) core.enter(number)
      core.attention = false
      // Run up to the next event; anything that changes which interrupt is due stops the processor sooner
      const due = clock.next()
      let count = end - core.steps
      if (due !== Infinity) count = Math.min(count, Math.max(1, Math.ceil((due - clock.now) / cycles)))
      if (this.#round > 0) {
        const skip = number ? 0 : count - count % this.#round
        this.#round = 0
        if (skip > 0) { core.steps += skip; this.slept += skip; continue }
      }
      this.#due = due
      core.run(count)
    }
    this.#due = -1
    if (!this.stopped) clock.advance(this.#start + core.steps * cycles)
    if (this.rested !== null && this.offAt === null) this.rested(false)
    return core.steps - from
  }
}
