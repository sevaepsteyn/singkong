// The one way into the simulated wheel's Bluetooth line (serial line 1 of the controller): a queue that puts whole
// messages on the line, one after another. Everything that writes there shares it: the page's Wheel settings panel and the
// bridge of the phone link. The controller takes a pause as the end of a message, so two messages without a pause between
// are both lost, and bytes of two writers must never mix. Times are seconds of the wheel's time (board.time).

const BYTE = 10 / 115200             // seconds for one byte on the line

export class Inbox {
  #board = null
  #queue = []                        // what waits: { bytes, owner, dropped }
  #free = -Infinity                  // when the line is free for the next message

  // pause: seconds between two messages. most: the most messages to keep waiting
  constructor(board = null, { pause = 0.01, most = 100 } = {}) { Object.assign(this, { pause, most }); if (board) this.attach(board) }

  // The board, at each power-on. What waited for the old one is dropped
  attach(board) { this.#board = board; this.#queue = []; this.#free = -Infinity }

  get waiting() { return this.#queue.length }

  // A whole message, to go to the line when its turn comes. owner: who writes, for forget(). first: ahead of all that waits.
  // dropped(bytes): called if it is thrown away because too many wait
  put(bytes, { owner = null, first = false, dropped = null } = {}) {
    const one = { bytes: [...bytes], owner, dropped }
    if (first) this.#queue.unshift(one); else this.#queue.push(one)
    while (this.#queue.length > this.most) { const oldest = this.#queue.shift(); oldest.dropped?.(oldest.bytes) }
  }

  // Throw away what still waits from this writer
  forget(owner) { this.#queue = this.#queue.filter(one => one.owner !== owner) }

  // Call this every time the board has run a little (20 ms or less): the next message goes, if the line is free
  step() {
    const now = this.#board.time
    if (!this.#queue.length || now < this.#free) return
    const { bytes } = this.#queue.shift()
    this.#board.phone(bytes)
    this.#free = now + bytes.length * BYTE + this.pause
  }
}
