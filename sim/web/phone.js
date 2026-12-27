// The phone's end of the wheel's Bluetooth line, for the page's worker. Nothing is connected until the page sends its first
// command. From then on the bridge of sim/bluetooth/ plays the wheel's Bluetooth module, on this board and on the next ones:
// a phone stays near the wheel when it is switched off and on.
import { Bridge } from '../bluetooth/bridge.js'

//
// Only one phone can have the line. When a real one is joined to it in another way, call leave(): this one then neither
// speaks nor listens until back().
export class Phone {
  #board = null; #bridge = null; #joined = null; #away = false

  // pause: seconds of the wheel's time between two commands. The program keeps few answers waiting, so do not hurry it
  constructor({ pause = 0.03 } = {}) { this.pause = pause }

  get connected() { return this.#bridge !== null && !this.#away }

  // A new board: at the start, and after every power-on. Call it after the counters were put on the board
  attach(board) { this.#board = board; if (this.connected) this.#join() }

  leave() { this.#away = true }
  back() { this.#away = false; if (this.#bridge) this.#join() }

  // Listen to the board's line without taking it from whoever listens already
  #join() {
    if (this.#joined === this.#board) return
    const serial = this.#board.machine.parts.serial1, before = serial.sent
    if (this.#bridge) this.#bridge.attach(this.#board)
    else this.#bridge = new Bridge(this.#board, { pause: this.pause })
    const heard = serial.sent
    serial.sent = byte => { before?.(byte); if (!this.#away) heard(byte) }
    this.#joined = this.#board
  }

  // Commands from the page, each a list of bytes. False if another phone has the line: then nothing is sent
  send(commands) {
    if (this.#away) return false
    this.#join(); for (const bytes of commands) this.#bridge.write(bytes)
    return true
  }

  // Call this after every 20 ms of the wheel's time: the messages from the wheel that are complete
  step() { return this.connected ? this.#bridge.step() : [] }
}
