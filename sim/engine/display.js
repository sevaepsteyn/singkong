// The display as the controller sees it: a device on SPI bus 3, selected by pin D2, that takes a 21-byte message and
// answers in the next transfer. It draws nothing and drives no lights. Its answers have the layout of KingSong's display
// program 1.13 (docs/display/reference.md), found by running that program in the emulator: to the same message this
// display sends the same bytes (test/display.test.js).
//
// A message from the controller is A5 55, 15 bytes of data, their sum with the low byte first, and two zeros. An answer
// is a zero, A5 55, 10 bytes, and their sum with the low byte first. The first data byte is the kind of message.
// Not here: the real display finds A5 55 at any bit position, this one only at the start. The update and test messages
// (B0, C1, C2, D1, D2) and "find my" (5C) get no answer. Music mode is a switch here; in the real display the microphone sets it.

// One message as the controller sends it: data is up to 15 bytes
export function message(data) {
  const body = [...data, ...new Array(15).fill(0)].slice(0, 15), sum = body.reduce((a, b) => a + b, 0)
  return [0xA5, 0x55, ...body, sum & 0xFF, sum >> 8 & 0xFF, 0, 0]
}

export class Display {
  music = false                  // music mode: reported in the answer to a live-status message
  messages = 0                   // how many sound messages have come in
  last = null                    // the 15 data bytes of the last one
  #selected = false; #in = []; #out = []; #next = []

  // version: [whole, hundredths], as 1.13
  constructor({ version = [1, 13] } = {}) { this.version = version }

  // What the last live-status message asked it to show (docs/display/reference.md): the screen, the numbers, the battery
  // percents, the riding page, the voice message, and the flags for the lights and the icons
  get status() {
    const d = this.last
    if (!d || d[0] !== 1) return null
    const bit = (byte, n) => (d[byte] >> n & 1) === 1
    return { screen: d[1] & 15, kmh: d[2], amps: d[9], volts: d[10], error: d[6],
      battery: [d[3] & 127, d[4] & 127], percent: bit(3, 7), charging: bit(4, 7), page: d[5] % 3, voice: d[7] & 127,
      braking: bit(8, 1), turning: [bit(8, 2), bit(8, 3)], alarm: bit(8, 4), padlock: bit(8, 5), stop: bit(8, 6), warning: bit(8, 7),
      lightsOff: bit(13, 0), miles: bit(13, 4) }
  }

  // The 10 bytes of the answer to a message of this kind, or null for none. Byte 7 is a 07 that the program never changes
  #answer(kind) {
    const [whole, hundredths] = this.version
    switch (kind) {
      case 0x01: return [1, 0, 0, 0, 0, 0, 0, 7, 0, this.music ? 0xC8 : 0]
      case 0x02: return [0, 1, 2, 3, 4, 5, 6, 7, 8, 9]
      case 0x09: return [9, 0, 0, 0, 0, 0, 0, 7, 0, 0]
      case 0x23: return [0x23, 2, 0, (hundredths / 10 | 0) << 4 | hundredths % 10, whole, 0, 0, 7, 0, 0]
    }
    return null
  }

  // The bytes of one transfer have come in: take the message if it is sound, and make the answer ready
  #taken(bytes) {
    if (bytes.length < 19 || bytes[0] !== 0xA5 || bytes[1] !== 0x55) return
    const data = bytes.slice(2, 17)
    if (data.reduce((a, b) => a + b, 0) !== (bytes[17] | bytes[18] << 8)) return
    this.messages++; this.last = data
    const answer = this.#answer(data[0])
    if (answer) { const sum = answer.reduce((a, b) => a + b, 0); this.#next = [0, 0xA5, 0x55, ...answer, sum & 0xFF, sum >> 8 & 0xFF] }
  }

  // The select line: low starts a transfer, high ends it
  select(level) {
    const selected = level === 0
    if (selected && !this.#selected) { this.#in = []; this.#out = this.#next; this.#next = [] }
    if (!selected && this.#selected) this.#taken(this.#in)
    this.#selected = selected
  }

  // One byte each way on the bus
  exchange(byte) {
    if (!this.#selected) return 0
    this.#in.push(byte)
    return this.#out[this.#in.length - 1] ?? 0
  }
}

// Put a display on the board's SPI bus 3, with its select line on pin D2
export function connect(board, display) {
  const { spi3, pinsD } = board.machine.parts
  spi3.exchange = byte => display.exchange(byte)
  pinsD.watch(2, level => display.select(level))
  return display
}
