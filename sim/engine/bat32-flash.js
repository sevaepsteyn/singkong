// The flash controller of the battery's chip and its second flash, the "data flash", where the program keeps its settings.
// The steps are from the sister chips' user manual (docs/sources.md [140]), chapter 35: open the protection, name the kind of work in
// two registers, write to the place itself, wait for "finished", clear it. The times are from the BAT32G157's own datasheet
// ([61], its section on flash): pages of 512 bytes, 4 ms to erase one, 24 millionths of a second to write a byte, a half-word or a word.
// While the work lasts, a program that runs from flash stands still (manual, 35.6): stall(cycles) is called for that. The
// change itself is made at once, as nothing can look at it before the time is over, and "finished" is up when the program goes on.
// Taken from how flash works in general, not from the manual: writing can only turn 1 bits into 0.
// Not here: the registers that set other times, the check after an erase (no error is ever reported), the lock on ranges
// of pages, a program that runs from RAM meanwhile, and wear.

import { Part } from './bus.js'

const FLSTS = 0x00, FLOPMD1 = 0x04, FLOPMD2 = 0x08, FLERMD = 0x0C, FLPROT = 0x20
const OVF = 1, EVF = 4, KEY = 0x78, WHOLE = 8, PAGE = 512

export class Flash extends Part {
  refused = 0                    // writes to flash that were not opened with the steps above
  erased = 0; written = 0        // pages erased and writes made
  #status = 0; #first = 0; #second = 0; #kind = 0; #open = 0

  // memory: read8(address) and load(address, bytes) of the program flash. data: the data flash. hz: processor cycles a second
  constructor({ memory, data, stall, hz, write = 24e-6, erase = 4e-3 }) {
    super()
    Object.assign(this, { memory, data, stall })
    this.writeTime = Math.round(write * hz); this.eraseTime = Math.round(erase * hz)
  }

  // The program writes to an address in either flash
  program(address, size, value) {
    const memory = this.data.holds(address) ? this.data : this.memory, how = this.#first << 8 | this.#second
    if (this.#status & OVF || (how !== 0x55AA && how !== 0xAA55)) { this.refused++; return }      // the last work's "finished" must be cleared first
    if (how === 0x55AA) {
      if (this.#kind & WHOLE) throw new Error('the program asked to erase the whole chip: not modelled')
      memory.load(address - address % PAGE, new Uint8Array(PAGE).fill(0xFF))
      this.erased++; this.stall(this.eraseTime)
    } else {
      const bytes = []
      for (let i = 0; i < size; i++) bytes.push(memory.read8(address + i) & value >>> 8 * i & 0xFF)
      memory.load(address, bytes)
      this.written++; this.stall(this.writeTime)
    }
    this.#status |= OVF
  }

  get(offset) {
    switch (offset) {
      case FLSTS: return this.#status
      case FLOPMD1: return this.#first
      case FLOPMD2: return this.#second
      case FLERMD: return this.#kind
      case FLPROT: return this.#open
    }
    return 0
  }

  set(offset, value) {
    switch (offset) {
      case FLSTS: this.#status &= ~(value & (OVF | EVF)); break                        // cleared by writing 1
      case FLOPMD1: if (this.#open) this.#first = value & 0xFF; break
      case FLOPMD2: if (this.#open) this.#second = value & 0xFF; break
      case FLERMD: this.#kind = value & 0x18; break
      case FLPROT: if ((value >> 1 & 0x7F) === KEY) this.#open = value & 1; else this.#open = 0; break
    }
  }
}

// The data flash as memory on the bus: read like any memory; a write goes to the controller above.
// size: more than the 2,560 bytes the datasheet gives, as the chip's own calibration values lie behind them (all FF here)
export class DataFlash {
  controller = null
  constructor(first = 0x08500000, size = 0x1000) { this.first = first; this.bytes = new Uint8Array(size).fill(0xFF) }

  holds(address) { return address >= this.first && address < this.first + this.bytes.length }
  read8(address) { return this.bytes[address - this.first] }
  load(address, bytes) { this.bytes.set(bytes, address - this.first) }
  read(address, size) { let value = 0; for (let i = 0; i < size; i++) value |= this.read8(address + i) << 8 * i; return value >>> 0 }
  write(address, size, value) { this.controller.program(address, size, value) }
}
