// A serial unit of the battery's chip as a serial line (UART): channel 0 sends, channel 1 receives. From the user manual of the
// sister chips (docs/sources.md [140]), chapter 19: their units 1 and 2 have the same registers in the same places as all three units
// of the BAT32G157 in the maker's register list ([60]).
//   Speed: the processor's clock / 2^(clock choice) / (upper seven bits of the data register + 1) / 2 bits a second (19.7.3).
//   Those seven bits are set while a channel stands still; while it runs, the low byte is the byte to send or the one received.
//   Sending: a byte written moves on into the shift register if that is free; a second one waits ("buffer full"). The
//   "sent" source asks after each byte's stop bit, or, in the other setting, when a byte moves on and the buffer is free (19.3.3).
//   Receiving: "received" asks after each byte. A byte that comes before the last one was read replaces it, with an error flag (19.3.8).
//   Error flags are cleared through a register of their own.
// A sent byte goes to sent(byte) after its stop bit. feed(bytes) lets bytes arrive, one after another.
// Not here: parity and more than 8 bits (the run stops), framing errors, inverted levels, the unit's other uses (SPI and I2C: the
// run stops), and the clock switch of the unit: it works without being switched on.

import { Part } from './bus.js'

const SSR = 0x00, SIR = 0x04, SMR = 0x08, SCR = 0x0C, SE = 0x10, ST = 0x14, SO = 0x18, SOL = 0x20, SDR = 0x110
const TSF = 0x40, BFF = 0x20, OVF = 1, TXE = 0x8000, RXE = 0x4000, ERRORS_APART = 0x400

export class Serial extends Part {
  sent = null                    // called with each byte when it has left
  #status = [0, 0]; #mode = [0x20, 0x20]; #setup = [0x87, 0x87]; #on = [0, 0]
  #clocks = 0; #out = 0x0F0F; #level = 0
  #divider = [0, 0]              // the upper seven bits of each data register
  #buffer = [0, 0]               // the byte waiting to be sent, and the byte received
  #sending = null                // the event for the end of the byte now on the wire
  #incoming = []; #receiving = null

  // signal(source): report an interrupt source. sources: the numbers of "sent", "received" and "receive error"
  constructor({ clock, signal, sources }) { super(); Object.assign(this, { clock, signal, sources }) }

  // Processor cycles for one byte on a channel: a start bit, the data bits and a stop bit
  #time(channel) {
    const choice = this.#mode[channel] & 0x8000 ? this.#clocks >> 4 & 15 : this.#clocks & 15
    return 10 * 2 * (this.#divider[channel] + 1) << choice
  }

  // The same, for whoever joins this line to another (rig.js)
  get byteTime() { return this.#time(0) }

  // Look at a channel's settings when it starts: only 8 bits, no parity, one stop bit, as a serial line
  #check(channel) {
    const mode = this.#mode[channel], setup = this.#setup[channel]
    if ((mode & 6) !== 2 || mode & 0x4000 || setup & 0x3300 || (setup & 0x30) !== 0x10 || (setup & 15) !== 7) throw new Error(`a serial unit was set up in a way that is not modelled: ${mode.toString(16)}, ${setup.toString(16)}`)
  }

  // Put the waiting byte on the wire
  #load() {
    const byte = this.#buffer[0]
    this.#status[0] = this.#status[0] & ~BFF | TSF
    this.#sending = this.clock.after(this.#time(0), () => {
      this.#sending = null
      this.sent?.(byte)
      if (this.#status[0] & BFF) this.#load(); else this.#status[0] &= ~TSF
      if (!(this.#mode[0] & 1)) this.signal(this.sources[0])
    })
    if (this.#mode[0] & 1) this.signal(this.sources[0])
  }

  // What is on the other end sends these bytes, one after another, starting now or after those already on their way
  feed(bytes) { this.#incoming.push(...bytes); if (!this.#receiving && this.#incoming.length) this.#next() }

  // Wait for the end of the next byte from outside
  #next() {
    this.#receiving = this.clock.after(this.#time(1), () => {
      this.#receiving = null
      const byte = this.#incoming.shift()
      if (this.#on[1] && this.#setup[1] & RXE) {
        const lost = this.#status[1] & BFF
        this.#buffer[1] = byte; this.#status[1] |= BFF | (lost ? OVF : 0)
        this.signal(lost && this.#setup[1] & ERRORS_APART ? this.sources[2] : this.sources[1])
      }
      if (this.#incoming.length) this.#next()
    })
  }

  // Start or stop the channels in `bits`. Either way what they were doing ends
  #switch(bits, on) {
    for (const channel of [0, 1]) if (bits >> channel & 1) {
      if (on) this.#check(channel)
      this.#on[channel] = on; this.#status[channel] &= ~(TSF | BFF)
      if (channel === 0 && this.#sending) { this.clock.cancel(this.#sending); this.#sending = null }
    }
  }

  // The data register of a channel, as the program reads it. Reading a received byte makes room for the next
  #data(channel) {
    if (!this.#on[channel]) return this.#divider[channel] << 9 | this.#buffer[channel]
    if (channel === 1) this.#status[1] &= ~BFF
    return this.#buffer[channel]
  }

  // A half-word register and its neighbour share a word: this gives the whole word. A data register must be read alone, as
  // reading it does something: see read()
  get(offset) {
    const pair = list => (list[0] | list[1] << 16) >>> 0
    switch (offset) {
      case SSR: return pair(this.#status)
      case SMR: return pair(this.#mode)
      case SCR: return pair(this.#setup)
      case SE: return this.#on[0] | this.#on[1] << 1                                    // the "start" half reads 0
      case ST: return this.#clocks << 16                                                // the "stop" half reads 0
      case SO: return this.#out
      case SOL: return this.#level
    }
    return 0
  }

  read(address, size) {
    const offset = address - this.base
    if (offset < SDR || offset > SDR + 3) return super.read(address, size)
    if (size === 4) throw new Error('two serial data registers read at once: not modelled')
    const value = this.#data(offset - SDR >> 1) >> 8 * (offset & 1)
    return size === 1 ? value & 0xFF : value
  }

  write(address, size, value) {
    const offset = address - this.base
    if (offset < SDR || offset > SDR + 3) return super.write(address, size, value)
    if (size === 4) throw new Error('two serial data registers written at once: not modelled')
    const channel = offset - SDR >> 1
    if (!this.#on[channel]) { this.#divider[channel] = size === 1 ? 0 : value >> 9 & 0x7F; return }       // a byte written while it stands still clears them
    if (channel === 1 || !(this.#setup[0] & TXE)) return
    if (this.#status[0] & BFF) this.#status[0] |= OVF                                   // the byte that waited is lost
    this.#buffer[0] = value & 0xFF; this.#status[0] |= BFF
    if (!this.#sending) this.#load()
  }

  set(offset, value, mask) {
    const pair = (list, kept) => { for (const n of [0, 1]) { const m = mask >>> 16 * n & 0xFFFF; list[n] = (list[n] & ~m | value >>> 16 * n & m) & kept } }
    switch (offset) {
      case SIR: for (const n of [0, 1]) this.#status[n] &= ~(value >>> 16 * n & 7); break
      case SMR: pair(this.#mode, 0xFFFF); break
      case SCR: pair(this.#setup, 0xFFFF); break
      case SE: this.#switch(value >>> 16 & 3, 1); break                                 // the upper half is "start"
      case ST:                                                                          // the lower half is "stop", the upper the clock choice
        this.#switch(value & 3, 0)
        this.#clocks = (this.#clocks & ~(mask >>> 16) | value >>> 16) & 0xFF
        break
      case SO: this.#out = (this.#out & ~mask | value) >>> 0; break
      case SOL: this.#level = (this.#level & ~mask | value) >>> 0; break
    }
  }
}
