// The bus: every address outside flash and RAM comes here from the processor, and goes on to the part of the chip that owns it.
// A part is anything with read(address, size) and write(address, size, value), where size is 1, 2 or 4 bytes.
// An address that no part owns is an error: on the chip it would be a fault, which the simulator does not model.
//
// Bit-band, a feature of the Cortex-M3: each bit of the chip's registers and of RAM also has a word address of its own, from
// 42000000 and 22000000. Reading it gives the bit; writing it changes only that bit, by reading the whole word and writing it back.
//
// Also here: Registers, a stand-in for parts of the chip that are not modelled yet.

const BANDS = [[0x42000000, 0x40000000], [0x22000000, 0x20000000]], BAND_SIZE = 0x02000000
const h = a => a.toString(16).padStart(8, '0')

export class Bus {
  before = null                // called ahead of every use: the machine brings the clock up to date there
  memory = null                // where RAM is, for bit-band: something with read32(address) and write32(address, value)
  #parts = []                  // { first, end, part }

  // Give the addresses from `first` on, `size` bytes of them, to a part
  add(first, size, part) {
    const end = first + size
    for (const p of this.#parts) if (first < p.end && p.first < end) throw new RangeError(`${h(first)} to ${h(end - 1)} is already taken from ${h(p.first)}`)
    this.#parts.push({ first, end, part })
  }

  // The part that owns this address, or memory for RAM
  #owner(address) {
    for (const p of this.#parts) if (address >= p.first && address < p.end) return p.part
    if (this.memory && address >>> 28 === 2) return null
    throw new Error(`nothing at ${h(address)}`)
  }

  #word(address) { const part = this.#owner(address); return (part ? part.read(address, 4) : this.memory.read32(address)) >>> 0 }

  // For a bit-band address: the word it stands for and the bit's number. Otherwise null
  static #bit(address) {
    for (const [alias, target] of BANDS) {
      const o = address - alias
      if (o >= 0 && o < BAND_SIZE) return [target + (o >>> 5 & ~3), o >>> 2 & 31]
    }
    return null
  }

  read(address, size) {
    address >>>= 0
    this.before?.()
    const bit = Bus.#bit(address)
    if (bit) return this.#word(bit[0]) >>> bit[1] & 1
    return this.#owner(address).read(address, size)
  }

  write(address, size, value) {
    address >>>= 0
    this.before?.()
    const bit = Bus.#bit(address)
    if (!bit) return this.#owner(address).write(address, size, value)
    const word = (this.#word(bit[0]) & ~(1 << bit[1]) | (value & 1) << bit[1]) >>> 0, part = this.#owner(bit[0])
    if (part) part.write(bit[0], 4, word); else this.memory.write32(bit[0], word)
  }
}

// Plain registers: each keeps what was written to it and starts as 0. Nothing else happens, except where a made-up answer or
// effect is given:
//   answers: register address -> function(value held, machine) giving the value the program reads; the register then holds that
//   effects: register address -> function(bits written, in their place in the register; machine), for a write that must do something
//   start:   register address -> value after reset
// `used` lists the answers and effects that the program needed.
export class Registers {
  machine = null
  used = new Set()
  #words = new Map()
  #answers; #effects

  constructor({ answers = {}, effects = {}, start = {} } = {}) {
    const numbered = o => new Map(Object.entries(o).map(([a, v]) => [Number(a), v]))
    this.#answers = numbered(answers); this.#effects = numbered(effects)
    for (const [a, v] of numbered(start)) this.#words.set(a, v >>> 0)
  }

  // The value a register holds now, without the program reading it
  word(address) { return this.#words.get(address) ?? 0 }

  // Every register that was written, answered or given a start value, with what it holds
  values() { return new Map(this.#words) }

  read(address, size) {
    const a = (address & ~3) >>> 0, answer = this.#answers.get(a)
    if (answer) { this.#words.set(a, answer(this.word(a), this.machine) >>> 0); this.used.add(a) }
    const value = this.word(a) >>> (address & 3) * 8
    return size === 4 ? value : value & (1 << size * 8) - 1
  }

  write(address, size, value) {
    const a = (address & ~3) >>> 0, shift = (address & 3) * 8, mask = (size === 4 ? 0xFFFFFFFF : (1 << size * 8) - 1) << shift >>> 0
    const bits = (value << shift & mask) >>> 0
    this.#words.set(a, (this.word(a) & ~mask | bits) >>> 0)
    const effect = this.#effects.get(a)
    if (effect) { effect(bits, this.machine); this.used.add(a) }
  }
}
