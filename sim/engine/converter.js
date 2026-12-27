// An analogue-to-digital converter of the chip, as far as KingSong's program uses one. It has two lists of inputs:
//   - the first ("regular") is measured when the program says, or over and over, one result at a time in one register, with
//     a request to the transfer controller for each;
//   - the second ("injected", up to four inputs) runs on a trigger from a timer, breaks into the first, keeps each result in
//     its own register, and can end with an interrupt. KingSong measures the motor currents this way, once in every PWM period.
// It follows the chip's manual (RM0008 Rev 21, chapter 11). A conversion takes the input's sample time plus 12.5 periods of
// the converter's clock.
//
// An input is a number from 0 (0 V) to 1 (the reference voltage), given by input(n) at the end of the conversion.
// Not here: two converters working as a pair, the watchdog on a level, discontinuous lists, and every trigger but the
// program's own for the first list. Calibration takes no time. The interrupt is asked for once when a list ends.
//
// Speed: KingSong's controller has converter 2 measure one input sixteen times in every PWM period, 256,000 times a second,
// and never looks at a result (docs/controller/reference.md, "Board wiring"). So while the first list asks for no transfer and
// no interrupt, it gets one clock event, at its end, and not one for each conversion. When something looks at the converter
// or changes it before that, the conversions done by then are worked out from the time (#land), and if the change matters to
// the list it goes on with one event for each conversion (#part). What the program can see is the same, with one exception:
// if it reads a result in the middle of such a list, the input is measured at that moment, less than one conversion later
// than it should be. That can happen once: after a first read of the result register every conversion has its event again.
// One case is decided here and not by the order of events: a trigger in the very cycle in which a conversion ends comes
// before that end, because it was planned earlier. `quick: false` leaves all of this out; test/converter.test.js compares.
//
// The display's converter measures one input over and over, 42,000 times a second, and has each result copied to one place
// in RAM. With `coast` set (feed.js has it) such a list has no clock event at all while coast.may() says so: settle(time) works
// out what is owed by then, and is called when anything looks at that place in RAM, at the converter or at the transfer
// controller, or changes them, and at the end of every run. Of the results owed, only the last are measured and copied, each
// for its own time: the ones before them were written over with nobody looking.

import { Part } from './bus.js'

const SR = 0x00, CR1 = 0x04, CR2 = 0x08, SMPR1 = 0x0C, SMPR2 = 0x10, JOFR1 = 0x14, SQR1 = 0x2C, SQR2 = 0x30, SQR3 = 0x34, JSQR = 0x38, JDR1 = 0x3C, DR = 0x4C
const EOC = 2, JEOC = 4, JSTRT = 8, STRT = 16
const ADON = 1, CONT = 2, CAL = 4, RSTCAL = 8, DMA = 0x100, ALIGN = 0x800, JEXTTRIG = 0x8000, EXTTRIG = 0x100000, JSWSTART = 0x200000, SWSTART = 0x400000
const MATTERS = ADON | CONT | DMA | ALIGN              // the bits of control register 2 that a running first list depends on
const SAMPLE = [3, 15, 27, 57, 83, 111, 143, 479]           // sample times in half periods: 1.5, 7.5, 13.5, 28.5, 41.5, 55.5, 71.5, 239.5

export class Converter extends Part {
  counted = null                 // called with the input's number for every measurement, also those that nobody looks at: for those who count.
                                 // A second value, if there is one, says how many measurements it was
  // For a list that needs no clock event (see the top): { may(), hold(), release(), least(n) }. may(): can its results be put
  // off? hold() and release(): it begins, it ends. least(n): of n results owed, how many of the last must be made
  coast = null
  #far = null                    // that list while it runs: { from: when the conversion under way began, each: cycles for one, input }
  transfer = null                // called after each result of the first list, if the program asked for transfers
  #r = new Uint32Array(0x50 >> 2)
  // The first list: the place in it, the event for the end of the conversion under way, and whether that is still to be done.
  // With one event for all of the list: when that began, when each conversion from place `at` on ends, counted from there
  // (null otherwise), and how many of them have been noticed as done
  #first = { at: 0, event: null, waiting: false, from: 0, ends: null, seen: 0 }
  #whole = null                  // `ends` of the whole list, while its settings stay as they are
  #read = false                  // someone has read the result register: the first list's results matter
  #second = { at: 0, event: null, raw: [0, 0, 0, 0] }

  // irq: the converter's interrupt number. input(n, time): the level of input n at that time. period: processor cycles in one period of the converter's clock
  // quick: a list whose results go nowhere has one clock event (see the top)
  constructor({ clock, system, irq, input, period, quick = true }) {
    super()
    this.quick = quick
    this.clock = clock; this.system = system; this.irq = irq; this.input = input; this.period = period
  }

  // Processor cycles to convert input n
  #time(n) { return (SAMPLE[this.#r[(n < 10 ? SMPR2 : SMPR1) >> 2] >>> 3 * (n < 10 ? n : n - 10) & 7] + 25) * this.period / 2 }

  // The input's level at this time as a number from 0 to 4,095
  #level(n, time) { return Math.min(4095, Math.max(0, Math.floor(this.input(n, time) * 4096))) }
  #measure(n) { this.counted?.(n); return this.#level(n, this.clock.now) }

  // The input at this place (from 0) in the first list: five bits each, six to a register
  #listed(k) { return this.#r[(k < 6 ? SQR3 : k < 12 ? SQR2 : SQR1) >> 2] >>> 5 * (k % 6) & 31 }

  // The last place of the first list that is measured: without "scan", only the first
  #last() { return this.#r[CR1 >> 2] & 0x100 ? this.#r[SQR1 >> 2] >>> 20 & 15 : 0 }

  // Start the first list from its beginning
  #begin() {
    const first = this.#first
    if (first.event) this.clock.cancel(first.event)
    first.at = 0; first.ends = null; this.#r[SR >> 2] |= STRT
    this.#convert()
  }

  // Convert the input at the present place of the first list, unless the second list is running: it starts this again when done
  #convert() {
    const first = this.#first, r = this.#r
    first.event = null; first.waiting = true
    if (this.#second.event) return
    if (this.quick && !this.#read && !(r[CR1 >> 2] & 0x20) && !(r[CR2 >> 2] & DMA) && first.at < this.#last()) return this.#rest()
    const input = this.#listed(first.at)
    if (this.coast !== null && (r[CR2 >> 2] & (CONT | DMA)) === (CONT | DMA) && !(r[CR1 >> 2] & 0x20) && this.#last() === 0 && this.coast.may()) {
      this.#far = { from: this.clock.now, each: this.#time(input), input }
      return this.coast.hold()
    }
    this.#single(input, this.clock.now + this.#time(input))
  }

  // The event for the end of one conversion of the first list
  #single(input, time) {
    const first = this.#first, r = this.#r
    first.event = this.clock.at(time, () => {
      first.event = null; first.waiting = false
      this.#result(input)
      if (r[CR1 >> 2] & 0x20) this.system.request(this.irq)
      if (r[CR2 >> 2] & DMA) this.transfer?.()
      this.#next()
    })
  }

  // A list with no clock event: make the results that are owed by this time
  settle(time) {
    const far = this.#far
    if (far === null || time < far.from + far.each) return
    const owed = Math.floor((time - far.from) / far.each), r = this.#r
    far.from += owed * far.each                              // first of all: the copies below look at this converter, too
    if (this.counted !== null) this.counted(far.input, owed)
    for (let k = this.coast.least(owed) - 1; k >= 0; k--) {
      r[DR >> 2] = this.#level(far.input, far.from - k * far.each) << (r[CR2 >> 2] & ALIGN ? 4 : 0)
      r[SR >> 2] |= EOC
      this.transfer?.()
    }
  }

  // Give such a list an event for each conversion again, from the one under way on
  #back() {
    const far = this.#far
    if (far === null) return
    this.settle(this.clock.now)
    this.#far = null; this.coast.release()
    this.#single(far.input, far.from + far.each)
  }

  // For coast's owner: what may() answered can have changed
  recoast() { if (this.#far !== null && !this.coast.may()) this.#back() }

  // For coast's owner: the chip has lost its power, so no conversion comes any more
  halt() { if (this.#far !== null) { this.#far = null; this.coast.release() } }

  // The result of a conversion of the first list
  #result(input) {
    const r = this.#r
    r[DR >> 2] = this.#measure(input) << (r[CR2 >> 2] & ALIGN ? 4 : 0)
    r[SR >> 2] |= EOC
  }

  // After a conversion of the first list: the next place, or the first again if the list runs over and over
  #next() {
    const first = this.#first
    if (first.at < this.#last()) first.at++
    else if (this.#r[CR2 >> 2] & CONT) first.at = 0
    else return
    this.#convert()
  }

  // One event for the rest of the first list
  #rest() {
    const first = this.#first, last = this.#last()
    let ends = first.at === 0 ? this.#whole : null
    if (ends === null) {
      let end = 0
      ends = []
      for (let k = first.at; k <= last; k++) { end += this.#time(this.#listed(k)); ends.push(end) }
      if (first.at === 0) this.#whole = ends
    }
    first.from = this.clock.now; first.ends = ends; first.seen = 0
    first.event = this.clock.at(first.from + ends[ends.length - 1], this.#finish)
  }

  // For those who count: the conversions of a list with one event that were passed over, up to the one numbered `to`
  #passed(to) { const first = this.#first; for (let k = first.seen; k < to; k++) this.counted(this.#listed(first.at + k)) }

  // The end of a list with one event: its last result is measured now, on time
  #finish = () => {
    const first = this.#first
    if (this.counted !== null) this.#passed(first.ends.length - 1)
    first.event = null; first.waiting = false; first.ends = null
    first.at = this.#last()
    this.#result(this.#listed(first.at))
    this.#next()
  }

  // A list with one event: work out what it has done up to this cycle, or with `before` up to the cycle before it.
  // Its last conversion is left to its event
  #land(before = false) {
    const first = this.#first, passed = this.clock.now - first.from - (before ? 1 : 0)
    let done = first.seen
    while (done < first.ends.length - 1 && first.ends[done] <= passed) done++
    if (done === first.seen) return
    if (this.counted !== null) this.#passed(done - 1)
    first.seen = done
    this.#result(this.#listed(first.at + done - 1))
  }

  // Give a list with one event, worked out up to now, an event for each conversion again
  #part() {
    const first = this.#first, end = first.from + first.ends[first.seen]
    this.clock.cancel(first.event)
    first.at += first.seen; first.ends = null
    this.#single(this.#listed(first.at), end)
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
    this.#back()
    if (first.ends !== null) { this.#land(true); first.at += first.seen; first.ends = null }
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
    if (this.#far !== null) this.settle(this.clock.now)
    const r = this.#r, first = this.#first
    if (first.ends !== null && (offset === SR || offset === DR)) this.#land()
    if (offset === DR) {
      this.#read = true
      if (first.ends !== null) this.#part()
      r[SR >> 2] &= ~EOC                                     // reading the result clears "done"
      return r[DR >> 2]
    }
    if (offset >= JDR1 && offset < JDR1 + 16) {             // a result of the second list: less its offset, as a signed 16-bit number
      const k = offset - JDR1 >> 2, value = this.#second.raw[k] - (r[(JOFR1 >> 2) + k] & 0xFFF)
      return (r[CR2 >> 2] & ALIGN ? value << 3 : value) & 0xFFFF
    }
    return r[offset >> 2] ?? 0
  }

  set(offset, value, mask) {
    const r = this.#r, i = offset >> 2, first = this.#first
    if (i >= r.length || offset >= JDR1) return
    this.#back()
    const shapes = offset === CR1 || offset === SMPR1 || offset === SMPR2 || (offset >= SQR1 && offset <= SQR3)      // sets which inputs, how many, how long
    if (first.ends !== null) {                               // a list with one event: does this write matter to it?
      this.#land()
      const changed = (r[i] ^ value) & mask
      if (offset === CR2 ? changed & MATTERS : shapes) this.#part()
    }
    if (shapes) this.#whole = null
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
