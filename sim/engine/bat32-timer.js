// Timer unit 1 of the battery's chip (the register list calls it TM81): eight channels, of which KingSong's program uses
// one as an interval timer. From the user manual of the sister chips (docs/sources.md [140]), chapter 6; same registers, same places [60].
// A channel counts down from its data register to 0 and starts again; its source asks once in (data + 1) counts (6.8.1). A new
// value counts from the next round on. Each channel chooses one of four clocks, each the processor's divided by a power of 2.
// With the lowest mode bit set, the source also asks at the start.
// Not here (the run stops): every other mode, counting outside edges, and channels split in two. The outputs only keep what is written.

import { Part } from './bus.js'

const COUNT = 0x00, MODE = 0x10, STATUS = 0x20, ON = 0x30, STOP = 0x34
// Where each channel's data register is: the first two and the others are apart
const DATA = [0x198, 0x19A, 0x1E4, 0x1E6, 0x1E8, 0x1EA, 0x1EC, 0x1EE]

export class Timer extends Part {
  #mode = new Uint16Array(8); #data = new Uint16Array(8)
  #clocks = 0
  #running = new Array(8).fill(null)                   // { event, end, counts, divider } of each channel that runs
  #other = new Map()             // the output registers

  // signal(source): report an interrupt source. sources: the eight channels' numbers
  constructor({ clock, signal, sources }) { super(); Object.assign(this, { clock, signal, sources }) }

  // Processor cycles in one count of a channel
  #divider(channel) {
    const c = this.#clocks
    return [1 << (c & 15), [2, 4, 16, 64][c >> 8 & 3], 1 << (c >> 4 & 15), [256, 1024, 4096, 16384][c >> 12 & 3]][this.#mode[channel] >> 14]
  }

  // Begin a round
  #round(channel) {
    const divider = this.#divider(channel), counts = this.#data[channel] + 1, end = this.clock.now + counts * divider
    this.#running[channel] = { divider, end, event: this.clock.at(end, () => { this.#round(channel); this.signal(this.sources[channel]) }) }
  }

  // Start or stop the channels in `bits`
  #switch(bits, on) {
    for (let channel = 0; channel < 8; channel++) if (bits >> channel & 1) {
      const was = this.#running[channel]
      if (!on) { if (was) this.clock.cancel(was.event); this.#running[channel] = null; continue }
      if (this.#mode[channel] & 0x3FFE) throw new Error(`a timer channel was set up in a way that is not modelled: ${this.#mode[channel].toString(16)}`)
      if (was) continue                                   // a start while it runs does nothing in this mode
      this.#round(channel)
      if (this.#mode[channel] & 1) this.signal(this.sources[channel])
    }
  }

  // One half-word register
  #read(offset) {
    if (offset < MODE) { const now = this.#running[offset >> 1]; return now ? Math.max(0, Math.ceil((now.end - this.clock.now) / now.divider) - 1) : 0xFFFF }
    if (offset < STATUS) return this.#mode[offset - MODE >> 1]
    if (offset < ON) return 0
    if (offset === ON) return this.#running.reduce((bits, now, n) => bits | (now ? 1 << n : 0), 0)
    if (offset === STOP + 2) return this.#clocks
    const channel = DATA.indexOf(offset)
    return channel >= 0 ? this.#data[channel] : this.#other.get(offset) ?? 0
  }

  #write(offset, value, mask) {
    const put = before => before & ~mask | value
    if (offset < MODE) return
    if (offset < STATUS) { const n = offset - MODE >> 1; this.#mode[n] = put(this.#mode[n]); return }
    if (offset === ON + 2) return this.#switch(value & 0xFF, true)
    if (offset === STOP) return this.#switch(value & 0xFF, false)
    if (offset === STOP + 2) { this.#clocks = put(this.#clocks); return }
    const channel = DATA.indexOf(offset)
    if (channel >= 0) this.#data[channel] = put(this.#data[channel]); else this.#other.set(offset, put(this.#other.get(offset) ?? 0))
  }

  get(offset) { return (this.#read(offset) | this.#read(offset + 2) << 16) >>> 0 }

  set(offset, value, mask) {
    if (mask & 0xFFFF) this.#write(offset, value & 0xFFFF, mask & 0xFFFF)
    if (mask >>> 16) this.#write(offset + 2, value >>> 16, mask >>> 16)
  }
}
