// The system block of the chip (addresses E000E000 to E000EFFF): the interrupt controller, the system tick and a few control
// registers. It decides which interrupt comes next, by ARM's rules for the Cortex-M3:
//   - an interrupt must be asked for ("pending") and, for the chip's own interrupts, switched on;
//   - each has a priority, where the lower number is more urgent; this chip keeps only the top four bits of it;
//   - a handler that is running is interrupted only by something more urgent than every handler now running;
//   - the processor's three mask registers hold interrupts back;
//   - with "priority grouping", only the upper part of the priority counts for interrupting; the rest only orders requests.
// The Cortex-M0+ of the battery's chip, with { small: true }, is simpler (ARM's user guide for it, docs/sources.md [63], sections
// 2.3.5, 4.2 and 4.3): four levels of urgency, from the top two bits; no priority grouping; 32 interrupts; and of the masks only PRIMASK.
// Not here: faults and the non-maskable interrupt. An interrupt is asked for once and forgotten when taken; a part of the chip
// that still wants it must ask again.
//
// Interrupts are numbered as ARM does: 11 supervisor call, 14 task switch (PendSV), 15 tick, and 16 + n for the chip's interrupt n.

export const SVCALL = 11, PENDSV = 14, TICK = 15, IRQ = 16
const COUNT = IRQ + 240                              // number of interrupts
const KEPT = 0xF0, KEPT_SMALL = 0xC0                 // the priority bits an STM32F103 has, and a Cortex-M0+
const BASE = 0xE000E000
// Registers of this block that a Cortex-M0+ does not have: interrupts from 32 on, the list of running handlers, and the first
// system priority register
const MISSING = o => (o >= 0x104 && o < 0x180) || (o >= 0x184 && o < 0x200) || (o >= 0x204 && o < 0x280) || (o >= 0x284 && o < 0x400) || (o >= 0x420 && o < 0x500) || o === 0xD18

// Take a number out of a short list; it is most often the last
function drop(list, n) { const last = list.pop(); if (last !== n) list[list.indexOf(n)] = last }

export class System {
  resetAsked = false                                 // the program asked for a restart of the chip
  // For a chip whose parts hold an interrupt's line up until the program has dealt with it: line(n) tells whether the line of the chip's
  // interrupt n is up. Then the interrupt comes again on return from its handler, and its request cannot be cleared (ARM's guide [63],
  // section 4.2.6). null: an interrupt is asked for once, as above
  line = null
  #priority = new Uint8Array(COUNT)
  #pending = new Uint8Array(COUNT)
  #waiting = 0                                       // how many are pending: most of the time none, and then there is nothing to work out
  #on = new Uint8Array(COUNT).fill(1, 0, IRQ)        // the processor's own interrupts cannot be switched off
  #active = new Uint8Array(COUNT)
  #asked = []                                        // the interrupts whose #pending is 1
  #handling = []                                     // the interrupts whose #active is 1: seldom more than two
  #group = 0xFF                                      // the bits of a priority that count for interrupting a handler
  #grouping = 0
  #other = new Map()                                 // registers with no effect here: they keep what was written
  #tick = { control: 0, reload: 0, flag: 0, start: 0, frozen: 0, event: null }

  // small: the block of a Cortex-M0+ and not of a Cortex-M3
  constructor(clock, core, { small = false } = {}) {
    this.clock = clock; this.core = core; this.small = small; this.kept = small ? KEPT_SMALL : KEPT
    // the two registers that say what the processor is and how it behaves; the guide's values (table 4-9). Not given for the Cortex-M3: no program here reads them
    if (small) { this.#other.set(BASE + 0xD00, 0x410CC601); this.#other.set(BASE + 0xD14, 0x204) }
  }

  // ---- which interrupt is next --------------------------------------------------------------------------------------

  // A part of the chip asks for its interrupt n
  request(n) { this.#pend(IRQ + n, 1); this.core.attention = true }

  // Set or clear one request, and keep the count of requests right
  #pend(n, value) {
    this.#stale = true
    if (this.#pending[n] === value) return
    this.#pending[n] = value; this.#waiting += value ? 1 : -1
    if (value) this.#asked.push(n); else drop(this.#asked, n)
  }

  // The answers of the two searches below are asked for far more often than they change. So they are kept, and worked out again only after a request, a switch, a priority or a running handler has changed
  #stale = true
  #kept = 0                                          // the kept answer of #best()
  #running = 256                                     // the kept priority of the most urgent handler that is running, or 256

  // Work the two kept answers out again
  #refresh() {
    let best = 0, running = 256
    for (const n of this.#asked) {                           // of two that are as urgent, the lower number comes first
      if (this.#on[n] && (best === 0 || this.#priority[n] < this.#priority[best] || (this.#priority[n] === this.#priority[best] && n < best))) best = n
    }
    for (const n of this.#handling) if ((this.#priority[n] & this.#group) < running) running = this.#priority[n] & this.#group
    this.#kept = best; this.#running = running; this.#stale = false
  }

  // The most urgent interrupt that is asked for and switched on, or 0
  #best() { if (this.#stale) this.#refresh(); return this.#kept }

  // The interrupt the processor must take now, or 0 if none may interrupt what is running
  next() {
    if (this.#waiting === 0) return 0                // nothing is asked for: the usual case, and no need to work anything out
    const core = this.core, best = this.#best()
    if (best === 0 || core.primask || core.faultmask) return 0
    let running = this.#running
    if (core.basepri && (core.basepri & this.#group) < running) running = core.basepri & this.#group
    return (this.#priority[best] & this.#group) < running ? best : 0
  }

  // Would the most urgent request end a "wait for interrupt"? As next(), but the mask that holds back every interrupt
  // (PRIMASK) does not count: the processor wakes and goes on without starting the handler. ARM's rule, from memory of the ARMv7-M manual, which was not opened for this
  wakes() {
    if (this.#waiting === 0) return false
    const core = this.core, best = this.#best()
    if (best === 0) return false
    let running = this.#running
    if (core.basepri && (core.basepri & this.#group) < running) running = core.basepri & this.#group
    return (this.#priority[best] & this.#group) < running
  }

  // The processor started the handler of interrupt n
  entered(n) { this.#pend(n, 0); if (!this.#active[n]) { this.#active[n] = 1; this.#handling.push(n) } this.core.attention = true }

  // The processor returned from the handler of interrupt n
  returned(n) {
    if (this.#active[n]) { this.#active[n] = 0; drop(this.#handling, n) }
    this.#stale = true
    if (this.line !== null && n >= IRQ && this.line(n - IRQ)) this.#pend(n, 1)
    this.core.attention = true
  }

  // ---- registers ----------------------------------------------------------------------------------------------------

  read(address, size) {
    const shift = (address & 3) * 8
    return (this.#word((address & ~3) >>> 0) >>> shift & (size === 4 ? 0xFFFFFFFF : (1 << size * 8) - 1)) >>> 0
  }

  write(address, size, value) {
    const shift = (address & 3) * 8, mask = (size === 4 ? 0xFFFFFFFF : (1 << size * 8) - 1) << shift >>> 0
    this.#store((address & ~3) >>> 0, value << shift >>> 0, mask)
    this.#stale = true; this.core.attention = true
  }

  // 32 flags of one kind, starting at interrupt `from`, as a word
  #flags(list, from) { let word = 0; for (let b = 0; b < 32; b++) if (list[from + b]) word |= 1 << b; return word >>> 0 }

  // Four priorities, starting at interrupt `from`, as a word
  #priorities(from) { let word = 0; for (let b = 0; b < 4; b++) word |= this.#priority[from + b] << b * 8; return word >>> 0 }

  // The value of the register at this word address
  #word(a) {
    const o = a - BASE
    if (this.small && MISSING(o)) return 0
    if (o >= 0x100 && o < 0x120) return this.#flags(this.#on, IRQ + (o - 0x100) * 8)
    if (o >= 0x180 && o < 0x1A0) return this.#flags(this.#on, IRQ + (o - 0x180) * 8)
    if (o >= 0x200 && o < 0x220) return this.#flags(this.#pending, IRQ + (o - 0x200) * 8)
    if (o >= 0x280 && o < 0x2A0) return this.#flags(this.#pending, IRQ + (o - 0x280) * 8)
    if (o >= 0x300 && o < 0x320) return this.#flags(this.#active, IRQ + (o - 0x300) * 8)
    if (o >= 0x400 && o < 0x4F0) return this.#priorities(IRQ + o - 0x400)
    if (o >= 0xD18 && o < 0xD24) return this.#priorities(4 + o - 0xD18)
    const tick = this.#tick
    switch (o) {
      case 0x010: { const value = tick.control | tick.flag << 16; tick.flag = 0; return value }
      case 0x014: return tick.reload
      case 0x018: return this.#count()
      case 0xD04: {                                  // interrupt control and state
        const best = this.#best()
        let active = 0, outside = 0
        for (let n = 1; n < COUNT; n++) { active += this.#active[n]; if (n >= IRQ && this.#pending[n]) outside = 1 }
        return (this.#pending[PENDSV] << 28 | this.#pending[TICK] << 26 | outside << 22 | best << 12 | (active <= 1 ? 1 : 0) << 11 | this.core.ipsr) >>> 0
      }
      case 0xD08: return this.core.vtor >>> 0
      case 0xD0C: return (0xFA050000 | this.#grouping << 8) >>> 0
    }
    return this.#other.get(a) ?? 0
  }

  // Write the bits under `mask` of the register at this word address. `value` has the written bits in place and 0 elsewhere
  #store(a, value, mask) {
    const o = a - BASE
    if (this.small && (MISSING(o) || o === 0xD00 || o === 0xD14)) return
    const each = (from, act) => { for (let b = 0; b < 32; b++) if (value >>> b & 1) act(from + b) }
    if (o >= 0x100 && o < 0x120) return each(IRQ + (o - 0x100) * 8, n => { this.#on[n] = 1 })
    if (o >= 0x180 && o < 0x1A0) return each(IRQ + (o - 0x180) * 8, n => { this.#on[n] = 0 })
    if (o >= 0x200 && o < 0x220) return each(IRQ + (o - 0x200) * 8, n => this.#pend(n, 1))
    if (o >= 0x280 && o < 0x2A0) return each(IRQ + (o - 0x280) * 8, n => { if (this.line === null || !this.line(n - IRQ)) this.#pend(n, 0) })
    if ((o >= 0x400 && o < 0x4F0) || (o >= 0xD18 && o < 0xD24)) {
      const from = o >= 0xD18 ? 4 + o - 0xD18 : IRQ + o - 0x400
      for (let b = 0; b < 4; b++) if (mask >>> b * 8 & 0xFF) this.#priority[from + b] = value >>> b * 8 & this.kept
      return
    }
    const tick = this.#tick
    switch (o) {
      case 0x010: {
        const was = tick.control & 1
        if (was && !(value & 1)) { tick.frozen = this.#count(); this.clock.cancel(tick.event); tick.event = null }
        tick.control = value & 7
        if (!was && value & 1) this.#restart()
        return
      }
      case 0x014: tick.reload = value & 0xFFFFFF; return
      case 0x018: tick.flag = 0; tick.frozen = 0; if (tick.control & 1) this.#restart(); return      // any write clears the count
      case 0xD04:
        if (value & 1 << 28) this.#pend(PENDSV, 1)
        if (value & 1 << 27) this.#pend(PENDSV, 0)
        if (value & 1 << 26) this.#pend(TICK, 1)
        if (value & 1 << 25) this.#pend(TICK, 0)
        return
      case 0xD08: this.core.vtor = value; return
      case 0xD0C:
        if (value >>> 16 !== 0x05FA) return           // needs its key
        if (!this.small) this.#grouping = value >>> 8 & 7, this.#group = 0xFF << (this.#grouping + 1) & 0xFF
        if (value & 4) this.resetAsked = true
        return
    }
    this.#other.set(a, (this.#other.get(a) ?? 0) & ~mask | value)
  }

  // ---- the tick -----------------------------------------------------------------------------------------------------

  // The tick's count now. It goes from the reload value down to 0, one a cycle, then starts again
  #count() {
    const tick = this.#tick
    return tick.control & 1 && tick.reload ? tick.reload - (this.clock.now - tick.start) % (tick.reload + 1) : tick.frozen
  }

  // Begin a new count-down from the reload value, and set the event for its end
  #restart() {
    const tick = this.#tick
    if (tick.event) this.clock.cancel(tick.event)
    tick.event = null; tick.start = this.clock.now
    if (!tick.reload) return                          // a reload value of 0 stops the tick
    tick.event = this.clock.after(tick.reload + 1, () => {
      tick.flag = 1
      if (tick.control & 2) { this.#pend(TICK, 1); this.core.attention = true }
      this.#restart()
    })
  }
}
