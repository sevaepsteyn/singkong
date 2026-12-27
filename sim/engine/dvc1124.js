// The battery chip of the newer packs, a DVC1124: it measures the cells, the current and the temperatures, holds the two switches,
// and cuts them by itself when far too much current flows. It answers on a two-wire bus (i2c.js).
//
// Where each thing comes from:
//   the datasheet (docs/sources.md [17]): the bus address, the check byte after every byte, the 144 registers that go round, the scale of each
//     measurement, the steps and ranges of the limits, what is cut, and that it sleeps and wakes. It names no register's number.
//   KingSong's program 2.19: which register holds what, and the order of the bits (docs/bms/chips.md, "DVC1124"). So this model cannot
//     show a mistake of the program about the chip's registers.
//   made up: the shunt of 1 milliohm (the program's 5 mA a step fits it), which of the two current limits is for which direction
//     (likely: the 100 A one for current out), the type number, that a reading is as fresh as the moment it is asked for (the chip's is up
//     to 0.22 s old), and what the voltages at its PACK and LOAD pins are.
// Not here: its first-stage limits and its own cell voltage limits, timed waking, its interrupt pin, the broken wire test, heat of its own.
// The program does write to registers whose meaning is not known; they keep what is written and do nothing.

const STATUS = 0x00, MODE = 0x01, CURRENT = 0x02, SLOW = 0x04, SUPPLIES = 0x07, SWITCHES = 0x51, OVER = 0x5E, SHORT = 0x62, DRAIN = 0x67, TYPE = 0x8F
const COUNT = 0x90, INPUTS = 24, MEASURED = 0x4D                         // the registers below 4D are measurements: the program never sets them
export const SHORTED = 1, CHARGE_OVER = 2, OUTPUT_OVER = 4               // the bits of the status register that the program looks at
const SHUNT = 0.001                                                      // ohms
const SHORT_STEP = 7.81e-6                                               // seconds
// The chip has 24 inputs for 20 cells: the program takes inputs 1 to 16, 18, 20, 22 and 24. The four between are joined to a neighbour
const INPUT_OF = Array.from({ length: 20 }, (_, n) => n < 16 ? n : 2 * n - 15)

// The check byte, x^8 + x^2 + x + 1, over one more byte
export function check(byte, crc = 0) {
  crc ^= byte
  for (let i = 0; i < 8; i++) crc = crc & 0x80 ? crc << 1 & 0xFF ^ 7 : crc << 1
  return crc
}

// Ohms of a thermistor of the kind the datasheet draws, 103-AT: 10,000 at 25 degrees C, with its usual constant of 3,435
export const thermistor = celsius => 10_000 * Math.exp(3435 * (1 / (celsius + 273.15) - 1 / 298.15))

export class Dvc1124 {
  address = 0x40
  celsius = [25, 25, 25]         // the three thermistors, on its inputs GP1, GP2 and GP4
  die = 30                       // its own temperature
  amps = 0                       // current out of the pack now
  sleeping = 0                   // 0 awake, 1 asleep, 2 shut down
  tripped = 0                    // the limits that have cut the switches: status bits
  changed = null                 // called when a switch goes on or off
  wired = null                   // the same, for the board around the chip (realpack.js)
  #r = new Uint8Array(COUNT)
  #at = 0; #crc = 0; #step = 0; #held = 0              // of the transfer that is on
  #waiting = new Map()           // status bit -> the event at the end of a limit's delay
  #q = 0; #since                 // charge that went out and is not taken from the cells yet, and the time up to which it is counted
  #was = 0

  // cells: a Cells. clock, hz: the clock of the battery's computer, by which the delays run. type: what register 8F reads
  constructor({ cells, clock, hz, type = 0 }) {
    Object.assign(this, { cells, clock, hz }); this.#since = clock.now; this.type = type
    this.#r[TYPE] = type
  }

  // ---- the switches and the current ----------------------------------------------------------------------------------

  // Is the output switch, the charge switch, on?
  get output() { return this.sleeping < 2 && (this.#r[SWITCHES] & 0x0C) === 0x0C && this.tripped === 0 }
  get charge() { return this.sleeping < 2 && (this.#r[SWITCHES] & 0x03) === 0x03 && (this.tripped & (CHARGE_OVER | OUTPUT_OVER)) === 0 }

  // The world outside: this much current [A] flows out of the pack from now on; negative: into it
  carry(amps) { this.#count(); this.amps = amps; this.#limits() }

  // Which cells are being emptied through their resistors, a bit each
  get drain() {
    if (this.sleeping) return 0
    const inputs = this.#r[DRAIN] << 16 | this.#r[DRAIN + 1] << 8 | this.#r[DRAIN + 2]
    return INPUT_OF.reduce((bits, input, n) => bits | (inputs >> input & 1) << n, 0)
  }

  // Bring the cells up to now
  settle() {
    this.#count()
    if (this.#q === 0 && this.#drained === 0) return
    this.cells.step(1, this.#q)
    if (this.#drained) this.cells.step(this.#drained, 0, this.#was)
    this.#q = 0; this.#drained = 0
  }
  #drained = 0                   // seconds for which #was has been draining

  #count() {
    const dt = (this.clock.now - this.#since) / this.hz
    this.#since = this.clock.now; this.#q += this.amps * dt
    if (this.#was) this.#drained += dt
  }

  // Look at the limits again: a limit that is passed cuts after its delay, unless the current falls below it first
  #limits() {
    const r = this.#r, over = n => r[OVER + n] & 0x40 ? ((r[OVER + n] & 0x3F) + 1) * 0.004 / SHUNT : Infinity
    const out = [
      [OUTPUT_OVER, this.amps > over(0), r[OVER + 2] * 0.004],
      [CHARGE_OVER, -this.amps > over(1), r[OVER + 3] * 0.004],
      [SHORTED, r[SHORT] & 0x40 && this.amps > ((r[SHORT] & 0x3F) + 1) * 0.01 / SHUNT, r[SHORT + 1] * SHORT_STEP],
    ]
    for (const [bit, passed, delay] of out) {
      const event = this.#waiting.get(bit)
      if (passed && !event && !(this.tripped & bit)) this.#waiting.set(bit, this.clock.after(Math.max(1, Math.round(delay * this.hz)), () => { this.#waiting.delete(bit); this.#trip(bit) }))
      if (!passed && event) { this.clock.cancel(event); this.#waiting.delete(bit) }
    }
  }

  #trip(bit) { this.#switching(() => { this.tripped |= bit; this.#r[STATUS] |= bit; if (this.sleeping === 1) this.sleeping = 0 }) }

  // Do something that may move a switch, and tell
  #switching(run) {
    const before = [this.output, this.charge]
    run()
    if (this.output !== before[0] || this.charge !== before[1]) { this.wired?.(); this.changed?.() }
  }

  // ---- registers -----------------------------------------------------------------------------------------------------

  // Work out every measurement now, as numbers of two bytes, the higher first
  measure() {
    this.settle()
    const r = this.#r, { cells, amps } = this
    const word = (at, value, low = 0, high = 65_535) => { const v = Math.max(low, Math.min(high, Math.round(value))) & 0xFFFF; r[at] = v >> 8; r[at + 1] = v & 0xFF }
    const drop = amps * SHUNT, total = cells.total(amps)
    word(CURRENT, drop / 5e-6, -30_000, 30_000)                                                    // the range is 150 mV
    const slow = Math.max(-480_000, Math.min(480_000, Math.round(drop / 0.3125e-6)))              // 20 bits; the lowest four share a byte with the switches
    r[SLOW] = slow >> 12; r[SLOW + 1] = slow >> 4; r[SLOW + 2] = (slow & 15) << 4 | (this.output ? 2 : 0) | (this.charge ? 1 : 0)
    word(SUPPLIES, total / 0.0128)
    word(SUPPLIES + 2, this.output || this.charge ? total / 0.0128 : 0); word(SUPPLIES + 4, this.output ? total / 0.0128 : 0)
    word(SUPPLIES + 6, (this.die + 271.03) / 0.24467); word(SUPPLIES + 8, 18_000)                  // its own 1.8 V
    const [a, b, c] = this.celsius.map(t => { const ohms = thermistor(t); return 18_000 * ohms / (ohms + 10_000) })
    for (const [n, value] of [a, b, 0, c, 0, 0].entries()) word(0x11 + 2 * n, value)
    for (let n = 0; n < INPUTS; n++) word(0x1D + 2 * n, 0)
    for (let n = 0; n < cells.count; n++) word(0x1D + 2 * INPUT_OF[n], cells.volts(n, amps) / 0.0001)
  }

  // A register as it stands
  read(at) { return this.#r[at] }

  // The program writes a register
  #write(at, value) {
    const r = this.#r
    this.#count()
    this.#switching(() => {
      if (at === STATUS) { r[at] &= value; this.tripped &= value; return }              // the flags the program writes as 0 are cleared, and with them the cut
      if (at === MODE) { r[at] = value; if (value === 0x0E) this.sleeping = 1; if (value === 0x0F) this.#shut(); return }
      if (at > MODE && at < MEASURED || at === TYPE) return
      r[at] = value
    })
    if (at >= DRAIN && at < DRAIN + 3) { this.settle(); this.#was = this.drain }
    this.#limits()
  }

  // Shut down: everything off and forgotten until something on the bus wakes it
  #shut() { this.sleeping = 2; this.#r.fill(0); this.#r[TYPE] = this.type; this.tripped = 0; this.settle(); this.#was = 0 }

  // ---- the bus: the address of a register, then bytes, each followed by its check byte ------------------------------------

  begin(reading, header) {
    this.sleeping = 0
    if (!reading) { this.#step = 0; this.#crc = check(header); return }
    this.#crc = check(header, this.#crc); this.#step = 2; this.measure()
  }

  take(byte) {
    if (this.#step === 0) {
      if (byte >= COUNT) return false
      this.#at = byte; this.#crc = check(byte, this.#crc); this.#step = 1
      return true
    }
    if (this.#step === 1) { this.#held = byte; this.#crc = check(byte, this.#crc); this.#step = 3; return true }
    if (byte !== this.#crc) return false                                               // spoiled: not taken
    this.#write(this.#at, this.#held); this.#at = (this.#at + 1) % COUNT; this.#crc = 0; this.#step = 1
    return true
  }

  give() {
    if (this.#step === 2) { const value = this.#r[this.#at]; this.#at = (this.#at + 1) % COUNT; this.#crc = check(value, this.#crc); this.#step = 4; return value }
    const crc = this.#crc
    this.#crc = 0; this.#step = 2
    return crc
  }
}
