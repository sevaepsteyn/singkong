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
//
// Transfers (DMA requests), as KingSong's display uses them for its light strips (manual, 14.4.4, 14.4.19 and 14.4.20): a
// compare match or an update can ask for a transfer, and `ask` is the wiring to the transfer controller: it is called with the
// channel's number, or with 'update'. A match is the moment the count equals the compare value in use. Only counting up is
// covered; the first match of a value comes when the count reaches it, so not at the start if the count is already there;
// the compare interrupt is still left out. A transfer written to the burst address (DMAR) goes to the register the burst
// setting (DCR) names, and the timer then asks again until the whole burst has come: the manual says the index is "controlled
// by the DMA transfer", and one request bringing all of the burst is its own example. Reading through the burst address is
// not here.

import { Part } from './bus.js'

const CR1 = 0x00, CR2 = 0x04, SMCR = 0x08, DIER = 0x0C, SR = 0x10, EGR = 0x14, CCMR1 = 0x18, CCMR2 = 0x1C, CCER = 0x20, CNT = 0x24, PSC = 0x28, ARR = 0x2C, RCR = 0x30, CCR1 = 0x34, CCR4 = 0x40, BDTR = 0x44, DCR = 0x48, DMAR = 0x4C

export class Timer extends Part {
  trigger = null                 // called when the trigger output fires: the wiring to another part
  updated = null                 // called on every update
  ask = null                     // called with 1 to 4 or 'update' when that event asks for a transfer: the wiring to the transfer controller
  #matches = [null, null, null, null]    // the event for the next compare match of each channel that asks for a transfer
  #asking = null                 // the event whose transfer is being asked for now, and how many values of its burst have come
  #burst = 0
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

  // Set the event for the next turn-round. now: a compare match at this very moment still counts
  #plan(now = false) {
    if (this.#event) this.clock.cancel(this.#event)
    this.#event = null
    this.#settle()
    if (this.#watched.size) for (const n of this.#watched.keys()) this.#planEdge(n)
    for (let n = 1; n <= 4; n++) this.#planMatch(n, now)
    if (!this.#on() || !this.#top()) return
    if (this.#phase >= this.#cycle()) this.#phase %= this.#cycle()
    const top = this.#top(), counts = this.#bothWays() && this.#phase < top ? top - this.#phase : this.#cycle() - this.#phase
    this.#event = this.clock.at(this.#since + counts * this.#tick(), () => {
      this.#event = null
      if (this.#left === 0) this.#update(); else this.#left--
      this.#plan(true)                                         // the count is 0 now: a compare value of 0 matches, after the update
    })
  }

  // Ask for a transfer because of an event: 1 to 4 for a compare match, or 'update'
  #request(event) {
    this.#asking = event; this.#burst = 0
    this.ask?.(event)
    this.#asking = null
  }

  // Does channel n's compare match ask for a transfer by itself? Not if the program chose "ask at the update" (CR2 bit 3)
  #asksAtMatch(n) { return (this.#r[DIER >> 2] >> 8 + n & 1) === 1 && !(this.#r[CR2 >> 2] & 8) }

  // Set the event for the next compare match of channel n, if it asks for a transfer. Call after #settle()
  #planMatch(n, now = false) {
    if (this.#matches[n - 1]) this.clock.cancel(this.#matches[n - 1])
    this.#matches[n - 1] = null
    if (!this.#asksAtMatch(n)) return                        // the usual case, and the timer turns round very often
    const compare = this.#live[n - 1], cycle = this.#cycle()
    if (!this.#on() || !this.#top() || this.#bothWays() || compare > this.#top()) return
    const match = () => { this.#matches[n - 1] = null; this.#r[SR >> 2] |= 2 << n - 1; this.#request(n); this.#settle(); this.#planMatch(n) }
    // A value of 0 matches at the turn-round. That event calls here with `now` once its update is done, so that the match
    // comes after the update, as on the chip, where the transfer takes a few cycles
    if (compare === 0) { if (now) this.#matches[n - 1] = this.clock.at(this.clock.now, match); return }
    const counts = (compare - this.#phase % cycle + cycle) % cycle || cycle
    this.#matches[n - 1] = this.clock.at(this.#since + counts * this.#tick(), match)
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
    if (this.#watched.size) for (const n of this.#watched.keys()) this.#planEdge(n)
    r[SR >> 2] |= 1
    if (r[DIER >> 2] & 1) this.system.request(this.update)
    if ((r[CR2 >> 2] >> 4 & 7) === 2) this.trigger?.()
    this.updated?.()
    if (r[DIER >> 2] & 0x100) this.#request('update')
    if (r[CR2 >> 2] & 8) for (let n = 1; n <= 4; n++) if (r[DIER >> 2] >> 8 + n & 1) this.#request(n)
  }

  // The compare value of channel n (1 to 4) that is in use now: a buffered one changes only at an update
  compare(n) { return this.#live[n - 1] }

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
    if (offset === DMAR) {                                   // the burst address: on to the register the burst setting names
      const first = r[DCR >> 2] & 31, more = r[DCR >> 2] >> 8 & 31, index = this.#asking === null ? 0 : this.#burst
      this.set((first + index) * 4, value, mask)
      if (this.#asking !== null && index < more) { this.#burst = index + 1; this.ask?.(this.#asking) }
      return
    }
    this.#settle()                                           // the count so far was made under the old settings
    r[i] = r[i] & ~mask | value
    if (offset === CNT) { this.#phase = r[i]; r[i] = 0; this.#since = this.clock.now; this.#plan() }
    else if (offset === CR1 || offset === PSC || offset === ARR) this.#plan()
    else if (offset === DIER || offset === CR2) { for (let n = 1; n <= 4; n++) this.#planMatch(n) }
    else if (offset >= CCR1 && offset <= CCR4) { const n = (offset - CCR1 >> 2) + 1; if (!this.#mode(n).buffered) { this.#live[n - 1] = r[i]; if (this.#watched.has(n)) this.#planEdge(n); this.#planMatch(n) } }
    else if ((offset === CCMR1 || offset === CCMR2) && this.#watched.size) for (const n of this.#watched.keys()) this.#planEdge(n)
  }
}
