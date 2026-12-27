// The simulator's clock: one count of processor cycles, and events that fire on it.
// Nothing here reads the real time, so a run with the same inputs always gives the same result.
// Order: by time; events for the same time fire in the order they were added. Times are whole cycles.
// A count stays exact up to 2^53 cycles: about four years of the wheel at 72 MHz.
// An event belongs to the chip, unless it is added as one of the world outside: the motor, the battery and the wheel. When
// the chip loses its power, cut() ends all of the chip's events, and time goes on for the world alone.

// Complain unless t is a whole, exact number of cycles
function whole(t) {
  if (!Number.isSafeInteger(t)) throw new RangeError(`a time must be a whole number of cycles, not ${t}`)
}

// An event. `time` first holds a fraction: V8, the engine of Chrome and Node, keeps a whole number that fits in 32 bits in a
// form of its own until a larger one comes, half a minute into a run, and then makes all the compiled code that used it again.
// The same is done for `now` below, for core.steps, and in timer.js
function made(time, order, run, world) {
  const event = { time: 0.5, order, run, period: 0, cancelled: false, world }
  event.time = time
  return event
}

export class Clock {
  now = 0          // cycles since the start
  #heap = []       // waiting events as a binary heap: the next one is first
  #added = 0       // how many events were ever added: breaks ties between events for the same time
  #dead = false    // the chip has lost its power: only the world's events are taken

  constructor() { this.now = 0.5; this.now = 0 }

  // Fire run() when the clock reaches this time. Returns the event, for cancel(). world: it is not the chip's (see the top)
  at(time, run, world = false) {
    whole(time)
    if (time < this.now) throw new RangeError(`cannot add an event in the past: ${time} is before ${this.now}`)
    const event = made(time, this.#added++, run, world)
    return this.#dead && !world ? event : this.#push(event)
  }

  // Fire run() this many cycles from now
  after(delay, run, world = false) { return this.at(this.now + delay, run, world) }

  // Fire run() every period cycles, first one period from now. It keeps to exact multiples: no drift
  every(period, run) {
    whole(period)
    if (period < 1) throw new RangeError(`a period must be at least one cycle, not ${period}`)
    const event = this.at(this.now + period, run)
    event.period = period
    return event
  }

  // An event that has just fired, for a new time: as at(), without making a new one
  again(event, time) {
    event.time = time; event.order = this.#added++
    return this.#dead && !event.world ? event : this.#push(event)
  }

  // Take an event back. Cancelling twice, or after it has fired, does nothing
  cancel(event) { event.cancelled = true }

  // The chip has lost its power: its events end here, and it can add no more. The world's stay, in their order
  cut() {
    this.#dead = true
    const kept = this.#heap.filter(event => event.world && !event.cancelled)
    this.#heap = []
    for (const event of kept) this.#push(event)
  }

  // The time of the next event, or Infinity. The processor may run up to here without missing anything
  next() {
    const heap = this.#heap
    if (heap.length === 0) return Infinity
    if (heap[0].cancelled) { this.#drop(); return heap.length ? heap[0].time : Infinity }
    return heap[0].time
  }

  // Move the clock to this time, firing every event due on the way. During an event, now is that event's time
  advance(to) {
    whole(to)
    if (to < this.now) throw new RangeError(`the clock cannot go backwards: ${to} is before ${this.now}`)
    if (this.#heap.length === 0 || this.#heap[0].time > to) { this.now = to; return }          // nothing is due: the usual case when a register is used
    while (this.next() <= to) {
      const event = this.#pop()
      this.now = event.time
      if (event.period) { event.time += event.period; event.order = this.#added++; this.#push(event) }   // before run(), so that it can cancel itself
      event.run()
    }
    this.now = to
  }

  // The clock's time in seconds, for a processor of this many cycles a second
  seconds(hz) { return this.now / hz }

  // True if event a comes before event b
  static #before(a, b) { return a.time < b.time || (a.time === b.time && a.order < b.order) }

  // Remove cancelled events from the front
  #drop() { while (this.#heap.length && this.#heap[0].cancelled) this.#pop() }

  // Add to the heap: put it last, then move it up while it comes before its parent
  #push(event) {
    const heap = this.#heap
    let i = heap.length
    heap.push(event)
    while (i > 0) {
      const parent = (i - 1) >> 1
      if (!Clock.#before(event, heap[parent])) break
      heap[i] = heap[parent]; i = parent
    }
    heap[i] = event
    return event
  }

  // Take the first event from the heap: move the last one to the front, then down while a child comes before it
  #pop() {
    const heap = this.#heap, first = heap[0], last = heap.pop()
    if (heap.length) {
      let i = 0
      for (;;) {
        let child = 2 * i + 1
        if (child >= heap.length) break
        if (child + 1 < heap.length && Clock.#before(heap[child + 1], heap[child])) child++
        if (!Clock.#before(heap[child], last)) break
        heap[i] = heap[child]; i = child
      }
      heap[i] = last
    }
    return first
  }
}
