// The transfer controller of the battery's chip, which the maker calls DMA: it moves data when an interrupt source asks, in
// place of the processor. From the user manual of the sister chips (docs/sources.md [140]), chapter 24. Its whole description of a
// transfer lies in RAM, at an address the program gives: first a byte for each of 40 entries that says which of 40 blocks it
// uses, then from +40 (hex) the blocks, 16 bytes each: settings, how many units each time, how many times left, how many to start
// again with, from, to. After each time the block in RAM is brought up to date.
// An entry that is switched on takes the source's request and the processor hears nothing of it. The last time is different:
// the entry is switched off and the source's interrupt is asked for (24.4.1).
// Three things are not in that manual, as the sister chips do not have them:
//   which entry belongs to which source: from the maker's driver code for this chip ([60]); it is another order;
//   the two registers with which the program itself asks for a transfer: only their names are known ([60]). KingSong's program
//   writes F1 to the first, one bit for the entry to the second, then 0 to the first. Made up from that: the second register
//   takes a bit only while the first holds F1, and the transfer is then as if the source had asked.
// Not here (the run stops): repeat mode, chains of blocks, FIFO. A transfer takes no time.

import { Part } from './bus.js'

const ENABLE = 0x00, TABLE = 0x08, GUARD = 0x0C, ASK = 0x10, KEY = 0xF1
// Entry -> interrupt source, for the parts that are modelled: the converter, and the three serial units' "sent" and "received"
const SOURCES = new Map([[10, 22], [11, 7], [12, 8], [13, 10], [14, 11], [15, 13], [16, 14]])

export class Transfers extends Part {
  moves = 0                      // transfers made
  #on = [0, 0]                   // the entries that are switched on, 32 in a word
  #table = 0; #guard = 0
  #entries = new Map([...SOURCES].map(([entry, source]) => [source, entry]))

  // bus: where the data is moved. raise(source): ask for a source's interrupt
  constructor({ bus, raise }) { super(); this.bus = bus; this.raise = raise }

  // A source's moment has come: move its data if its entry is switched on, else ask for its interrupt
  signal(source) {
    const entry = this.#entries.get(source)
    if (entry === undefined || !this.#move(entry)) this.raise(source)
  }

  // One request for an entry. Returns false if it is not switched on
  #move(entry) {
    const word = entry >> 5, bit = 1 << (entry & 31), { bus } = this
    if (!(this.#on[word] & bit)) return false
    const block = this.#table + 0x40 + 16 * bus.fetch(this.#table + entry, 1), settings = bus.fetch(block, 2), size = 1 << (settings >> 6 & 3)
    if (settings & 0x111 || size > 4) throw new Error(`transfer entry ${entry} has settings that are not modelled: ${settings.toString(16)}`)
    let from = bus.fetch(block + 8, 4), to = bus.fetch(block + 12, 4)
    const left = bus.fetch(block + 4, 2) - 1 & 0xFFFF, last = left === 0
    if (last) this.#on[word] &= ~bit
    const units = bus.fetch(block + 2, 2), moved = []
    for (let i = 0; i < units; i++) {
      moved.push([to, bus.fetch(from, size)])
      if (settings & 4) from += size
      if (settings & 8) to += size
    }
    bus.store(block + 4, 2, left); bus.store(block + 8, 4, from >>> 0); bus.store(block + 12, 4, to >>> 0)
    for (const [address, value] of moved) bus.store(address, size, value)               // last, as the write may set the next request going
    this.moves++
    if (last) this.raise(SOURCES.get(entry))
    return true
  }

  get(offset) {
    if (offset < ENABLE + 8) return this.#on[offset >> 2] >>> 0
    return offset === TABLE ? this.#table : offset === GUARD ? this.#guard : 0
  }

  set(offset, value, mask) {
    if (offset < ENABLE + 8) { this.#on[offset >> 2] = this.#on[offset >> 2] & ~mask | value; return }
    if (offset === TABLE) this.#table = (value & ~0x3FF) >>> 0                          // the lowest ten bits do not count
    if (offset === GUARD) this.#guard = value & 0xFF
    if (offset >= ASK && offset < ASK + 8 && this.#guard === KEY) {
      for (let b = 0; b < 32; b++) if (value >>> b & 1 && SOURCES.has((offset - ASK) * 8 + b)) this.#move((offset - ASK) * 8 + b)
    }
  }
}
