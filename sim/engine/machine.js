// The machine: the processor, the clock, the bus and the interrupt controller joined together. Parts of the chip are added to
// its bus; they set events on its clock and ask its interrupt controller (system.request) for their interrupts.
//
// Time is made up: every instruction takes CYCLES_PER_STEP processor cycles. On the chip an instruction takes 1 to 12, and
// starting or leaving a handler takes 12 more, which are not counted here.
// An interrupt starts between two instructions: after the one that asked for it or allowed it, or after the one during which a
// clock event asked for it. The chip is about as quick. Not modelled: sleeping (the processor's "wait" instructions do
// nothing), faults, and restarting the chip: the program's own request sets system.resetAsked and nothing more, and a part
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

  constructor() {
    const clock = this.clock = new Clock(), bus = this.bus = new Bus(), core = this.core = new Core(bus)
    const system = this.system = new System(clock, core)
    bus.memory = core
    bus.add(0xE000E000, 0x1000, system)
    // A register is used in the middle of an instruction: the clock must stand at the end of the instruction before
    bus.before = () => clock.advance((core.steps - 1) * CYCLES_PER_STEP)
    core.watch = { entered: n => { this.taken[n]++; system.entered(n) }, returned: n => system.returned(n) }
    // The program changed an interrupt mask in the middle of a run. run() below would then fire the events that are due,
    // start an interrupt that may now come, and work out again how far the processor may go. None of that changes anything
    // if no interrupt may come and the next event is still the one the run was planned up to: then the processor goes on
    core.masked = () => this.stopped !== null || system.next() !== 0 || clock.next() !== this.#due
  }

  // Copy a program into flash, or data into RAM
  load(address, bytes) { this.core.load(address, bytes) }

  // Start as after power-on, with the program whose table of handlers is at this address. The clock is not set back
  reset(table) { this.core.reset(table); this.#start = this.clock.now }

  #start = 0                                         // the clock's time when the processor was last reset
  #due = -1                                          // the time of the next event when the processor was last set running

  // Stop for good after the present instruction, for a reason: the chip would restart here, which is not modelled
  stop(why) { this.stopped ??= why; this.core.attention = true }

  // Run this many instructions, or fewer if the machine stops. Returns the number run
  run(steps) {
    const core = this.core, clock = this.clock, system = this.system, from = core.steps, end = from + steps
    while (core.steps < end && !this.stopped) {
      clock.advance(this.#start + core.steps * CYCLES_PER_STEP)          // fires the events that came due during the last instructions
      if (this.stopped) break
      const number = system.next()
      if (number) core.enter(number)
      core.attention = false
      // Run up to the next event; anything that changes which interrupt is due stops the processor sooner
      const due = clock.next()
      let count = end - core.steps
      if (due !== Infinity) count = Math.min(count, Math.max(1, Math.ceil((due - clock.now) / CYCLES_PER_STEP)))
      this.#due = due
      core.run(count)
    }
    this.#due = -1
    if (!this.stopped) clock.advance(this.#start + core.steps * CYCLES_PER_STEP)
    return core.steps - from
  }
}
