// An analogue-to-digital converter of the chip, as far as KingSong's program uses one. It has two lists of inputs:
//   - the first ("regular") is measured when the program says, or over and over, one result at a time in one register, with
//     a request to the transfer controller for each;
//   - the second ("injected", up to four inputs) runs on a trigger from a timer, breaks into the first, keeps each result in
//     its own register, and can end with an interrupt. KingSong measures the motor currents this way, once in every PWM period.
// Written from memory of the STM32F103 manual (RM0008); the manual was not opened. A conversion takes the input's sample
// time plus 12.5 periods of the converter's clock.
//
// An input is a number from 0 (0 V) to 1 (the reference voltage), given by input(n) at the end of the conversion.
// Not here: two converters working as a pair, the watchdog on a level, discontinuous lists, and every trigger but the
// program's own for the first list. Calibration takes no time. The interrupt is asked for once when a list ends.

import { Part } from './bus.js'

const SR = 0x00, CR1 = 0x04, CR2 = 0x08, SMPR1 = 0x0C, SMPR2 = 0x10, JOFR1 = 0x14, SQR1 = 0x2C, SQR2 = 0x30, SQR3 = 0x34, JSQR = 0x38, JDR1 = 0x3C, DR = 0x4C
const EOC = 2, JEOC = 4, JSTRT = 8, STRT = 16
const ADON = 1, CONT = 2, CAL = 4, RSTCAL = 8, DMA = 0x100, ALIGN = 0x800, JEXTTRIG = 0x8000, EXTTRIG = 0x100000, JSWSTART = 0x200000, SWSTART = 0x400000
const SAMPLE = [3, 15, 27, 57, 83, 111, 143, 479]           // sample times in half periods: 1.5, 7.5, 13.5, 28.5, 41.5, 55.5, 71.5, 239.5

export class Converter extends Part {
  transfer = null                // called after each result of the first list, if the program asked for transfers
  #r = new Uint32Array(0x50 >> 2)
  #first = { at: 0, event: null, waiting: false }           // the first list: place in it, the conversion under way
  #second = { at: 0, event: null, raw: [0, 0, 0, 0] }

  // irq: the converter's interrupt number. input(n): the level of input n. period: processor cycles in one period of the converter's clock
  constructor({ clock, system, irq, input, period }) {
    super()
    this.clock = clock; this.system = system; this.irq = irq; this.input = input; this.period = period
  }

  // Processor cycles to convert input n
  #time(n) { return (SAMPLE[this.#r[(n < 10 ? SMPR2 : SMPR1) >> 2] >>> 3 * (n < 10 ? n : n - 10) & 7] + 25) * this.period / 2 }

  // The input's level as a number from 0 to 4,095
  #measure(n) { return Math.min(4095, Math.max(0, Math.floor(this.input(n) * 4096))) }

  // The input at this place (from 0) in the first list: five bits each, six to a register
  #listed(k) { return this.#r[(k < 6 ? SQR3 : k < 12 ? SQR2 : SQR1) >> 2] >>> 5 * (k % 6) & 31 }

  // Start the first list from its beginning
  #begin() {
    const first = this.#first
    if (first.event) this.clock.cancel(first.event)
    first.at = 0; this.#r[SR >> 2] |= STRT
    this.#convert()
  }

  // Convert the input at the present place of the first list, unless the second list is running: it starts this again when done
  #convert() {
    const first = this.#first, r = this.#r, input = this.#listed(first.at)
    first.event = null; first.waiting = true
    if (this.#second.event) return
    first.event = this.clock.after(this.#time(input), () => {
      first.event = null; first.waiting = false
      r[DR >> 2] = this.#measure(input) << (r[CR2 >> 2] & ALIGN ? 4 : 0)
      r[SR >> 2] |= EOC
      if (r[CR1 >> 2] & 0x20) this.system.request(this.irq)
      if (r[CR2 >> 2] & DMA) this.transfer?.()
      const last = r[CR1 >> 2] & 0x100 ? r[SQR1 >> 2] >>> 20 & 15 : 0                  // without "scan", only the first of the list
      if (first.at < last) first.at++
      else if (r[CR2 >> 2] & CONT) first.at = 0
      else return
      this.#convert()
    })
  }

  // A trigger from outside for the second list. source is the number the program chooses it by: 0 is timer 1's trigger output
  external(source) {
    const control = this.#r[CR2 >> 2]
    if (control & ADON && control & JEXTTRIG && (control >>> 12 & 7) === source) this.#inject()
  }

  // Run the second list. It has 1 to 4 inputs, and uses the last places of its register
  #inject() {
    const second = this.#second, first = this.#first, r = this.#r
    if (second.event) return
    if (first.event) { this.clock.cancel(first.event); first.event = null }
    const count = (r[JSQR >> 2] >>> 20 & 3) + 1
    second.at = 0; r[SR >> 2] |= JSTRT
    const next = () => {
      const input = r[JSQR >> 2] >>> 5 * (4 - count + second.at) & 31
      second.event = this.clock.after(this.#time(input), () => {
        second.raw[second.at] = this.#measure(input)
        if (++second.at < count) return next()
        second.event = null
        r[SR >> 2] |= JEOC | EOC
        if (r[CR1 >> 2] & 0x80) this.system.request(this.irq)
        if (first.waiting) this.#convert()
      })
    }
    next()
  }

  get(offset) {
    const r = this.#r
    if (offset === DR) { r[SR >> 2] &= ~EOC; return r[DR >> 2] }
    if (offset >= JDR1 && offset < JDR1 + 16) {             // a result of the second list: less its offset, as a signed 16-bit number
      const k = offset - JDR1 >> 2, value = this.#second.raw[k] - (r[(JOFR1 >> 2) + k] & 0xFFF)
      return (r[CR2 >> 2] & ALIGN ? value << 3 : value) & 0xFFFF
    }
    return r[offset >> 2] ?? 0
  }

  set(offset, value, mask) {
    const r = this.#r, i = offset >> 2
    if (i >= r.length || offset >= JDR1) return
    if (offset === SR) { r[i] &= value | ~mask; return }    // a flag is cleared by writing 0 to it
    const before = r[i]
    r[i] = (before & ~mask | value) >>> 0
    if (offset !== CR2) return
    const now = r[i]
    r[i] = now & ~(CAL | RSTCAL | SWSTART | JSWSTART)        // these four read back as 0 once done, and here they are done at once
    if (!(now & ADON)) {                                     // switched off: stop everything
      for (const list of [this.#first, this.#second]) { if (list.event) this.clock.cancel(list.event); list.event = null }
      this.#first.waiting = false
      return
    }
    if (!(before & ADON)) return                             // the first "on" only wakes the converter up
    const chosen = now & EXTTRIG && (now >>> 17 & 7) === 7
    if ((now & SWSTART && chosen) || now === before) this.#begin()
    if (now & JSWSTART && now & JEXTTRIG && (now >>> 12 & 7) === 7) this.#inject()
  }
}
