// A very small assembler for the tests' own programs: a handful of 16-bit Thumb instructions, with labels for branches.
// Registers are r0 to r7. Not a test itself. The instructions' bit patterns are from the ARMv7-M Architecture Reference
// Manual (A7.7); the core that runs them is checked against Unicorn elsewhere (fuzz.test.js, lockstep.test.js).

export class Thumb {
  #words = []; #labels = new Map(); #branches = []

  #op(word) { this.#words.push(word & 0xFFFF); return this }

  // Name the place of the next instruction
  at(name) { this.#labels.set(name, this.#words.length); return this }

  movs(rd, value) { return this.#op(0x2000 | rd << 8 | value) }                    // rd = value (0 to 255)
  cmp(rn, value) { return this.#op(0x2800 | rn << 8 | value) }                     // compare rn with value
  adds(rd, value) { return this.#op(0x3000 | rd << 8 | value) }                    // rd += value
  add(rd, rn, rm) { return this.#op(0x1800 | rm << 6 | rn << 3 | rd) }             // rd = rn + rm
  lsls(rd, rm, by) { return this.#op(by << 6 | rm << 3 | rd) }                     // rd = rm << by; flags follow the result
  lsrs(rd, rm, by) { return this.#op(0x0800 | by << 6 | rm << 3 | rd) }            // rd = rm >> by; flags follow the result
  strh(rt, rn, offset) { return this.#op(0x8000 | offset >> 1 << 6 | rn << 3 | rt) }    // half-word at rn + offset = rt
  str(rt, rn, offset) { return this.#op(0x6000 | offset >> 2 << 6 | rn << 3 | rt) }     // word at rn + offset = rt
  ldr(rt, rn, offset) { return this.#op(0x6800 | offset >> 2 << 6 | rn << 3 | rt) }     // rt = word at rn + offset
  strb(rt, rn, offset) { return this.#op(0x7000 | offset << 6 | rn << 3 | rt) }    // byte at rn + offset = rt
  ldrb(rt, rn, offset) { return this.#op(0x7800 | offset << 6 | rn << 3 | rt) }    // rt = byte at rn + offset
  wfi() { return this.#op(0xBF30) }                                                // wait for interrupt

  leave() { return this.#op(0x4770) }                                              // return from a function or a handler (bx lr)

  // Where a label is, in bytes from the program's first instruction
  offset(label) { return this.#labels.get(label) * 2 }

  // rd = any 32-bit value, a byte at a time. Changes the flags
  set(rd, value) {
    this.movs(rd, value >>> 24)
    for (const shift of [16, 8, 0]) { this.lsls(rd, rd, 8); if (value >>> shift & 0xFF) this.adds(rd, value >>> shift & 0xFF) }
    return this
  }

  // Branches to a label: always, if equal (zero), if not, if positive or zero (the top bit of the last result is clear)
  #branch(pattern, bits, label) { this.#branches.push({ where: this.#words.length, pattern, bits, label }); return this.#op(0) }
  b(label) { return this.#branch(0xE000, 11, label) }
  beq(label) { return this.#branch(0xD000, 8, label) }
  bne(label) { return this.#branch(0xD100, 8, label) }
  bpl(label) { return this.#branch(0xD500, 8, label) }

  // The program as bytes for address `base`: a stack address and the start address, then the instructions
  image(base, stack = 0x20002000) {
    const words = this.#words.slice()
    for (const { where, pattern, bits, label } of this.#branches) {
      if (!this.#labels.has(label)) throw new Error(`no label ${label}`)
      const offset = this.#labels.get(label) - (where + 2), limit = 1 << bits - 1
      if (offset < -limit || offset >= limit) throw new RangeError(`${label} is too far`)
      words[where] = pattern | offset & (1 << bits) - 1
    }
    const bytes = new Uint8Array(8 + words.length * 2), view = new DataView(bytes.buffer)
    view.setUint32(0, stack, true); view.setUint32(4, base + 9, true)
    words.forEach((word, i) => view.setUint16(8 + i * 2, word, true))
    return bytes
  }
}
