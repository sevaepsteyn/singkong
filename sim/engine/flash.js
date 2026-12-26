// The chip's flash controller, from ST's flash programming manual (PM0075 Rev 2). The program's own flash is plain memory
// to read, but to change it the program must go through this part: unlock it with two keys, then either switch "program" on
// and write half-words to blank places, or name a page and start an erase. Each takes time, with "busy" set meanwhile.
//
// The processor core hands every write to a flash address to program(). The memory is the core's: read16() and load().
// The two times are not in that manual. They are made up inside the range remembered from the chip's datasheet, which was
// not opened: 40 to 70 millionths of a second for a half-word, 20 to 40 thousandths for a page.
// Not here: erasing everything, the option bytes, write protection, the interrupts, and the bus error that a refused write
// gives on the chip: here it is only counted. Wear is not modelled: a page can be erased any number of times.

import { Part } from './bus.js'

const ACR = 0x00, KEYR = 0x04, SR = 0x0C, CR = 0x10, AR = 0x14, WRPR = 0x20
const BSY = 1, PGERR = 4, EOP = 0x20, PG = 1, PER = 2, STRT = 0x40, LOCK = 0x80
const KEYS = [0x45670123, 0xCDEF89AB]

export class Flash extends Part {
  refused = 0                    // writes to flash that the controller did not accept
  #status = 0; #control = LOCK; #address = 0; #access = 0x30
  #keys = 0                      // how many of the two keys have been given
  #dead = false                  // a wrong key was given: locked until the chip restarts
  #busy = null

  // memory: read16(address) and load(address, bytes). hz: processor cycles a second. page: bytes in a page
  constructor({ clock, memory, hz, page = 0x800, write = 55e-6, erase = 30e-3 }) {
    super()
    this.clock = clock; this.memory = memory; this.page = page
    this.writeTime = Math.round(write * hz); this.eraseTime = Math.round(erase * hz)
  }

  // Be busy for this long, then do the work and set "done"
  #work(time, finish) { this.#busy = this.clock.after(time, () => { this.#busy = null; finish(); this.#status |= EOP }) }

  // The processor writes to a flash address
  program(address, size, value) {
    if (this.#busy || this.#control & LOCK || !(this.#control & PG) || size !== 2) { this.refused++; return }
    this.#address = address
    if (this.memory.read16(address) !== 0xFFFF && (value & 0xFFFF) !== 0) { this.#status |= PGERR; return }      // not blank
    this.#work(this.writeTime, () => this.memory.load(address, [value & 0xFF, value >> 8 & 0xFF]))
  }

  get(offset) {
    switch (offset) {
      case ACR: return this.#access
      case SR: return this.#status | (this.#busy ? BSY : 0)
      case CR: return this.#control
      case AR: return this.#address
      case WRPR: return 0xFFFFFFFF
    }
    return 0
  }

  set(offset, value, mask) {
    if (offset === ACR) { this.#access = (this.#access & ~mask | value) & 0x3F; return }
    if (offset === SR) { this.#status &= ~value; return }                              // a flag is cleared by writing 1 to it
    if (offset === KEYR) {
      if (this.#dead || !(this.#control & LOCK)) return
      if (value !== KEYS[this.#keys]) { this.#dead = true; this.#keys = 0; return }
      if (++this.#keys === 2) { this.#keys = 0; this.#control &= ~LOCK }
      return
    }
    if (this.#busy) return                                   // the registers cannot be written while it works
    if (offset === AR) { if (!(this.#control & LOCK)) this.#address = (this.#address & ~mask | value) >>> 0; return }
    if (offset !== CR || this.#control & LOCK) return
    const control = this.#control & ~mask | value
    this.#control = control & 0x1637 | (control & LOCK)      // "start" reads back as 0
    if (control & STRT && control & PER) {
      const first = (this.#address - this.#address % this.page) >>> 0
      this.#work(this.eraseTime, () => this.memory.load(first, new Uint8Array(this.page).fill(0xFF)))
    }
  }
}
