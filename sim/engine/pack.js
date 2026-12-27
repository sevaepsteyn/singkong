// A battery pack as the controller sees it: something on a serial line that answers four requests. It does none of a
// real pack's work: no protection, no balancing, no cut-off. Its answers have the layout of KingSong's battery program
// 2.19 (docs/bms/reference.md), found by running that program in the emulator: with every reading at zero this pack sends
// the same bytes (test/pack.test.js).
//
// A message is "~", then text in hexadecimal: version 25, the pack's number, 46, a command, the length of the data with
// a check digit, the data, and a checksum; then a carriage return.
// Units: cells in millivolts and temperatures in tenths of a kelvin are read in the battery program. Amperes and volts
// in hundredths, and the capacities, are likely: the program divides its own figures by ten on the way out.

const hex = (value, digits) => (value & (digits === 4 ? 0xFFFF : 0xFF)).toString(16).toUpperCase().padStart(digits, '0')
const codes = text => [...text].map(c => c.charCodeAt(0))

// The fault flags of the status message: name → [byte of the data, bit]
export const FAULTS = new Map([
  ...['cell voltage high', 'cell voltage low', 'pack voltage high', 'pack voltage low', 'charge current', 'discharge current', 'battery chip cut-off 1', 'battery chip cut-off 2'].map((n, bit) => [n, [35, bit]]),
  ...['hot while charging', 'hot while discharging', 'cold while charging', 'cold while discharging', 'switches hot', 'room hot', 'room cold', 'full'].map((n, bit) => [n, [36, bit]]),
  ['supply voltage out of range', [39, 3]],
])

// One whole message as bytes. head: the first six characters. data: bytes
export function frame(head, command, data) {
  const length = data.length * 2, check = -((length >> 8 & 15) + (length >> 4 & 15) + (length & 15)) & 15
  const body = head + hex(command, 2) + hex(check << 12 | length, 4) + data.map(b => hex(b, 2)).join('')
  const sum = codes(body).reduce((a, b) => a + b, 0)
  return codes(`~${body}${hex(-sum, 4)}\r`)
}

const word = value => [value >> 8 & 0xFF, value & 0xFF]

export class Pack {
  amps = 0                       // current out of the pack now; negative while charging
  fitted = true                  // false: taken out of the wheel, so that nothing answers on its line
  faults = new Set()             // names from FAULTS that the status message reports
  asked = new Map()              // command → how many sound requests for it have come in
  #text = ''

  // number: what it answers as. The controller asks for pack 1 on both lines and takes no answer with another number. cells: volts of each cell. temperatures: degrees C of each sensor. ampHours: capacity. name: what it calls itself
  constructor({ number = 1, cells = new Array(20).fill(4.2), temperatures = new Array(8).fill(25), ampHours = 10, name = 'KSS16+A-3062-2.19' } = {}) {
    Object.assign(this, { number, cells, temperatures, ampHours, name, left: ampHours })
  }

  get volts() { return this.cells.reduce((a, b) => a + b, 0) }

  // Report the state of a battery model from now on: its volts at the terminals, spread evenly over the cells; this pack's
  // share of the current out of it [A]; and its charge from 0 to 1. The pack still does none of a real pack's work
  reads(volts, amps, charge) { this.cells.fill(volts / this.cells.length); this.amps = amps; this.left = this.ampHours * charge }

  #frame(command, data) { return frame(`25${hex(this.number, 2)}46`, command, data) }

  // Command 42: the measurements
  measurements() {
    const capacity = Math.round(this.ampHours * 100)
    return this.#frame(0x42, [0, 0, this.cells.length, ...this.cells.flatMap(v => word(Math.round(v * 1000))),
      this.temperatures.length, ...this.temperatures.flatMap(c => word(Math.round((c + 273) * 10))),
      ...word(Math.round(this.amps * 100)), ...word(Math.round(this.volts * 100)), ...word(Math.round(this.left * 100)), 0, ...word(capacity),
      0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0])
  }

  // Command 44: the status, with a flag for each fault
  status() {
    const data = [0, 0, this.cells.length, ...this.cells.map(() => 0), this.temperatures.length, ...this.temperatures.map(() => 0), ...new Array(17).fill(0)]
    data[44] = 1; data[45] = this.cells.length                             // as the battery program sends them; their meaning was not looked into
    for (const name of this.faults) { const [at, bit] = FAULTS.get(name); data[at] |= 1 << bit }
    return this.#frame(0x44, data)
  }

  // Commands C1 and C2: its name, and 20 bytes that are zero in the battery program at power-on
  #named() { return this.#frame(0xC1, [...codes(this.name), ...new Array(20).fill(0)].slice(0, 20)) }
  #blank() { return this.#frame(0xC2, new Array(20).fill(0)) }

  // Take one byte from the controller. Returns the answer as bytes when a whole, sound request has come in, or null
  receive(byte) {
    if (!this.fitted) return null
    const c = String.fromCharCode(byte)
    if (c === '~') { this.#text = ''; return null }
    if (c !== '\r') { this.#text += c; return null }
    const text = this.#text; this.#text = ''
    if (text.length < 16 || codes(text.slice(0, -4)).reduce((a, b) => a + b, 0) + parseInt(text.slice(-4), 16) & 0xFFFF) return null
    const command = parseInt(text.slice(6, 8), 16)
    this.asked.set(command, (this.asked.get(command) ?? 0) + 1)
    switch (command) {
      case 0x42: return this.measurements()
      case 0x44: return this.status()
      case 0xC1: return this.#named()
      case 0xC2: return this.#blank()
    }
    return null
  }
}

// Put a pack on one of the board's two battery lines (3 or 4). It answers 5 ms after a request ends, a made-up delay
export function connect(board, line, pack) {
  const serial = board.machine.parts[`serial${line}`], clock = board.machine.clock
  serial.sent = byte => { const answer = pack.receive(byte); if (answer) clock.after(360_000, () => serial.feed(answer)) }
  return pack
}
