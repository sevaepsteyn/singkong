// The bridge between the simulated wheel's Bluetooth line (serial line 1 of the controller) and a radio. It plays the part
// of the wheel's Bluetooth module as far as the controller can tell: docs/bluetooth-feasibility.md says how that was found.
// - Out: the controller's bytes are gathered into messages, cut where the line goes quiet. What the controller says to the
//   module itself (the name question, the name it sets, an AT text) is answered or dropped here and never reaches the phone.
// - In: the phone's writes go to the line whole, one at a time, with a pause of the wheel's time between them. The
//   controller takes a pause as the end of a message; two commands without one are both lost.
// - The command that starts a controller update (70) is held back: the simulator has no bootloader for the chip to go to.
// Nothing here needs Node, so that a page's worker can use it too. Times are seconds of the wheel's time (board.time).

const QUIET = 0.001                  // a pause this long on the line ends a message: a byte takes 0.087 ms
const BYTE = 10 / 115200             // seconds for one byte on the line

export class Bridge {
  wanted = null                      // the name the controller told the module to take, if it did
  #board = null
  #open = []                         // the bytes of the message now arriving from the controller
  #last = 0                          // when its last byte left
  #done = []                         // whole messages not yet looked at
  #queue = []                        // writes waiting to go to the line
  #free = -Infinity                  // when the line is free for the next write

  // board: a Board. name: what the module says it is called. pause: seconds between two writes. held: command numbers
  // that are not passed on. most: the most writes to keep waiting. report(what, bytes): told about what is not passed on.
  // wire: false if the caller gives the line's bytes to heard() itself, as the page's worker does, which counts them too
  constructor(board, { name = 'KSN-S16P-', pause = 0.01, held = [0x70], most = 100, report = null, wire = true } = {}) {
    Object.assign(this, { name, pause, held, most, report, wire })
    this.attach(board)
  }

  // Listen to this board's line: at the start, and after a power cycle, which makes a new board. What waited is dropped
  attach(board) {
    this.#board = board; this.#open = []; this.#done = []; this.#queue = []; this.#free = -Infinity
    if (this.wire) board.machine.parts.serial1.sent = byte => this.heard(byte)
  }

  // A byte the controller put on the line
  heard(byte) {
    const now = this.#board.time
    if (this.#open.length && now - this.#last > QUIET) this.#close()
    this.#open.push(byte); this.#last = now
  }

  get waiting() { return this.#queue.length }

  // A write from the phone, to go to the line when its turn comes. Says what became of it: 'passed' or 'held'
  write(bytes) {
    bytes = [...bytes]
    if (bytes.length === 20 && bytes[0] === 0xAA && bytes[1] === 0x55 && this.held.includes(bytes[16])) { this.report?.('held back', bytes); return 'held' }
    this.#queue.push(bytes)
    while (this.#queue.length > this.most) { const oldest = this.#queue.shift(); this.report?.('dropped, too many waiting', oldest) }
    return 'passed'
  }

  // Call this every time the board has run a little (20 ms or less). Returns the messages for the phone that are complete
  step() {
    const now = this.#board.time
    if (this.#open.length && now - this.#last >= QUIET) this.#close()
    const out = []
    for (const message of this.#done.splice(0)) if (!this.#module(message)) out.push(message)
    if (this.#queue.length && now >= this.#free) {
      const bytes = this.#queue.shift()
      this.#board.phone(bytes)
      this.#free = now + bytes.length * BYTE + this.pause
    }
    return out
  }

  #close() { this.#done.push(this.#open); this.#open = [] }

  // Is this message for the Bluetooth module, not the phone? If it is the name question, answer it
  #module(message) {
    if (message[0] === 0xBC && message.length >= 5 && message[4] === 0x13) {
      this.#queue.unshift([0xBC, 0, 0, 0, 0x13, ...[...this.name].map(c => c.charCodeAt(0)), 0])
      return true
    }
    if (message[0] === 0xBC && message.length >= 5 && message[4] === 0x12) {
      this.wanted = String.fromCharCode(...message.slice(5).filter(c => c > 31)); this.report?.('the controller set the module\'s name', message)
      return true
    }
    if (String.fromCharCode(...message.slice(0, 3)) === 'AT+') { this.report?.('a text for the module', message); return true }
    return false
  }
}
