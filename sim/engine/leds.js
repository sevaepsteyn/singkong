// What hangs on the display chip's pins: the four LED driver chips of the 16 x 16 screen, and the four light strips.
// These read the signals a program puts on the pins, as the parts on the board would, and say what would be lit.
// Nothing here knows KingSong's program. Nothing was tested on a display.
//
// LedDriver: a driver chip with three wires (select, clock, data) and 16 bytes of memory. The display's signals are those of
// Titan Micro's TM1629A, whose datasheet (V1.1) this follows; the chip on the board was not seen, so the part is only likely:
//   - a byte goes lowest bit first, each bit taken when the clock rises, and only while select is low
//   - the first byte after select falls is a command, told apart by its two highest bits:
//       01  data setting: bit 2 chooses "fixed address" (else the address goes up by one after each byte)
//       11  address, in the low four bits; the bytes after it are data
//       10  display control: bit 3 switches the display on, the low three bits set the brightness
//   - select going high in the middle of a byte throws that byte away; whole bytes before it stay
//   - data for an address above 0F is ignored (the datasheet: "if the address is 10H or higher, data is ignored")
// Left out: reading keys (the TM1629A has none), the test mode bit, and the times the datasheet asks for (400 ns clock
// pulses): a program that is too fast for the chip is not noticed.
// Not in the datasheet, so made up here: bytes that follow a data setting or a display control before select goes high are
// ignored and counted in `ignored`.
//
// Screen: the four drivers wired as docs/display/reference.md says, each showing a quarter of 8 x 8 dots.
//
// StripDecoder: a chain of LEDs on one wire, of the WS2812B kind (Worldsemi's datasheet, V5): every bit is one pulse, a long
// one for 1 and a short one for 0; 24 bits for each LED, green, red, blue, highest bit first; the first LED keeps the first 24
// bits and passes the rest on; a long low pause makes all LEDs show what they took. The LED type on the board is not known.

const WIDTHS = [1, 2, 4, 10, 11, 12, 13, 14]         // the lit part of the time for brightness 0 to 7, in sixteenths (datasheet)

export class LedDriver {
  memory = new Uint8Array(16)
  on = false                     // the display control's on bit. The datasheet does not give the state after power-on
  brightness = 0                 // 0 to 7
  ignored = 0                    // bytes that the datasheet does not say what to do with
  #select = 1; #clock = 1; #data = 0
  #bits = 0; #count = 0          // the byte being taken, and how many of its bits have come
  #expect = 'command'            // what the next whole byte is: 'command', 'data' or 'nothing'
  #address = 0; #fixed = false

  // The select wire: low starts a transfer, high ends it
  select(level) {
    if (level === this.#select) return
    this.#select = level; this.#bits = 0; this.#count = 0; this.#expect = 'command'
  }

  // The data wire
  data(level) { this.#data = level }

  // The clock wire: a bit is taken when it rises while select is low
  clock(level) {
    const rose = level && !this.#clock
    this.#clock = level
    if (!rose || this.#select) return
    this.#bits |= this.#data << this.#count
    if (++this.#count < 8) return
    const byte = this.#bits
    this.#bits = 0; this.#count = 0
    this.#take(byte)
  }

  // A whole byte has come
  #take(byte) {
    if (this.#expect === 'nothing') { this.ignored++; return }
    if (this.#expect === 'data') {
      if (this.#address < 16) this.memory[this.#address] = byte
      if (this.#fixed) this.#expect = 'command'; else this.#address++
      return
    }
    switch (byte >> 6) {
      case 1: this.#fixed = (byte & 4) !== 0; this.#expect = 'nothing'; break
      case 3: this.#address = byte & 15; this.#expect = 'data'; break
      case 2: this.on = (byte & 8) !== 0; this.brightness = byte & 7; this.#expect = 'nothing'; break
      default: this.ignored++; this.#expect = 'nothing'
    }
  }

  // The part of the time the lit dots are on, from 0 to 1: nothing while the display is off
  duty() { return this.on ? WIDTHS[this.brightness] / 16 : 0 }
}

// The pins of the four drivers on the display's board, as [port, pin], and the quarter each one shows (its top row and
// left column). From docs/display/reference.md, "Screen and light outputs"
export const QUARTERS = [
  { select: ['A', 15], clock: ['B', 3], data: ['B', 4], top: 0, left: 0 },
  { select: ['B', 5], clock: ['B', 6], data: ['B', 7], top: 0, left: 8 },
  { select: ['B', 2], clock: ['B', 10], data: ['B', 11], top: 8, left: 0 },
  { select: ['A', 4], clock: ['A', 5], data: ['A', 6], top: 8, left: 8 },
]

export class Screen {
  drivers = QUARTERS.map(() => new LedDriver())
  #wires = { A: new Array(16).fill(null), B: new Array(16).fill(null) }          // for each pin of a port: { driver, wire }, or null

  constructor() {
    QUARTERS.forEach((q, i) => { for (const wire of ['select', 'clock', 'data']) this.#wires[q[wire][0]][q[wire][1]] = { driver: this.drivers[i], wire } })
  }

  // The pins this screen is wired to, as [port, pin]: for joining it to the chip's ports
  static pins() { return QUARTERS.flatMap(q => [q.select, q.clock, q.data]) }

  // A pin of the display chip changes: port 'A' or 'B', pin 0 to 15, level 0 or 1. Other pins are not ours
  pin(port, pin, level) {
    const found = this.#wires[port]?.[pin]
    if (!found) return
    const { driver, wire } = found
    if (wire === 'clock') driver.clock(level); else if (wire === 'data') driver.data(level); else driver.select(level)
  }

  // The 16 rows of 16 dots that are lit; bit 0 is the left dot. The board uses four dots of each byte, so two bytes of a
  // driver's memory make one row of its quarter. A driver that is switched off shows nothing
  rows() {
    const rows = new Array(16).fill(0)
    QUARTERS.forEach((q, i) => {
      const d = this.drivers[i]
      if (!d.on) return
      for (let r = 0; r < 8; r++) rows[q.top + r] |= (d.memory[2 * r] & 15 | (d.memory[2 * r + 1] & 15) << 4) << q.left
    })
    return rows
  }

  // The part of the time each quarter's lit dots are on, 0 to 1
  duties() { return this.drivers.map(d => d.duty()) }
}

// The WS2812B datasheet (V5) gives the high time of a 0 as 220 to 380 ns and of a 1 as 580 ns to 1 us. The decoder draws
// the line half-way between. It asks for a pause of more than 280 us before the LEDs show their colours; KingSong's program
// leaves 279.5 us and a little, so a model that held to 280 would never light. The pause here is a setting, 270 us unless
// told otherwise: our choice, not the datasheet's.
const ONE_FROM = 480, PAUSE = 270_000                // nanoseconds

export class StripDecoder {
  shown                          // what the LEDs show: 3 bytes for each, in the order they came (green, red, blue)
  frames = 0                     // how many times the LEDs have taken new colours
  extra = 0                      // bits that went past the last LED, and so were lost: more LEDs were sent than there are
  #taking; #bit = 0; #low = 0; #leds; #pause

  // leds: how many LEDs are on the wire. pause: the low time, in nanoseconds, after which they show what they took
  constructor({ leds = 80, pause = PAUSE } = {}) {
    this.#leds = leds; this.#pause = pause
    this.shown = new Uint8Array(leds * 3); this.#taking = new Uint8Array(leds * 3)
  }

  // The wire is high for `high` nanoseconds and then low for `low`: one bit if high is more than 0, else only a pause
  pulse(high, low) {
    if (high > 0) {
      this.#low = 0
      if (this.#bit < this.#leds * 24) { if (high >= ONE_FROM) this.#taking[this.#bit >> 3] |= 0x80 >> (this.#bit & 7) } else this.extra++
      this.#bit++
    }
    this.#low += low
    if (this.#low >= this.#pause && this.#bit > 0) this.#latch()
  }

  // One period of a timer's output: high for `compare` counts out of `counts`, each count `ns` nanoseconds long
  period(compare, counts, ns) { const high = Math.min(compare, counts); this.pulse(high * ns, (counts - high) * ns) }

  // The same for `n` periods in a row, whose compare values are bytes[at], bytes[at + step] and so on. Where eight periods
  // make a whole byte of colours, they are read together
  periods(bytes, at, step, n, counts, ns) {
    const one = counts * ns >= ONE_FROM ? Math.ceil(ONE_FROM / ns) : 0x10000, last = this.#leds * 24, taking = this.#taking
    const quick = counts * ns < this.#pause, less = one - 1, s2 = 2 * step, s3 = 3 * step, s4 = 4 * step, s5 = 5 * step, s6 = 6 * step, s7 = 7 * step, s8 = 8 * step
    while (n > 0) {
      let bit = this.#bit
      if (quick && (bit & 7) === 0 && n >= 8 && bit < last && bytes[at] !== 0) {
        let h = 0
        while (n >= 8 && bit < last) {
          const a = bytes[at], b = bytes[at + step], c = bytes[at + s2], d = bytes[at + s3], e = bytes[at + s4], f = bytes[at + s5], g = bytes[at + s6], i = bytes[at + s7]
          if (((a - 1) | (b - 1) | (c - 1) | (d - 1) | (e - 1) | (f - 1) | (g - 1) | (i - 1)) < 0) break       // one of them is 0: no pulse
          // less - x is negative when x is a long pulse: its highest bit is then the bit of colour
          taking[bit >> 3] = (less - a >>> 31) << 7 | (less - b >>> 31) << 6 | (less - c >>> 31) << 5 | (less - d >>> 31) << 4 |
            (less - e >>> 31) << 3 | (less - f >>> 31) << 2 | (less - g >>> 31) << 1 | less - i >>> 31
          bit += 8; at += s8; n -= 8; h = i
        }
        if (bit !== this.#bit) { this.#bit = bit; this.#low = (counts - Math.min(h, counts)) * ns; continue }
      }
      // Periods without a pulse: together, up to the one that makes the pause long enough
      if (bytes[at] === 0) {
        const most = bit === 0 ? n : Math.min(n, Math.max(1, Math.ceil((this.#pause - this.#low) / (counts * ns))))
        let still = 0
        while (still < most && bytes[at] === 0) { still++; at += step }
        n -= still; this.#low += still * counts * ns
        if (bit > 0 && this.#low >= this.#pause) this.#latch()
        continue
      }
      this.period(bytes[at], counts, ns); at += step; n--
    }
  }

  // The pause has come: every LED shows what it took, and the next bits start again at the first LED
  #latch() {
    this.shown.set(this.#taking); this.#taking.fill(0)
    this.#bit = 0; this.frames++
  }

  // The colour LED n shows, as [red, green, blue]
  rgb(n) { const s = this.shown; return [s[3 * n + 1], s[3 * n], s[3 * n + 2]] }
}
