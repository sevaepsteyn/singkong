// Speed: lets a timer whose every period takes its next compare values from memory, through a transfer channel, work ahead
// of the clock (timer.js, "Speed"). KingSong's display drives its light strips so: 719,000 periods a second on each of two
// timers, each period one or three bytes from a buffer in RAM.
//
// The timer asks ahead() how many periods it may leave for later. The answer is as many as pass before the channel has
// anything to say that cannot wait (the end of its round, or the half-way interrupt), and no more than `window`,
// if one is set. For those
// periods the bytes the channel will read are fenced in the processor's RAM (core.js): a write there, by the program or by
// another transfer, first makes the timer work out every period up to that moment, so each period reads what it would
// have read. A use of the channel's own registers does the same, and a write to them makes the timer ask again.
// Not covered, and then the answer is 0 and the timer keeps to one event a period: a channel that copies from the register
// to memory or steps through registers, a buffer outside RAM, and transfers that could reach anything but the timer's
// compare values 2 to 4.
// One case is decided here and not by the order of events: if another part's transfer writes into the buffer in the very
// cycle of a period, the period reads first. No program of KingSong's does that.


const RAM = 0x20000000, FENCE = 6                   // a fence over RAM is in pieces of 64 bytes: see core.js
const EN = 1, TCIE = 2, HTIE = 4, DIR = 0x10, CIRC = 0x20, PINC = 0x40, MINC = 0x80
const IDLE = 4096                                    // periods to leave for later while the channel copies nothing

export class Feed {
  #marked = null                 // the pieces of the fence that are ours now: [first, last], or null
  // For plain(): what ahead() found. each: copies in a period, 0 if plain() cannot serve. offset: the timer register they
  // are written to. mask: the bits of it one copy writes. at: where in `bytes` (the processor's RAM) the next copy is read
  each = 0; offset = 0; mask = 0; at = 0

  // timer: the timer. transfers, channel: the transfer controller and the number of the channel the timer's requests go to.
  // fence: the processor's fence over RAM, one count for each piece. bytes: that RAM. window: the most periods to leave for later
  constructor({ timer, transfers, channel, fence, bytes, window = Infinity }) {
    this.timer = timer; this.transfers = transfers; this.channel = channel; this.fence = fence; this.window = window
    this.bytes = bytes
    timer.coast = this
  }

  // How many periods of the timer, from its next on, may be worked out late? The bytes they will read are fenced
  ahead(timer) {
    this.clear(); this.each = 0
    const c = this.transfers.channel(this.channel), control = c.control
    if (!(control & EN) || c.count === 0) return IDLE         // nothing is copied, whatever the timer asks
    const offset = c.register - timer.base
    if (!(control & DIR) || control & PINC || c.register & 3 || offset < 0 || offset >= 0x400) return 0
    const each = timer.burst(offset)
    if (each === 0) return 0
    const half = c.whole >> 1
    let periods = Math.min(this.window, Math.ceil(c.count / each))
    if (control & HTIE && c.count > half) periods = Math.min(periods, Math.ceil((c.count - half) / each))
    if (periods < 2) return periods
    // The bytes those periods read; all of the buffer if the last of them goes round to its start
    const far = 1 << (control >> 10 & 3), copies = periods * each
    let first = c.memory, end = c.memory + far
    if (control & MINC) {
      if (copies > c.count) end = c.memory + c.whole * far
      else { first = c.memory + c.done * far; end = first + copies * far }
    }
    if (first < RAM || end > RAM + (this.fence.length << FENCE)) return 0
    // A write of up to four bytes that starts just before a piece reaches into it
    this.#marked = [Math.max(0, first - RAM - 3) >>> FENCE, (end - 1 - RAM) >>> FENCE]
    for (let i = this.#marked[0]; i <= this.#marked[1]; i++) this.fence[i]++
    // plain() serves the usual kind: single bytes, one after the other
    if (control & MINC && far === 1) { this.each = each; this.offset = offset; this.mask = (control >> 8 & 3) === 2 ? 0xFFFFFFFF : (1 << (8 << (control >> 8 & 3))) - 1 }
    return periods
  }

  // Of the next `periods` periods the timer left for later, how many from the first on are plain: their copies only move a
  // byte each and count? Those copies are counted as made here; the timer takes the bytes itself, from bytes[at] on
  plain(periods) {
    if (this.each === 0) return 0
    const run = Math.min(periods, Math.floor(this.transfers.quiet(this.channel) / this.each))
    if (run < 1) return 0
    const c = this.transfers.channel(this.channel)
    this.at = c.memory - RAM + c.done
    this.transfers.skip(this.channel, run * this.each)
    return run
  }

  // Would the next `periods` periods read any of these `size` bytes of RAM, from offset `o` on? In doubt, yes
  reads(o, size, periods) {
    const c = this.transfers.channel(this.channel), copies = periods * this.each
    if (this.each === 0 || copies > c.count) return true
    const first = c.memory - RAM + c.done
    return o < first + copies && o + size > first
  }

  // Is any of these pieces of the fence ours?
  covers(first, last) { const m = this.#marked; return m !== null && first <= m[1] && last >= m[0] }

  // Take our pieces of the fence away
  clear() {
    if (this.#marked === null) return
    for (let i = this.#marked[0]; i <= this.#marked[1]; i++) this.fence[i]--
    this.#marked = null
  }
}

// The display's converter, whose results all go to one place in RAM (converter.js, "The display's converter"): puts off its
// measurements until something looks. The place is marked for reads (core.glass) and for writes (core.fence)
class Drip {
  #marked = null                 // the pieces marked now: [first, last], or null
  first = 0; end = 0             // while they are: the bytes the transfer writes, as offsets into RAM. Else no bytes at all

  constructor({ converter, transfers, channel, core }) { this.converter = converter; this.transfers = transfers; this.channel = channel; this.core = core; converter.coast = this }

  // Only a transfer that goes round and round from the converter's result into RAM, with no interrupt, and not into the
  // buffer of a transfer that goes out
  may() {
    const c = this.transfers.channel(this.channel), { control } = c
    if ((control & (EN | TCIE | HTIE | DIR | CIRC | PINC)) !== (EN | CIRC) || c.whole === 0 || c.register !== this.converter.base + 0x4C) return false
    const [first, end] = this.#place()
    if (first < RAM || end > RAM + this.core.ram.byteLength) return false
    for (let n = 1; n <= this.transfers.irqs.length; n++) {
      const o = this.transfers.channel(n)
      if (o.control & EN && o.control & DIR && o.memory < end && first < o.memory + (o.whole << (o.control >> 10 & 3))) return false
    }
    return true
  }

  // The bytes of RAM that the transfer writes: [first, end]
  #place() { const c = this.transfers.channel(this.channel), far = 1 << (c.control >> 10 & 3); return [c.memory, c.memory + (c.control & MINC ? c.whole : 1) * far] }

  // Of n results owed, the last round of the transfer and what is over: the rounds before it leave nothing
  least(n) { const { whole } = this.transfers.channel(this.channel); return n <= whole ? n : whole + n % whole }

  hold() {
    const [first, end] = this.#place()
    this.first = first - RAM; this.end = end - RAM
    this.#marked = [Math.max(0, first - RAM - 3) >>> FENCE, (end - 1 - RAM) >>> FENCE]
    for (let i = this.#marked[0]; i <= this.#marked[1]; i++) { this.core.fence[i]++; this.core.glass[i]++ }
  }

  release() { for (let i = this.#marked[0]; i <= this.#marked[1]; i++) { this.core.fence[i]--; this.core.glass[i]-- } this.#marked = null; this.first = this.end = 0 }
}

// Join feeds to their machine: its processor's fence, and the transfer controller's hooks. Returns the feeds, with
// `hits`, the number of writes that met the fence, on the array. drip: { converter, channel }, a converter whose results
// may be put off
export function feeds(machine, transfers, wiring, window, drip = null) {
  const core = machine.core, clock = machine.clock
  const fence = core.fence = new Uint8Array(core.ram.byteLength >>> FENCE)
  const all = wiring.map(([timer, channel]) => new Feed({ timer, transfers, channel, fence, bytes: new Uint8Array(core.ram.buffer), window }))
  all.hits = 0
  const converter = drip?.converter ?? null
  let held = null
  if (converter) {
    core.glass = new Uint8Array(core.ram.byteLength >>> FENCE)
    held = new Drip({ ...drip, transfers, core })
    // The program's own variables lie next to the converter's result, in the same 64 bytes: a look at those is none at the result
    core.looked = (o, size) => { if (o < held.end && o + size > held.first) converter.settle(Math.max(clock.now, machine.start + (core.steps - 1) * machine.cycles)) }
    // At the end of a run RAM is as it should be: anyone may look at it, and the sound may change. Without power it is over
    machine.rested = cut => { converter.settle(clock.now); if (cut) converter.halt() }
  }
  // A period that has passed but is not worked out must read what was there before a write; a period still to come reads
  // what the write brings, and nothing need be done
  // A write to fenced RAM: by an instruction, which began at the time worked out here, or by a transfer, at the clock's time
  core.fenced = (o, size) => {
    all.hits++
    if (held !== null && o < held.end && o + size > held.first) converter.settle(Math.max(clock.now, machine.start + (core.steps - 1) * machine.cycles))
    const piece = o >>> FENCE, last = o + size - 1 >>> FENCE
    let ours = false
    for (const feed of all) if (feed.covers(piece, last)) ours = true
    if (!ours) return
    const time = Math.max(clock.now, machine.start + (core.steps - 1) * machine.cycles)
    for (const feed of all) {
      const owed = feed.timer.owed(time)
      if (owed > 0 && feed.reads(o, size, owed)) feed.timer.catchUp(time)
    }
  }
  // May these bytes be written, all of them, up to the instruction with this number, with nobody told? strips.js asks
  core.free = (o, size, steps) => {
    const time = machine.start + steps * machine.cycles
    for (const feed of all) { const owed = feed.timer.owed(time); if (owed > 0 && feed.reads(o, size, owed)) return false }
    if (core.glass !== null) for (let i = o >>> FENCE; i <= o + size - 1 >>> FENCE; i++) if (core.glass[i] !== 0) return false
    return true
  }
  transfers.before = () => { for (const feed of all) feed.timer.catchUp(clock.now); converter?.settle(clock.now) }
  transfers.changed = () => { for (const feed of all) feed.timer.recoast(); converter?.recoast() }
  return all
}
