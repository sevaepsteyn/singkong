// An SPI bus of the chip as master, from the chip's manual (RM0008 Rev 21, chapter 25), as far as KingSong's program uses
// one: the program writes a byte, waits, and reads the byte that came back. The clock is the part's bus clock divided by
// 2, 4, ... 256, and a byte takes 8 periods of it.
//
// The device on the bus is exchange(byte out) -> byte in, called when the byte has gone. With no device every byte reads 0.
// The select line is an ordinary pin and not part of this.
// Not here: slave mode, 16-bit words, the check sum, transfers, the other errors, and the sound (I2S) mode.

import { Part } from './bus.js'

const CR1 = 0x00, CR2 = 0x04, SR = 0x08, DR = 0x0C
const RXNE = 1, TXE = 2, OVR = 0x40, BSY = 0x80, MSTR = 4, SPE = 0x40

export class Spi extends Part {
  exchange = null
  #status = TXE
  #r = new Uint32Array(9)
  #waiting = 0                   // the byte in the data register, to send next
  #arrived = 0
  #busy = null                   // the event for the end of the byte now on the bus
  #seen = 0

  // irq: the bus's interrupt number. scale: processor cycles in one cycle of the part's bus clock
  constructor({ clock, system, irq, scale }) { super(); this.clock = clock; this.system = system; this.irq = irq; this.scale = scale; this.#r[0x10 >> 2] = 7 }

  #on() { return (this.#r[CR1 >> 2] & (SPE | MSTR)) === (SPE | MSTR) }

  // Send the waiting byte. That leaves room for the next one
  #start() {
    const out = this.#waiting, control = this.#r[CR1 >> 2]
    this.#status |= TXE | BSY
    if (this.#r[CR2 >> 2] & 0x80) this.system.request(this.irq)
    this.#busy = this.clock.after(8 * (2 << (control >> 3 & 7)) * this.scale, () => {
      this.#busy = null
      const back = (this.exchange ? this.exchange(out) : 0) & 0xFF
      if (this.#status & RXNE) this.#status |= OVR           // the last byte was not read: this one is lost
      else { this.#arrived = back; this.#status |= RXNE; if (this.#r[CR2 >> 2] & 0x40) this.system.request(this.irq) }
      if (!(this.#status & TXE) && this.#on()) this.#start(); else this.#status &= ~BSY
    })
  }

  get(offset) {
    if (offset === SR) { this.#seen = this.#status; return this.#status }
    if (offset === DR) { this.#status &= ~RXNE; if (this.#seen & OVR) this.#status &= ~OVR; this.#seen = 0; return this.#arrived }
    return this.#r[offset >> 2] ?? 0
  }

  set(offset, value, mask) {
    const r = this.#r, i = offset >> 2
    if (i >= r.length || offset === SR) return
    if (offset === DR) { this.#waiting = value & 0xFF; this.#status &= ~TXE }
    else r[i] = (r[i] & ~mask | value) >>> 0
    if (!this.#busy && !(this.#status & TXE) && this.#on()) this.#start()
  }
}
