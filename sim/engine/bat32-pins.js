// The pins of the battery's chip: ports A, B, C, D and H, 16 pins each, which KingSong's program numbers 0 to 3 and 7.
// Where the registers are and what they are called is from the maker's register list for the BAT32G157 (docs/sources.md [60]); the
// sister chips' manual ([140], chapter 2) has the same registers for ports of 8 pins and says what they do. For each port: its output
// bits, a direction (1 = input), a pull-up, a pull-down, "open drain", "analog" (1 = not a digital pin), two registers
// that set or clear output bits, and one that reads the level on the pins.
//
// What is outside the chip pulls a pin with drive(port, pin, level) and follows an output with watch(port, pin, run). An
// open-drain output pulls down or lets go; when nobody pulls it down it reads 1 (made up: a pull-up on the board, which
// a bus of that kind needs). An input that nothing drives reads 1 with its pull-up on, else 0.
// Not here: pins that another part of the chip drives (a serial line's bytes go by their own way), and the choice of such pins.

import { Part } from './bus.js'

const OUT = 0, INPUT = 1, UP = 2, OPEN = 4, ANALOG = 5, SET = 6, CLEAR = 7, READ = 8      // the registers' numbers: their offset / 16
const LETTERS = 'ABCD...H'

export class Pins extends Part {
  #r = new Uint16Array(8 * 8)    // register number * 8 + port
  #outside = new Int8Array(8 * 16).fill(-1)            // what the board pulls each pin to, or -1
  #watchers = []                 // { port, pin, run, level }

  constructor() {
    super()
    const start = (register, values) => values.forEach((value, port) => { this.#r[register * 8 + port] = value })
    start(INPUT, [0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0, 0, 0, 0xFFFF])      // the values after reset, from the register list
    start(ANALOG, [0xFFFF, 0xFFF7, 0xFFFF, 0xFFFF])
    start(UP, [0x0400, 0x0008, 0, 0x0001, 0, 0, 0, 0x0003])
  }

  #bit(register, port, pin) { return this.#r[register * 8 + port] >> pin & 1 }

  // What the program puts on a pin: 0, 1 (for an open drain: lets go), or null when the pin is no output
  driven(letter, pin) { return this.#driven(LETTERS.indexOf(letter), pin) }
  #driven(port, pin) { return this.#bit(INPUT, port, pin) || this.#bit(ANALOG, port, pin) ? null : this.#bit(OUT, port, pin) }

  // The level on a pin, 0 or 1
  level(letter, pin) { return this.#level(LETTERS.indexOf(letter), pin) }
  #level(port, pin) {
    const mine = this.#driven(port, pin), outside = this.#outside[port * 16 + pin]
    if (mine === 0) return 0
    if (mine === 1) return this.#bit(OPEN, port, pin) && outside === 0 ? 0 : 1
    if (this.#bit(ANALOG, port, pin)) return 0
    return outside >= 0 ? outside : this.#bit(UP, port, pin)
  }

  // The board pulls a pin to 0 or 1, or lets go of it with null
  drive(letter, pin, level) { this.#outside[LETTERS.indexOf(letter) * 16 + pin] = level ?? -1 }

  // Call run(level) whenever the program changes what it puts on this pin as an output
  watch(letter, pin, run) { const port = LETTERS.indexOf(letter); this.#watchers.push({ port, pin, run, level: this.#driven(port, pin) }) }

  // Call run(level) whenever the program pulls this pin down (0) or lets it go (1), as an input too: for a wire with a pull-up, such as a two-wire bus
  follow(letter, pin, run) { const port = LETTERS.indexOf(letter); this.#watchers.push({ port, pin, run, level: this.#driven(port, pin) ?? 1, wire: true }) }

  // Tell the watchers whose pin has changed
  #tell(port) {
    for (const watcher of this.#watchers) {
      if (watcher.port !== port) continue
      const level = this.#driven(port, watcher.pin) ?? (watcher.wire ? 1 : null)
      if (level !== watcher.level) { watcher.level = level; if (level !== null) watcher.run(level) }
    }
  }

  // One port's register
  #read(register, port) {
    if (register === READ) { let levels = 0; for (let pin = 0; pin < 16; pin++) levels |= this.#level(port, pin) << pin; return levels }
    return register < SET ? this.#r[register * 8 + port] : 0
  }

  #write(register, port, value, mask) {
    const out = OUT * 8 + port
    if (register === SET) this.#r[out] |= value
    else if (register === CLEAR) this.#r[out] &= ~value
    else if (register < SET) this.#r[register * 8 + port] = this.#r[register * 8 + port] & ~mask | value
    this.#tell(port)
  }

  // A word holds two ports: the even one in its lower half
  get(offset) { const register = offset >> 4, port = (offset & 15) >> 1; return (this.#read(register, port) | this.#read(register, port + 1) << 16) >>> 0 }

  set(offset, value, mask) {
    const register = offset >> 4, port = (offset & 15) >> 1
    if (mask & 0xFFFF) this.#write(register, port, value & 0xFFFF, mask & 0xFFFF)
    if (mask >>> 16) this.#write(register, port + 1, value >>> 16, mask >>> 16)
  }
}
