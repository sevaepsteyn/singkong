// The bridge between the simulated wheel's Bluetooth line (serial line 1 of the controller) and a radio. It plays the part
// of the wheel's Bluetooth module as far as the controller can tell: docs/bluetooth-feasibility.md says how that was found.
// - Out: the controller's bytes are gathered into messages, cut where the line goes quiet. What the controller says to the
//   module itself (the name question, the name it sets, an AT text) is answered or dropped here and never reaches the phone.
// - In: the phone's writes go to the line whole, one at a time, through the line's one queue (inbox.js), which the page's
//   Wheel settings panel uses too.
// - The command that starts a controller update (70) is held back: the simulator has no bootloader for the chip to go to.
// Nothing here needs Node, so that a page's worker can use it too. Times are seconds of the wheel's time (board.time).
import { Inbox } from './inbox.js'

const QUIET = 0.001                  // a pause this long on the line ends a message: a byte takes 0.087 ms

export class Bridge {
  wanted = null                      // the name the controller told the module to take, if it did
  #board = null
  #open = []                         // the bytes of the message now arriving from the controller
  #last = 0                          // when its last byte left
  #done = []                         // whole messages not yet looked at
  #inbox; #own                       // the queue into the line, and whether it is this bridge's own

  // board: a Board. name: what the module says it is called. pause: seconds between two writes. held: command numbers
  // that are not passed on. most: the most writes to keep waiting. report(what, bytes): told about what is not passed on.
  // inbox: the line's queue, if others write there too: then the caller attaches it and steps it, after this bridge's step();
  // pause and most are the queue's own then.
  // wire: false if the caller gives the line's bytes to heard() itself, as the page's worker does, which counts them too
  constructor(board, { name = 'KSN-S16P-', pause = 0.01, held = [0x70], most = 100, report = null, wire = true, inbox = null } = {}) {
    Object.assign(this, { name, held, report, wire })
    this.#own = !inbox; this.#inbox = inbox ?? new Inbox(null, { pause, most })
    this.attach(board)
  }

  // Listen to this board's line: at the start, and after a power cycle, which makes a new board. What waited is dropped
  attach(board) {
    this.#board = board; this.#open = []; this.#done = []
    if (this.#own) this.#inbox.attach(board)
    if (this.wire) board.machine.parts.serial1.sent = byte => this.heard(byte)
  }

  // A byte the controller put on the line
  heard(byte) {
    const now = this.#board.time
    if (this.#open.length && now - this.#last > QUIET) this.#close()
    this.#open.push(byte); this.#last = now
  }

  get waiting() { return this.#inbox.waiting }

  // The phone has gone: what it wrote and still waits does not go to the line
  close() { this.#inbox.forget(this) }

  // A write from the phone, to go to the line when its turn comes. Says what became of it: 'passed' or 'held'
  write(bytes) {
    bytes = [...bytes]
    if (bytes.length === 20 && bytes[0] === 0xAA && bytes[1] === 0x55 && this.held.includes(bytes[16])) { this.report?.('held back', bytes); return 'held' }
    this.#inbox.put(bytes, { owner: this, dropped: oldest => this.report?.('dropped, too many waiting', oldest) })
    return 'passed'
  }

  // Call this every time the board has run a little (20 ms or less). Returns the messages for the phone that are complete
  step() {
    const now = this.#board.time
    if (this.#open.length && now - this.#last >= QUIET) this.#close()
    const out = []
    for (const message of this.#done.splice(0)) if (!this.#module(message)) out.push(message)
    if (this.#own) this.#inbox.step()
    return out
  }

  #close() { this.#done.push(this.#open); this.#open = [] }

  // Is this message for the Bluetooth module, not the phone? If it is the name question, answer it
  #module(message) {
    if (message[0] === 0xBC && message.length >= 5 && message[4] === 0x13) {
      this.#inbox.put([0xBC, 0, 0, 0, 0x13, ...[...this.name].map(c => c.charCodeAt(0)), 0], { owner: this, first: true })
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
