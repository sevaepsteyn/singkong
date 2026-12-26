// The chip's clock control (RCC) and its real-time clock (RTC), from the chip's manual (RM0008 Rev 21, chapters 7 and 18).
//
// Clock control: the program switches clock sources on, waits for each to report ready, multiplies one up and chooses it.
// Here a source is ready as soon as it is switched on; on the chip that takes from millionths of a second to, for the slow
// crystal, a second or so. A source that needs a crystal is ready only if the board has that crystal. The part also works
// out what the program's settings mean: the processor's speed and the speeds of the buses, the converters and the
// real-time clock. The rest of the simulator does not take its speeds from here yet: it is built for 72 MHz.
// Not here: the clock failure watch, the clock interrupts, and resetting other parts through this part's reset registers.
//
// Real-time clock: a divider and a 32-bit counter on the slow clock, usually set to count seconds, with flags and an
// interrupt for each second, for an alarm value and for overflow. A write is done at once here; on the chip it takes a
// few periods of the slow clock. The alarm's own second interrupt line is not here.

import { Part } from './bus.js'

const CR = 0x00, CFGR = 0x04, BDCR = 0x20, CSR = 0x24
const OWN = 8_000_000, SLOW_CRYSTAL = 32_768, SLOW_OWN = 40_000

export class Clocks extends Part {
  changed = null                 // called when a setting changes that the real-time clock depends on
  #r = new Uint32Array(10)

  // crystal: the board's main crystal in Hz, or 0 for none. slowCrystal: whether the board has the 32,768 Hz crystal
  constructor({ crystal, slowCrystal }) {
    super()
    this.crystal = crystal; this.slowCrystal = slowCrystal
    this.#r[CR >> 2] = 0x83; this.#r[0x14 >> 2] = 0x14; this.#r[CSR >> 2] = 0x0C000000
  }

  // Processor cycles a second, as the program has set the clocks
  hz() {
    const control = this.#r[CR >> 2], choice = this.#r[CFGR >> 2]
    if ((choice & 3) === 1) return this.crystal
    if ((choice & 3) !== 2) return OWN
    const from = choice & 0x10000 ? (choice & 0x20000 ? this.crystal / 2 : this.crystal) : OWN / 2
    const times = choice >>> 18 & 15
    return control & 1 << 24 ? from * Math.min(times + 2, 16) : 0
  }

  // Cycles a second of bus 1 (the half-speed one, as KingSong sets it) or bus 2
  busHz(n) {
    const choice = this.#r[CFGR >> 2], main = this.hz() >> [0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 6, 7, 8, 9][choice >>> 4 & 15]
    const divider = choice >>> (n === 1 ? 8 : 11) & 7
    return divider & 4 ? main >> (divider & 3) + 1 : main
  }

  // Cycles a second of the converters' clock: bus 2 divided by 2, 4, 6 or 8
  converterHz() { return this.busHz(2) / (2 * ((this.#r[CFGR >> 2] >>> 14 & 3) + 1)) }

  // Cycles a second of the real-time clock's clock, or 0 if it has none
  calendarHz() {
    const backup = this.get(BDCR)
    if (!(backup & 0x8000)) return 0
    switch (backup >>> 8 & 3) {
      case 1: return backup & 2 ? SLOW_CRYSTAL : 0
      case 2: return this.get(CSR) & 2 ? SLOW_OWN : 0
      case 3: return this.get(CR) & 1 << 17 ? this.crystal / 128 : 0
    }
    return 0
  }

  get(offset) {
    const value = this.#r[offset >> 2] ?? 0
    switch (offset) {
      // each "ready" bit sits one above its "on" bit; the crystal's only if there is a crystal
      case CR: return (value & ~0x02020002 | (value & (this.crystal ? 0x01010001 : 0x01000001)) << 1) >>> 0
      case CFGR: return (value & ~0xC | (value & 3) << 2) >>> 0
      case BDCR: return (value & ~2 | (this.slowCrystal ? (value & 1) << 1 : 0)) >>> 0
      case CSR: return (value & ~2 | (value & 1) << 1) >>> 0
    }
    return value
  }

  set(offset, value, mask) {
    const r = this.#r, i = offset >> 2
    if (i >= r.length) return
    r[i] = (r[i] & ~mask | value) >>> 0
    if (offset === BDCR && r[i] & 0x10000) r[i] = 0          // the backup reset bit
    if (offset === CSR && r[i] & 1 << 24) r[i] &= 1          // "remove flags"
    if (offset === CR || offset === BDCR || offset === CSR) this.changed?.()
  }
}

const CRH = 0x00, CRL = 0x04, PRLH = 0x08, PRLL = 0x0C, DIVH = 0x10, DIVL = 0x14, CNTH = 0x18, CNTL = 0x1C, ALRH = 0x20, ALRL = 0x24
const SECF = 1, ALRF = 2, OWF = 4, RSF = 8, CNF = 0x10, RTOFF = 0x20

export class Calendar extends Part {
  #enables = 0; #flags = 0; #setup = false
  #divider = 0x8000; #count = 0; #alarm = 0xFFFFFFFF          // the divider's value is one less than the periods it counts
  #event = null
  #from = 0                      // the time of the last count, or of the start
  #counts = 0                    // counts made since #from was set: keeps the times exact when a count is not a whole number of cycles
  #inStep = 0                    // the time from which "in step" reads as set again
  #rate = 0

  // irq: the interrupt number. hz: processor cycles a second. source(): cycles a second of the clock that feeds it, or 0
  constructor({ clock, system, irq, hz, source }) { super(); this.clock = clock; this.system = system; this.irq = irq; this.hz = hz; this.source = source }

  // The clock source or the divider may have changed: start timing afresh from now
  retime() {
    if (this.#event) this.clock.cancel(this.#event)
    this.#event = null; this.#rate = this.source(); this.#from = this.clock.now; this.#counts = 0
    if (this.#rate) this.#plan()
  }

  // Set the event for the next count. The k-th count since #from comes k x periods x hz / rate cycles after it, rounded
  #plan() {
    const time = this.#from + Math.round((this.#counts + 1) * (this.#divider + 1) * this.hz / this.#rate)
    this.#event = this.clock.at(Math.max(time, this.clock.now), () => {
      this.#counts++
      this.#count = (this.#count + 1) >>> 0
      this.#raise(SECF, 1)
      if (this.#count === 0) this.#raise(OWF, 4)
      if (this.#count === this.#alarm) this.#raise(ALRF, 2)
      this.#plan()
    })
  }

  // Set a flag, and ask for the interrupt if the program switched it on for this flag
  #raise(flag, enable) { this.#flags |= flag; if (this.#enables & enable) this.system.request(this.irq) }

  get(offset) {
    switch (offset) {
      case CRH: return this.#enables
      case CRL: return this.#flags | RTOFF | (this.#setup ? CNF : 0) | (this.#rate && this.clock.now >= this.#inStep ? RSF : 0)
      case DIVH: case DIVL: {                                // the divider on its way down to the next count
        if (!this.#rate) return 0
        const last = this.#from + Math.round(this.#counts * (this.#divider + 1) * this.hz / this.#rate)
        const left = this.#divider - Math.floor((this.clock.now - last) * this.#rate / this.hz)
        return offset === DIVH ? left >>> 16 & 15 : left & 0xFFFF
      }
      case CNTH: return this.#count >>> 16
      case CNTL: return this.#count & 0xFFFF
    }
    return 0                                                 // the divider's setting and the alarm cannot be read back
  }

  set(offset, value, mask) {
    const half = (whole, high) => (high ? (whole & 0xFFFF | value << 16) : (whole & ~0xFFFF | value & 0xFFFF)) >>> 0
    if (offset === CRH) { this.#enables = value & 7; return }
    if (offset === CRL) {
      this.#flags &= value | ~mask                           // the flags are cleared by writing 0
      if (!(value & RSF) && mask & RSF) this.#inStep = this.clock.now + (this.#rate ? Math.ceil(this.hz / this.#rate) : 0)
      const was = this.#setup
      this.#setup = (value & CNF) !== 0
      if (was && !this.#setup) this.retime()                 // leaving set-up mode: the new values count from now
      return
    }
    if (!this.#setup) return
    switch (offset) {
      case PRLH: this.#divider = half(this.#divider, true) & 0xFFFFF; break
      case PRLL: this.#divider = half(this.#divider, false); break
      case CNTH: this.#count = half(this.#count, true); break
      case CNTL: this.#count = half(this.#count, false); break
      case ALRH: this.#alarm = half(this.#alarm, true); break
      case ALRL: this.#alarm = half(this.#alarm, false); break
    }
  }
}
