// The phone's end of the wheel's Bluetooth line, for the page's worker. Nothing is connected until the page sends its first
// command. From then on the bridge of sim/bluetooth/ plays the wheel's Bluetooth module, on this board and on the next ones:
// a phone stays near the wheel when it is switched off and on.
import { Bridge } from '../bluetooth/bridge.js'

export class Phone {
  #board = null; #bridge = null

  // pause: seconds of the wheel's time between two commands. The program keeps few answers waiting, so do not hurry it
  constructor({ pause = 0.03 } = {}) { this.pause = pause }

  get connected() { return this.#bridge !== null }

  // A new board: at the start, and after every power-on. Call it after the counters were put on the board
  attach(board) { this.#board = board; if (this.#bridge) this.#join() }

  // Listen to the board's line without taking it from whoever listens already
  #join() {
    const serial = this.#board.machine.parts.serial1, before = serial.sent
    if (this.#bridge) this.#bridge.attach(this.#board)
    else this.#bridge = new Bridge(this.#board, { pause: this.pause })
    const heard = serial.sent
    serial.sent = byte => { before?.(byte); heard(byte) }
  }

  // Commands from the page, each a list of bytes
  send(commands) { if (!this.#bridge) this.#join(); for (const bytes of commands) this.#bridge.write(bytes) }

  // Call this after every 20 ms of the wheel's time: the messages from the wheel that are complete
  step() { return this.#bridge ? this.#bridge.step() : [] }
}
