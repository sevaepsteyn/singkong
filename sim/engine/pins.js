// One port of the chip's pins (16 of them), from the chip's manual (RM0008 Rev 21, chapter 9). Each pin has four setting bits:
// 4 is a floating input (the value after reset), 8 an input with a pull resistor, 0 analogue; 1 to 3 are outputs the program
// drives, 5 to 7 the same as open drain; 9 and above are outputs driven by another part of the chip.
//
// What is outside the chip sets a pin with drive(pin, level) and follows an output with watch(pin, run).
// Not here: the lock (the register only keeps its value), outputs of other parts (such a pin reads what is outside, else 1),
// and what an open-drain line does with several drivers.

import { Part } from './bus.js'

const CRL = 0x00, CRH = 0x04, IDR = 0x08, ODR = 0x0C, BSRR = 0x10, BRR = 0x14, LCKR = 0x18

export class Pins extends Part {
  #low; #high                    // the setting bits of pins 0-7 and 8-15
  #out = 0                       // the output data register
  #lock = 0
  #outside = new Array(16).fill(null)                    // what the board drives each pin to: 0, 1 or null for nothing
  #watchers = []                 // { pin, run, level }: each is told of every change
  #single = new Array(16).fill(null)                     // the watcher of each pin that has just one
  #watched = 0                   // one bit for each pin that somebody watches
  #moved = false                 // the board drove a pin since the watchers were last told: look at all of them next time
  #listeners = new Map()         // pin -> run: told when the board changes the pin

  // low, high: the two setting registers after reset, if not all floating inputs
  constructor({ low = 0x44444444, high = 0x44444444 } = {}) { super(); this.#low = low >>> 0; this.#high = high >>> 0 }

  // The four setting bits of a pin
  mode(pin) { return (pin < 8 ? this.#low : this.#high) >>> 4 * (pin & 7) & 15 }

  // Is the pin an output that the program drives through this port?
  #driven(pin) { const mode = this.mode(pin); return (mode & 3) !== 0 && mode < 8 }

  // The level on a pin, 0 or 1
  level(pin) {
    const mode = this.mode(pin), outside = this.#outside[pin], data = this.#out >>> pin & 1
    if (this.#driven(pin)) return mode & 4 && data ? outside ?? 1 : data          // open drain can only pull down
    if (outside !== null) return outside
    return mode === 8 ? data : mode & 3 ? 1 : 0             // a pull resistor follows the data bit; nothing connected reads 0
  }

  // The board drives a pin to 0 or 1, or lets go of it with null
  drive(pin, level) {
    const before = this.level(pin)
    this.#outside[pin] = level; this.#moved = true
    if (this.level(pin) !== before) this.#listeners.get(pin)?.(this.level(pin))
  }

  // Call run(level) whenever the board changes the level on this pin: the wiring to a part of the chip that uses the pin
  sense(pin, run) { this.#listeners.set(pin, run) }

  // Call run(level) whenever the program changes the level of this pin as an output
  watch(pin, run) { this.#watchers.push({ pin, run, level: this.#driven(pin) ? this.level(pin) : null }); this.#single[pin] = this.#watched >> pin & 1 ? null : this.#watchers.at(-1); this.#watched |= 1 << pin }

  // Tell the watchers whose pin has changed. pins: one bit for each pin that can have
  #tell(pins = 0xFFFF) {
    if (this.#moved) { pins = 0xFFFF; this.#moved = false }
    pins &= this.#watched
    if (pins === 0) return
    if ((pins & pins - 1) === 0) {                         // one pin, the usual case
      const watcher = this.#single[31 - Math.clz32(pins)]
      if (watcher !== null) {
        const mode = this.mode(watcher.pin), level = (mode & 3) === 0 || mode > 7 ? null : mode & 4 ? this.level(watcher.pin) : this.#out >>> watcher.pin & 1
        if (level !== watcher.level) { watcher.level = level; if (level !== null) watcher.run(level) }
        return
      }
    }
    for (const watcher of this.#watchers) {
      const { pin } = watcher
      if (!(pins >> pin & 1)) continue
      const level = this.#driven(pin) ? this.level(pin) : null
      if (level !== watcher.level) { watcher.level = level; if (level !== null) watcher.run(level) }
    }
  }

  // The program sets and clears output bits: a write to the "set and clear" register, or to the "clear" register with its value
  // in the high half. The display does this 190,000 times a second for its screen
  turn(value) {
    const before = this.#out, out = this.#out = (before & ~(value >>> 16) | value) & 0xFFFF
    if (out !== before || this.#moved) this.#tell(before ^ out)
  }

  get(offset) {
    switch (offset) {
      case CRL: return this.#low
      case CRH: return this.#high
      case IDR: { let levels = 0; for (let pin = 0; pin < 16; pin++) levels |= this.level(pin) << pin; return levels }
      case ODR: return this.#out
      case LCKR: return this.#lock
    }
    return 0
  }

  set(offset, value, mask) {
    const before = this.#out
    switch (offset) {
      case CRL: this.#low = (this.#low & ~mask | value) >>> 0; break
      case CRH: this.#high = (this.#high & ~mask | value) >>> 0; break
      case ODR: this.#out = (this.#out & ~mask | value) & 0xFFFF; break
      case BSRR: return this.turn(value)                     // low half sets, high half clears, set wins
      case BRR: return this.turn(value << 16)
      case LCKR: this.#lock = (this.#lock & ~mask | value) >>> 0; break
    }
    this.#tell(offset === CRL || offset === CRH ? 0xFFFF : before ^ this.#out)
  }
}
