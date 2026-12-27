// An SPI bus of the chip, from the chip's manual (RM0008 Rev 21, chapter 25), as far as KingSong's programs use one.
//
// As master (the controller): the program writes a byte, waits, and reads the byte that came back. The clock is the part's
// bus clock divided by 2, 4, ... 256, and a byte takes 8 periods of it. The device on the bus is exchange(byte out) -> byte
// in, called when the byte has gone. With no device every byte reads 0. The select line is an ordinary pin and not part of this.
//
// As slave (the display; manual 25.3.2, 25.3.5, 25.3.9): the master gives the clock, so the wire calls clocked(byte in) ->
// byte out for each byte, when the byte has gone. The slave listens while it is switched on and selected: by its select
// pin, which the wiring passes on as `selected`, or by the program (SSM and SSI). The byte the program wrote goes out, and
// the byte that came waits to be read. With transfers switched on (CR2 bits 0 and 1) the bus asks for one through `ask`:
// 'tx' whenever there is room for a byte to send, 'rx' whenever a byte has come. serve() asks again, for the wiring to
// call when a transfer channel is switched on.
// Simplified: the manual has the byte to send taken at the first clock edge; here it is taken when the byte ends, so a
// byte written in the middle of a transfer still goes out in it. Not in the manual, so made up: with nothing to send, the
// slave sends 0 and counts it in `underruns`.
// Not here: 16-bit words, the check sum, the other errors, the busy flag of a slave, transfers for a master, and the sound
// (I2S) mode.

import { Part } from './bus.js'

const CR1 = 0x00, CR2 = 0x04, SR = 0x08, DR = 0x0C
const RXNE = 1, TXE = 2, OVR = 0x40, BSY = 0x80, MSTR = 4, SPE = 0x40, SSI = 0x100, SSM = 0x200

export class Spi extends Part {
  exchange = null
  second = null                  // as master: another device on the bus, { selected, exchange }, heard instead while it is selected
  ask = null                     // called with 'tx' or 'rx' when the bus wants a transfer: the wiring to the transfer controller
  selected = false               // as a slave: is the select pin low? The wiring sets it
  underruns = 0                  // as a slave: bytes the master clocked while the program had nothing to send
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
      const back = (this.second?.selected ? this.second.exchange(out) : this.exchange ? this.exchange(out) : 0) & 0xFF
      if (this.#status & RXNE) this.#status |= OVR           // the last byte was not read: this one is lost
      else { this.#arrived = back; this.#status |= RXNE; if (this.#r[CR2 >> 2] & 0x40) this.system.request(this.irq) }
      if (!(this.#status & TXE) && this.#on()) this.#start(); else this.#status &= ~BSY
    })
  }

  // As a slave: is it switched on and selected?
  #listening() {
    const control = this.#r[CR1 >> 2]
    return (control & (SPE | MSTR)) === SPE && (control & SSM ? !(control & SSI) : this.selected)
  }

  // As a slave: the master has clocked one byte each way. Returns the byte that went out, or null if nobody was listening
  clocked(byte) {
    if (!this.#listening()) return null
    let out = 0
    if (this.#status & TXE) this.underruns++
    else { out = this.#waiting; this.#status |= TXE; if (this.#r[CR2 >> 2] & 0x80) this.system.request(this.irq) }
    if (this.#status & RXNE) this.#status |= OVR             // the last byte was not read: this one is lost
    else { this.#arrived = byte & 0xFF; this.#status |= RXNE; if (this.#r[CR2 >> 2] & 0x40) this.system.request(this.irq) }
    this.serve()
    return out
  }

  // Ask for the transfers that are wanted now: a byte to send while there is room, and someone to take a byte that came
  serve() {
    if (!this.ask) return
    const wanted = this.#r[CR2 >> 2]
    if (wanted & 2 && this.#status & TXE) this.ask('tx')
    if (wanted & 1 && this.#status & RXNE) this.ask('rx')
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
    if (offset === CR2) this.serve()
  }
}
