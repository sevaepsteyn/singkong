// The chip's independent watchdog, from the chip's manual (RM0008 Rev 21, chapter 19). Once started it counts down on a
// 40,000-a-second clock of its own, through a divider. The program must reload it before it runs out, or the chip restarts.
// Here expired() is called instead: restarting the chip is the machine's business.
// A reload before the start is taken to count: the manual says the counter starts from FFF, and that a reload always loads it.
// The watchdog's clock is exact here. On the chip it is a rough one: the manual says 30,000 to 60,000 a second.

import { Part } from './bus.js'

const KR = 0x00, PR = 0x04, RLR = 0x08

export class Watchdog extends Part {
  expired = null
  served = 0                     // how many times the program has reloaded it
  #divider = 0; #reload = 0xFFF
  #value = 0xFFF                 // what the counter holds before it is started
  #open = false                  // the divider and the reload value may be written
  #event = null
  #started = false

  // hz: processor cycles a second
  constructor({ clock, hz }) { super(); this.clock = clock; this.period = hz / 40_000 }

  // Count down from this value: one more count than the value, as the manual's table of times shows
  #count(from) {
    if (this.#event) this.clock.cancel(this.#event)
    this.#event = this.clock.after((from + 1) * (4 << Math.min(this.#divider, 6)) * this.period, () => { this.#event = null; this.expired?.() })
  }

  get(offset) { return offset === PR ? this.#divider : offset === RLR ? this.#reload : 0 }

  set(offset, value) {
    if (offset === KR) {
      const key = value & 0xFFFF
      this.#open = key === 0x5555
      if (key === 0xCCCC && !this.#started) { this.#started = true; this.#count(this.#value) }
      if (key === 0xAAAA) { this.served++; this.#value = this.#reload; if (this.#started) this.#count(this.#reload) }
    } else if (this.#open) {
      if (offset === PR) this.#divider = value & 7
      if (offset === RLR) this.#reload = value & 0xFFF
    }
  }
}
