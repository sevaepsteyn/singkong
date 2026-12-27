// The interrupt flags of the battery's chip (taken to be a BAT32G157), in front of the processor's own interrupt controller
// (system.js). 64 sources share the processor's 32 interrupts: sources n and n + 32 share interrupt n. Each source has a flag
// and a mask, a byte each. The rules are from the user manual of the sister chips BAT32A239 and BAT32A279 (docs/sources.md [140]),
// chapter 26: a source sets its flag; while a flag is 1 and its mask 0, the interrupt is asked for; a flag does not
// clear itself, so the program must write 0; the program may also set a flag itself; after reset every source is masked.
// Because the flag stays up, the line to the processor stays up too: on return from a handler that did not clear its flag,
// or whose other source has come meanwhile, the interrupt comes again (ARM's guide [63], 4.2.6).
// Not here: the third byte of the sister chips (sources 64 to 95), which this chip's register list does not have, and the
// one clock cycle from flag to interrupt.

import { Part } from './bus.js'

const MASKS = 0x100

export class Interrupts extends Part {
  counted = new Uint32Array(64)  // how often each source has asked, masked or not: for tests
  #flags = new Uint8Array(64)
  #masks = new Uint8Array(64).fill(1)
  #lines = new Uint8Array(32)    // whether each interrupt's line to the processor is up

  constructor({ system }) { super(); this.system = system; system.line = n => this.#lines[n] === 1 }

  // A part of the chip reports that this source's moment has come
  raise(source) { this.counted[source]++; this.#flags[source] = 1; this.#look(source & 31) }

  // Is a source's flag up?
  flag(source) { return this.#flags[source] }

  // Work out one line again. Only a line that goes up asks the processor; one that stays up is seen on return from the handler
  #look(n) {
    const up = (this.#flags[n] & (this.#masks[n] ^ 1)) | (this.#flags[n + 32] & (this.#masks[n + 32] ^ 1)), before = this.#lines[n]
    this.#lines[n] = up
    if (up && !before) this.system.request(n)
  }

  get(offset) {
    const list = offset & MASKS ? this.#masks : this.#flags, n = (offset & 0x7F) >> 2
    return list[n] | list[n + 32] << 8
  }

  set(offset, value, mask) {
    const list = offset & MASKS ? this.#masks : this.#flags, n = (offset & 0x7F) >> 2
    if (mask & 0xFF) list[n] = value & 1
    if (mask & 0xFF00) list[n + 32] = value >> 8 & 1
    this.#look(n)
  }
}
