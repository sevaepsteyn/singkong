// The analogue-to-digital converter of the battery's chip, from the user manual of the sister chips (docs/sources.md [140]), chapter
// 15; the registers are in the same places in the BAT32G157's register list ([60]). As far as KingSong's program uses it: the
// program chooses an input, starts one conversion and waits for the flag of source 22.
// A conversion takes 45 periods of the converter's clock, which is the processor's divided by 32, 16, 8, 4, 2 or 1 (table
// 15-3). The result is 12 bits: the input as a part of the reference voltage. In the single setting the start bit clears itself.
// Inputs from 80 (hex) on are inside the chip: 80 its temperature sensor, 81 its reference voltage of 1.45 V.
// Not here (the run stops): scanning several inputs, and starts by other parts. Not here either: longer sampling, the "low
// current" speed, limits on the result, and the converter's own settling time.

import { Part } from './bus.js'

const START = 0x80, ON = 1, SINGLE = 8, SCAN = 0x80, PERIODS = 45

export class Converter extends Part {
  conversions = 0
  #bytes = new Uint8Array(0x20)  // the registers as bytes: mode 0 at 0, mode 1 at 2, trigger at 6, input at 8
  #result = 0
  #working = null

  // input(n): the level of input n, from 0 to 1 of the reference. signal(source): report an interrupt source
  constructor({ clock, signal, source, input }) { super(); Object.assign(this, { clock, signal, source, input }); this.#bytes[0x0B] = 0xFF }

  // Start a conversion, in place of one that is running
  #start() {
    if (this.#working) this.clock.cancel(this.#working)
    this.#working = null
    const mode = this.#bytes[0], divider = 32 >> Math.min(mode >> 3 & 7, 5)
    if (!(mode & START) || !(mode & ON)) return
    if (this.#bytes[2] & SCAN || this.#bytes[6] & 0xC0) throw new Error('the converter was set up in a way that is not modelled')
    this.#working = this.clock.after(PERIODS * divider, () => {
      this.#working = null; this.conversions++
      this.#result = Math.max(0, Math.min(4095, Math.floor(this.input(this.#bytes[8]) * 4096)))
      if (this.#bytes[2] & SINGLE) this.#bytes[0] &= ~START; else this.#start()
      this.signal(this.source)
    })
  }

  get(offset) {
    const b = this.#bytes
    return ((b[offset] | b[offset + 1] << 8) | (offset === 0x0C ? this.#result : b[offset + 2] | b[offset + 3] << 8) << 16) >>> 0
  }

  set(offset, value, mask) {
    let fresh = false
    for (let i = 0; i < 4; i++) if (mask >>> 8 * i & 0xFF) { this.#bytes[offset + i] = value >>> 8 * i; if (offset + i === 0 || offset + i === 8) fresh = true }
    if (fresh) this.#start()                              // a new start, a stop or another input all end a conversion that is running
  }
}
