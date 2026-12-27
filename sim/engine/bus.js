// The bus: every address outside flash and RAM comes here from the processor, and goes on to the part of the chip that owns it.
// A part is anything with read(address, size) and write(address, size, value), where size is 1, 2 or 4 bytes.
// An address that no part owns is an error: on the chip it would be a fault, which the simulator does not model.
//
// Bit-band, a feature of the Cortex-M3: each bit of the chip's registers and of RAM also has a word address of its own, from
// 42000000 and 22000000. Reading it gives the bit; writing it changes only that bit, by reading the whole word and writing it back.
//
// Also here: Part, which the chip's parts are built on, and Registers, a stand-in for parts that are not modelled yet.

const BANDS = [[0x42000000, 0x40000000], [0x22000000, 0x20000000]], BAND_SIZE = 0x02000000
const h = a => a.toString(16).padStart(8, '0')

export class Bus {
  // A quick way for words written to parts for which the time does not matter and which cannot ask for anything, such as the
  // display's pins: { first, size, write(offset, value) }. The clock is left where it is. write() says false for a register it leaves to the part
  still = null
  before = null                // called ahead of every use: the machine brings the clock up to date there
  memory = null                // where RAM is, for bit-band: something with read32(address) and write32(address, value)
  #parts = []                  // { first, end, part }
  #rest = []                   // the same, for stand-ins: used only where no part owns the address
  #last = null                 // the part that owned the last address asked for: the next one is most often its neighbour
  bands = true                 // the processor has bit-band; the battery's, a Cortex-M0+, does not
  #plain = true                // no part or stand-in lies where flash and RAM are: fetch() and store() need not look

  // Give the addresses from `first` on, `size` bytes of them, to a part
  add(first, size, part) {
    const end = first + size
    for (const p of this.#parts) if (first < p.end && p.first < end) throw new RangeError(`${h(first)} to ${h(end - 1)} is already taken from ${h(p.first)}`)
    this.#parts.push({ first, end, part }); this.#covers(first, end)
    if ('base' in part) part.base = first
  }

  // Give a stand-in every address of this range that no part owns
  rest(first, size, part) { this.#rest.push({ first, end: first + size, part }); this.#covers(first, first + size) }

  // Note whether a range reaches into the addresses of flash (0x0...) or RAM (0x2...)
  #covers(first, end) { if (first < 0x10000000 || (first < 0x30000000 && end > 0x20000000)) this.#plain = false }

  // For a part of the chip that moves data by itself, such as a transfer: like read and write, but for flash and RAM as well,
  // and without before(): the clock is already where it should be
  fetch(address, size) {
    address >>>= 0
    const part = this.#plain && this.memory && (address >>> 28 === 2 || address >>> 28 === 0) ? null : this.#owner(address, true)
    if (part) return part.read(address, size) >>> 0
    return size === 4 ? this.memory.read32(address) : size === 2 ? this.memory.read16(address) : this.memory.read8(address)
  }

  store(address, size, value) {
    address >>>= 0
    const part = this.#plain && this.memory && (address >>> 28 === 2 || address >>> 28 === 0) ? null : this.#owner(address, true)
    if (part) return part.write(address, size, value)
    if (size === 4) this.memory.write32(address, value); else if (size === 2) this.memory.write16(address, value); else this.memory.write8(address, value)
  }

  // The part that owns this address, or null for RAM (and for flash too, if asked)
  #owner(address, flash = false) {
    const last = this.#last
    if (last !== null && address >= last.first && address < last.end) return last.part     // parts never overlap
    for (const p of this.#parts) if (address >= p.first && address < p.end) { this.#last = p; return p.part }
    for (const p of this.#rest) if (address >= p.first && address < p.end) return p.part
    if (this.memory && (address >>> 28 === 2 || (flash && address >>> 28 === 0))) return null
    throw new Error(`nothing at ${h(address)}`)
  }

  #word(address) { const part = this.#owner(address); return (part ? part.read(address, 4) : this.memory.read32(address)) >>> 0 }

  // For a bit-band address: the word it stands for and the bit's number. Otherwise null
  static #bit(address) {
    if (address >>> 25 !== 0x21 && address >>> 25 !== 0x11) return null          // most addresses, told at once
    for (const [alias, target] of BANDS) {
      const o = address - alias
      if (o >= 0 && o < BAND_SIZE) return [target + (o >>> 5 & ~3), o >>> 2 & 31]
    }
    return null
  }

  read(address, size) {
    address >>>= 0
    this.before?.()
    const bit = this.bands ? Bus.#bit(address) : null
    if (bit) return this.#word(bit[0]) >>> bit[1] & 1
    return this.#owner(address).read(address, size)
  }

  write(address, size, value) {
    address >>>= 0
    if (this.still !== null && size === 4) {
      const o = address - this.still.first
      if (o >= 0 && o < this.still.size && this.still.write(o, value)) return
    }
    this.before?.()
    const bit = this.bands ? Bus.#bit(address) : null
    if (!bit) return this.#owner(address).write(address, size, value)
    const word = (this.#word(bit[0]) & ~(1 << bit[1]) | (value & 1) << bit[1]) >>> 0, part = this.#owner(bit[0])
    if (part) part.write(bit[0], 4, word); else this.memory.write32(bit[0], word)
  }
}

// What a part of the chip is built on. The program may use a register as a byte, a half or a word; the part sees only whole
// words, counted from its own first address: get(offset) gives a register's value, and set(offset, value, mask) is a write
// where `mask` marks the bits written and `value` holds them in place, with 0 elsewhere. The bus fills in `base`
export class Part {
  base = 0

  read(address, size) {
    const value = this.get((address - this.base & ~3) >>> 0) >>> (address & 3) * 8
    return size === 4 ? value >>> 0 : value & (1 << size * 8) - 1
  }

  write(address, size, value) {
    const shift = (address & 3) * 8, mask = (size === 4 ? 0xFFFFFFFF : (1 << size * 8) - 1) << shift >>> 0
    this.set((address - this.base & ~3) >>> 0, (value << shift & mask) >>> 0, mask)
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
