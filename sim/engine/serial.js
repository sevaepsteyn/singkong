// A serial line of the chip (USART), from the chip's manual (RM0008 Rev 21, chapter 27), as far as KingSong's program uses
// one: bytes out and in at a set speed, each with a start and a stop bit, with interrupts, and with requests to the transfer
// controller in both directions. KingSong sends whole messages by transfer, receives into a ring by transfer, and takes the
// "line idle" interrupt as the end of a message.
//
// One bit lasts as many cycles of the part's bus clock as the rate register says. What is on the other end of the line gets
// each byte through sent(byte) when its last bit has gone, and gives bytes with feed(bytes).
// Not here: parity, 9-bit bytes, two stop bits, the clock pin and the other special modes, noise and framing errors, and the
// idle time the chip sends first when the sender is switched on. An interrupt is asked for once when its flag is set.

import { Part } from './bus.js'

const SR = 0x00, DR = 0x04, BRR = 0x08, CR1 = 0x0C, CR2 = 0x10, CR3 = 0x14, GTPR = 0x18
const PE = 1, FE = 2, NE = 4, ORE = 8, IDLE = 0x10, RXNE = 0x20, TC = 0x40, TXE = 0x80
const RE = 4, TE = 8, UE = 0x2000, DMAR = 0x40, DMAT = 0x80
const BITS = 10                                              // start, eight data bits, stop

export class Serial extends Part {
  sent = null                    // called with each byte when it has left
  transferOut = null             // asks the transfer controller for the next byte to send; true if it gave one
  transferIn = null              // asks the transfer controller to take the byte that arrived
  #status = TXE | TC
  #r = new Uint32Array(7)        // the other registers, by word number
  #waiting = 0                   // the byte in the data register, to send next
  #arrived = 0
  #sending = null                // the event for the end of the byte now on the wire
  #incoming = []                 // bytes from outside that have not arrived yet
  #receiving = null              // the event for the end of the byte now arriving, or for "line idle"
  #seen = 0                      // the flags the program saw at its last read of the status

  // irq: the line's interrupt number. scale: processor cycles in one cycle of the part's bus clock
  constructor({ clock, system, irq, scale }) { super(); this.clock = clock; this.system = system; this.irq = irq; this.scale = scale }

  // Processor cycles for one byte
  #time() { return BITS * (this.#r[BRR >> 2] & 0xFFFF) * this.scale }

  // The same, for whoever joins this line to another: a byte's time in seconds is this over the processor's speed
  get byteTime() { return this.#time() }

  #can(bit) { return (this.#r[CR1 >> 2] & (UE | bit)) === (UE | bit) }

  // Set a flag, and ask for the interrupt if the program switched it on for this flag. The enable bits sit where the flags do
  #raise(flag) { this.#status |= flag; if (this.#r[CR1 >> 2] & flag & 0xF0) this.system.request(this.irq) }

  // Put the waiting byte on the wire. That leaves room for the next one
  #load() {
    const byte = this.#waiting
    this.#sending = this.clock.after(this.#time(), () => {
      this.#sending = null
      this.sent?.(byte)
      if (!(this.#status & TXE) && this.#can(TE)) this.#load(); else this.#raise(TC)
    })
    this.#status &= ~TC
    this.#raise(TXE)
    this.offer()
  }

  // There may be room for a byte and a transfer waiting to give one. Call when a transfer channel for sending is set up
  offer() { while (this.#status & TXE && this.#r[CR3 >> 2] & DMAT && this.#can(TE) && this.transferOut?.()) { /* each one fills the room again */ } }

  // What is on the other end sends these bytes, one after another, starting now or after those already on their way
  feed(bytes) {
    const idle = this.#incoming.length === 0
    this.#incoming.push(...bytes)
    if (!idle || !bytes.length) return
    if (this.#receiving) this.clock.cancel(this.#receiving)   // the line was quiet, but not yet for long enough
    this.#next()
  }

  // Wait for the end of the next byte from outside, or, after the last one, for the line to have been quiet for a byte's time
  #next() {
    this.#receiving = this.clock.after(this.#time(), () => {
      this.#receiving = null
      if (!this.#incoming.length) { if (this.#can(RE)) this.#raise(IDLE); return }
      const byte = this.#incoming.shift()
      if (this.#can(RE)) {
        if (this.#status & RXNE) this.#status |= ORE          // the last byte was not read: this one is lost
        else {
          this.#arrived = byte; this.#raise(RXNE)
          if (this.#r[CR3 >> 2] & DMAR) this.transferIn?.()
        }
      }
      this.#next()
    })
  }

  get(offset) {
    if (offset === SR) { this.#seen = this.#status; return this.#status }
    if (offset === DR) {                                     // reading the data clears "arrived", and the flags seen just before
      this.#status &= ~(RXNE | this.#seen & (IDLE | ORE | NE | FE | PE)); this.#seen = 0
      return this.#arrived
    }
    return this.#r[offset >> 2] ?? 0
  }

  set(offset, value, mask) {
    const r = this.#r, i = offset >> 2
    if (i >= r.length) return
    if (offset === SR) { this.#status &= value | ~mask | ~(TC | RXNE); return }     // these two are cleared by writing 0
    if (offset === DR) {
      this.#waiting = value & 0xFF
      this.#status &= ~(TXE | this.#seen & TC); this.#seen = 0
      if (!this.#sending && this.#can(TE)) this.#load()
      return
    }
    const before = r[i]
    r[i] = (before & ~mask | value) >>> 0
    if (offset === CR1) {
      const fresh = r[i] & ~before & this.#status & 0xF0      // an interrupt switched on while its flag is already set
      if (fresh) this.system.request(this.irq)
      if (!this.#sending && !(this.#status & TXE) && this.#can(TE)) this.#load()
    }
    if (offset === CR1 || offset === CR3) this.offer()
  }
}
