// A transfer controller of the chip (DMA): it copies between a register of another part and memory each time that part asks,
// without the program's help. Each channel has a register address, a memory address and a count. The chip has two controllers,
// of 7 and 5 channels. It follows the chip's manual (RM0008 Rev 21, chapter 13).
//
// A copy happens at once when asked for; on the chip it takes a few processor cycles. Not here: copying from memory to
// memory, and the error flag: an address with nothing behind it is the simulator's error, not the program's.

import { Part } from './bus.js'

const IFCR = 0x04, FIRST = 0x08, EACH = 20
const EN = 1, TCIE = 2, HTIE = 4, DIR = 0x10, CIRC = 0x20, PINC = 0x40, MINC = 0x80
const TCIF = 2, HTIF = 4

export class Transfers extends Part {
  enabled = null                 // called with a channel's number when the program switches it on
  // For a part that works ahead of the clock on a channel's copies (feed.js): before() is called ahead of every use of a
  // register here, so that the part can bring the channel up to date, and changed() after every write
  before = null
  changed = null
  #channels
  #flags = 0

  // irqs: the interrupt number of each channel, in order. bus: where to fetch and store
  constructor({ system, bus, irqs }) {
    super()
    this.system = system; this.bus = bus; this.irqs = irqs
    this.#channels = irqs.map(() => ({ control: 0, count: 0, whole: 0, register: 0, memory: 0, done: 0 }))
  }

  // A part asks channel n (from 1) for one copy. Returns false if the channel is off or has finished
  request(n) {
    const c = this.#channels[n - 1]
    if (!(c.control & EN) || c.count === 0) return false
    const near = 1 << (c.control >> 8 & 3), far = 1 << (c.control >> 10 & 3)              // bytes for the register and for memory
    const register = c.register + (c.control & PINC ? c.done * near : 0), memory = c.memory + (c.control & MINC ? c.done * far : 0)
    // The counting is done before the value is moved: storing it can make the part ask again at once
    const out = (c.control & DIR) !== 0
    c.done++; c.count--
    const shift = 4 * (n - 1)
    if (c.count === c.whole >> 1) { this.#flags |= HTIF << shift; if (c.control & HTIE) this.system.request(this.irqs[n - 1]) }
    if (c.count === 0) {
      this.#flags |= TCIF << shift
      if (c.control & TCIE) this.system.request(this.irqs[n - 1])
      if (c.control & CIRC) { c.count = c.whole; c.done = 0 }
    }
    if (out) this.bus.store(register, near, this.bus.fetch(memory, far))
    else this.bus.store(memory, far, this.bus.fetch(register, near))
    return true
  }

  // Channel n (from 1) as it stands, to look at and not to change: control, count (copies left), whole (the count written),
  // register, memory, done (copies made in this round)
  channel(n) { return this.#channels[n - 1] }

  // How many copies channel n can make from now on with nothing to tell: no flag, no interrupt, no going round
  quiet(n) { const c = this.#channels[n - 1], half = c.whole >> 1; return c.control & EN ? (c.count > half ? c.count - half : c.count) - 1 : 0 }

  // Count this many copies of channel n as made, no more than quiet(n): the caller has moved the values itself
  skip(n, copies) { const c = this.#channels[n - 1]; c.done += copies; c.count -= copies }

  get(offset) {
    if (this.before !== null) this.before()
    if (offset === 0) {                                      // the flags, with "any" for each channel that has one set
      let flags = this.#flags
      for (let n = 0; n < this.#channels.length; n++) if (flags >>> 4 * n & 0xE) flags |= 1 << 4 * n
      return flags >>> 0
    }
    const c = this.#channels[Math.floor((offset - FIRST) / EACH)]
    if (offset < FIRST || !c) return 0
    return [c.control, c.count, c.register, c.memory][(offset - FIRST) % EACH >> 2] ?? 0
  }

  set(offset, value, mask) {
    if (this.before === null) return this.#write(offset, value, mask)
    this.before(); this.#write(offset, value, mask); this.changed?.()
  }

  #write(offset, value, mask) {
    if (offset === IFCR) {                                   // a 1 clears that flag; "any" clears all of its channel
      for (let n = 0; n < this.#channels.length; n++) if (value >>> 4 * n & 1) value |= 0xE << 4 * n
      this.#flags &= ~value
      return
    }
    const c = this.#channels[Math.floor((offset - FIRST) / EACH)]
    if (offset < FIRST || !c) return
    const merge = old => (old & ~mask | value) >>> 0
    switch ((offset - FIRST) % EACH >> 2) {
      case 0: {
        const was = c.control & EN
        c.control = merge(c.control) & 0x7FFF
        if (!was && c.control & EN) { c.done = 0; this.enabled?.(Math.floor((offset - FIRST) / EACH) + 1) }       // switched on: start from the first place
        break
      }
      case 1: if (!(c.control & EN)) c.count = c.whole = merge(c.count) & 0xFFFF; break      // only while the channel is off
      case 2: if (!(c.control & EN)) c.register = merge(c.register); break
      case 3: if (!(c.control & EN)) c.memory = merge(c.memory); break
    }
  }
}
