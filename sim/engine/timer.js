// A timer of the chip, as far as KingSong's program uses one: counting up, or up and down, with a divider, a top value and a
// repeat count; the update event with its flag, interrupt and trigger output; and the PWM compare values.
// It follows the chip's manual (RM0008 Rev 21, chapters 14 and 15). The timer's clock is the processor's: that is so for
// every timer when the buses are set as KingSong sets them.
//
// The count is not stepped. It is worked out from the time when asked for, and one clock event is set for the next turn-round.
// A part can watch an output for its rising edge. For Hall sensors there is edge(): with the timer set to restart on its
// trigger input and to keep the count on channel 1, as KingSong sets timer 3, each change of the sensors keeps the count so
// far and starts the count again (manual, 14.3.18). Not here: counting down only, other input capture, compare interrupts, one-pulse mode, the emergency-stop input, and following
// another timer or the Hall inputs. The divider and the top value take effect when written, not at the next update.
// The outputs are not drawn as edges. duty(n) gives the part of the time output n is high, which is what a motor model needs.
// The repeat count is buffered: the counter behind it starts at 0 and takes the written value only at an update. So with a
// repeat count of 1 written before the start, the update comes at the top of the count, as the manual says (14.3.3). But if
// the program forces an update before the start, as KingSong does, the counter is loaded and the update comes at the bottom.
// The manual states the rule, not this mechanism: the mechanism is our reading, and it fits the rule.

import { Part } from './bus.js'

const CR1 = 0x00, CR2 = 0x04, SMCR = 0x08, DIER = 0x0C, SR = 0x10, EGR = 0x14, CCMR1 = 0x18, CCMR2 = 0x1C, CCER = 0x20, CNT = 0x24, PSC = 0x28, ARR = 0x2C, RCR = 0x30, CCR1 = 0x34, CCR4 = 0x40, BDTR = 0x44

export class Timer extends Part {
  trigger = null                 // called when the trigger output fires: the wiring to another part
  updated = null                 // called on every update
  #r = new Uint16Array(0x54 >> 2)        // the registers, by word number
  #live = [0, 0, 0, 0]           // the compare values in effect: a buffered one waits here for the next update
  #phase = 0                     // where the count is in its cycle, at time #since
  #since = 0
  #left = 0                      // turn-rounds still to pass before the next update
  #event = null
  #watched = new Map()           // output number -> { run, event }: someone wants to know when that output rises

  // update: the number of the update interrupt. plain: a timer without the main-output switch (all but timers 1 and 8)
  constructor({ clock, system, update, plain = false }) {
    super()
    this.clock = clock; this.system = system; this.update = update; this.plain = plain
    this.#r[ARR >> 2] = 0xFFFF
  }

  #on() { return this.#r[CR1 >> 2] & 1 }
  #bothWays() { return (this.#r[CR1 >> 2] & 0x60) !== 0 }
  #top() { return this.#r[ARR >> 2] }
  #tick() { return this.#r[PSC >> 2] + 1 }                 // processor cycles for one count

  // Counts in one whole cycle: up from 0 to the top and round to 0, or up to the top and down again
  #cycle() { return this.#bothWays() ? 2 * this.#top() : this.#top() + 1 }

  // Bring #phase up to now, keeping the part of a count that has already passed
  #settle() {
    if (!this.#on() || !this.#top()) { this.#since = this.clock.now; return }
    const counts = Math.floor((this.clock.now - this.#since) / this.#tick())
    this.#phase = (this.#phase + counts) % this.#cycle()
    this.#since += counts * this.#tick()
  }

  // The count now
  #count() {
    this.#settle()
    return this.#bothWays() && this.#phase > this.#top() ? 2 * this.#top() - this.#phase : this.#phase
  }

  // Set the event for the next turn-round
  #plan() {
    if (this.#event) this.clock.cancel(this.#event)
    this.#event = null
    this.#settle()
    for (const n of this.#watched.keys()) this.#planEdge(n)
    if (!this.#on() || !this.#top()) return
    if (this.#phase >= this.#cycle()) this.#phase %= this.#cycle()
    const top = this.#top(), counts = this.#bothWays() && this.#phase < top ? top - this.#phase : this.#cycle() - this.#phase
    this.#event = this.clock.at(this.#since + counts * this.#tick(), () => {
      this.#event = null
      if (this.#left === 0) this.#update(); else this.#left--
      this.#plan()
    })
  }

  // Call run() each time output n (1 to 4) rises: the wiring to a part that is triggered by it
  watch(n, run) { this.#watched.set(n, { run, event: null }); this.#planEdge(n) }

  // The place in the cycle where output n rises, or -1 if it never does. In PWM mode 1 it is high while the count is below
  // the compare value; in mode 2 while the count is at or above it
  #rise(n) {
    const { mode } = this.#mode(n), compare = this.#live[n - 1], top = this.#top(), both = this.#bothWays()
    if (mode === 7) return compare > 0 && compare <= top ? compare : -1
    if (mode !== 6 || compare === 0 || compare > top) return -1
    return both ? 2 * top - compare + 1 : 0
  }

  // Set the event for the next rising edge of a watched output. Call after #settle()
  #planEdge(n) {
    const watched = this.#watched.get(n)
    if (watched.event) this.clock.cancel(watched.event)
    watched.event = null
    const rise = this.#rise(n), cycle = this.#cycle()
    if (!this.#on() || !this.#top() || rise < 0) return
    const counts = (rise - this.#phase % cycle + cycle) % cycle || cycle
    watched.event = this.clock.at(this.#since + counts * this.#tick(), () => { watched.event = null; watched.run(); this.#settle(); this.#planEdge(n) })
  }

  // A change on the timer's trigger input: for timer 3 that is any change on its three Hall inputs. It counts only when
  // the timer is set to restart on its trigger (mode 4) with the combined, both-edges input as the trigger (source 4)
  edge() {
    const r = this.#r
    if ((r[SMCR >> 2] & 0x77) !== 0x44) return
    if ((r[CCMR1 >> 2] & 3) === 3 && r[CCER >> 2] & 1) {     // channel 1 keeps the count
      r[SR >> 2] |= r[SR >> 2] & 2 ? 0x200 : 2               // "captured", or "missed" if the last one was not read
      r[CCR1 >> 2] = this.#count()
    }
    this.#phase = 0; this.#since = this.clock.now
    if (!(r[CR1 >> 2] & 4)) r[SR >> 2] |= 1                   // the restart is an update, but its flag can be switched off
    this.#plan()
  }

  // The update event: buffered values take effect, the flag is set, and the interrupt and the trigger go out if chosen
  #update() {
    const r = this.#r
    this.#left = r[RCR >> 2] & 0xFF
    for (let n = 0; n < 4; n++) this.#live[n] = r[(CCR1 >> 2) + n]
    this.#settle()
    for (const n of this.#watched.keys()) this.#planEdge(n)
    r[SR >> 2] |= 1
    if (r[DIER >> 2] & 1) this.system.request(this.update)
    if ((r[CR2 >> 2] >> 4 & 7) === 2) this.trigger?.()
    this.updated?.()
  }

  // The mode bits of output n (1 to 4), and whether its compare value is buffered
  #mode(n) { const bits = this.#r[(n < 3 ? CCMR1 : CCMR2) >> 2] >> (n & 1 ? 0 : 8); return { mode: bits >> 4 & 7, buffered: (bits & 8) !== 0 } }

  // The part of the time that output n is high, from 0 to 1, to within one count
  duty(n) {
    const { mode } = this.#mode(n), top = this.#top(), part = top ? Math.min(this.#live[n - 1] / (this.#bothWays() ? top : top + 1), 1) : 0
    const active = mode === 6 ? part : mode === 7 ? 1 - part : mode === 5 ? 1 : 0
    return this.#r[CCER >> 2] >> (4 * (n - 1) + 1) & 1 ? 1 - active : active          // the polarity bit turns it over
  }

  // Does output n drive its pin?
  drives(n) { return (this.#r[CCER >> 2] >> 4 * (n - 1) & 1) === 1 && (this.plain || (this.#r[BDTR >> 2] & 0x8000) !== 0) }

  get(offset) {
    if (offset === CNT) return this.#count()
    if (offset === CCR1 && this.#r[CCMR1 >> 2] & 3) this.#r[SR >> 2] &= ~2          // reading a kept count clears "captured"
    return this.#r[offset >> 2] ?? 0
  }

  set(offset, value, mask) {
    const r = this.#r, i = offset >> 2
    if (i >= r.length) return
    if (offset === SR) { r[i] &= value | ~mask; return }    // a flag is cleared by writing 0 to it
    if (offset === EGR) {
      if (value & 1) { this.#phase = 0; this.#since = this.clock.now; this.#update(); this.#plan() }
      return
    }
    this.#settle()                                           // the count so far was made under the old settings
    r[i] = r[i] & ~mask | value
    if (offset === CNT) { this.#phase = r[i]; r[i] = 0; this.#since = this.clock.now; this.#plan() }
    else if (offset === CR1 || offset === PSC || offset === ARR) this.#plan()
    else if (offset >= CCR1 && offset <= CCR4) { const n = (offset - CCR1 >> 2) + 1; if (!this.#mode(n).buffered) { this.#live[n - 1] = r[i]; if (this.#watched.has(n)) this.#planEdge(n) } }
    else if ((offset === CCMR1 || offset === CCMR2) && this.#watched.size) for (const n of this.#watched.keys()) this.#planEdge(n)
  }
}
