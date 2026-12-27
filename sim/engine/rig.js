// The rig: several machines side by side, each with its own processor, clock and speed, and the wires between them.
// The controller's chip, the display's and the battery's are each a machine; the rig keeps them at the same time.
//
// Time: the rig counts in a unit that every machine's cycle is a whole number of: for 72 MHz and 64 MHz that is 1/576,000,000 s.
// "At time t" a machine stands at its first instruction boundary at or after t, so it is never behind, and ahead by less
// than one instruction.
// Order: time is cut into beats (0.1 ms unless another is given), always at the same moments, whatever the caller asks for.
// In each beat the machines run one after another, in the order they were added. So the run is the same for any slice size.
// Beats are only there for wires of the second kind below. Without one, each machine runs in one go to the time asked for: it
// stands and answers the same however its run is cut up, and stopping two chips 10,000 times a second is not free.
// Wires are of two kinds:
//   - One machine leads (an SPI master, or the driver of a pin). When it uses the wire in the middle of its run, the rig first
//     brings the other machine up to that very time, so the other end answers with what it had then. This is exact. The
//     machine that leads must be added first, and the other end must not lead a wire back.
//   - Both ends talk when they like (a serial line). What one end sends is handed to the other at the next beat, when both
//     stand at the same time. That adds up to one beat of delay, which the real wire does not have.
// The same programs and inputs always give the same run.

// The greatest common divisor
const gcd = (a, b) => { while (b) [a, b] = [b, a % b]; return a }

export class Rig {
  now = 0                        // the rig's time, in its own unit
  unit = 1                       // units a second
  beats = false                  // does anything wait for a beat? SerialWire sets it; so must anyone else who uses post()
  #members = new Map()           // machine -> { per: units in one of its cycles, running, from: its clock's time when it was added }
  #posted = []                   // what waits for the next beat
  #beat = 0                      // units in a beat; 0 until the rig starts
  #quantum

  // quantum: the length of a beat in seconds
  constructor({ quantum = 0.0001 } = {}) { this.#quantum = quantum }

  // Add a machine. Its speed is machine.hz. It may have run before, as a battery pack has when the wheel is switched on: the rig counts from here
  add(machine) {
    if (this.#beat) throw new Error('the rig has started: a machine cannot be added now')
    this.#members.set(machine, { per: 1, running: false, from: machine.clock.now })
    let unit = 1
    for (const m of this.#members.keys()) unit = unit / gcd(unit, m.hz) * m.hz
    this.unit = unit
    for (const [m, member] of this.#members) member.per = unit / m.hz
    return machine
  }

  // The place of a machine among those added, from 0; -1 if it was not added
  order(machine) { return [...this.#members.keys()].indexOf(machine) }

  // A machine's own time now, in the rig's unit. In the middle of its run this is the time of the instruction or event at work
  time(machine) { const member = this.#members.get(machine); return (machine.clock.now - member.from) * member.per }

  // Bring a machine up to a time, if it is behind. A machine that has stopped for good stays where it is
  until(machine, time) {
    const member = this.#members.get(machine), target = member.from + Math.ceil(time / member.per)
    if (machine.clock.now >= target) return
    if (member.running) throw new Error('two machines wait for each other: a wire leads back to the machine that is running')
    member.running = true
    try { while (machine.clock.now < target && !machine.stopped) machine.run(Math.ceil((target - machine.clock.now) / machine.cycles)) }
    finally { member.running = false }
  }

  // Do this at the next beat, when every machine stands at the same time
  post(run) { if (!this.beats) throw new Error('nothing is handed over at a beat until rig.beats is set'); this.#posted.push(run) }

  // Run every machine up to this time, in the rig's unit
  to(time) {
    if (!this.#beat) this.#beat = Math.max(1, Math.round(this.#quantum * this.unit))
    const beat = this.#beat
    if (!this.beats) { if (time > this.now) { for (const machine of this.#members.keys()) this.until(machine, time); this.now = time } return }
    while (this.now < time) {
      const edge = Math.min(time, (Math.floor(this.now / beat) + 1) * beat)
      for (const machine of this.#members.keys()) this.until(machine, edge)
      this.now = edge
      if (edge % beat === 0 && this.#posted.length) { const posted = this.#posted; this.#posted = []; for (const run of posted) run() }
    }
  }

  // Run every machine for this many seconds
  run(seconds) { this.to(this.now + Math.round(seconds * this.unit)) }

  // The units in a beat; 0 until the rig starts
  get beat() { return this.#beat }

  // The rig's time in seconds
  get seconds() { return this.now / this.unit }
}

// An SPI bus between two machines. from: { machine, spi, pins, pin } is the master, with its select output if it has one.
// to: { machine, spi, pins, pin } is the slave, with its select input if it has one. A byte goes each way when the
// master's byte ends; the slave is brought up to that time first. A byte nobody hears comes back as 0: the real line is
// not driven then, and what the master reads there is not known. Bits are not modelled: if the two ends are set to
// different clock edges, bit orders or word lengths, the byte still passes whole, and is counted in `skewed`.
const FORMAT = 0x883                                 // control register 1: clock phase and rest level, bit order, word length

export class SpiWire {
  bytes = 0                      // bytes the master clocked
  unheard = 0                    // of those, bytes the slave did not hear: switched off, or not selected
  skewed = 0                     // bytes passed while the two ends' settings differed: on a real wire they would be garbled
  selects = []                   // the last levels of the select line, up to 16
  watch = null                   // called with (byte out, byte back) for every byte
  select = null                  // called with the level when the select line changes

  constructor(rig, from, to) {
    if (rig.order(from.machine) < 0 || rig.order(from.machine) >= rig.order(to.machine)) throw new Error('the master must be added to the rig before the slave')
    from.spi.exchange = out => {
      rig.until(to.machine, rig.time(from.machine))
      const heard = to.spi.clocked(out), back = heard ?? 0
      this.bytes++
      if (heard === null) this.unheard++
      else if ((from.spi.get(0) ^ to.spi.get(0)) & FORMAT) this.skewed++
      this.watch?.(out, back)
      return back
    }
    if (from.pins) {
      // The select line rests high until the master drives it
      const select = level => { to.spi.selected = level === 0; to.pins?.drive(to.pin, level) }
      select(1)
      from.pins.watch(from.pin, level => {
        rig.until(to.machine, rig.time(from.machine))
        select(level)
        this.select?.(level)
        this.selects.push(level); if (this.selects.length > 16) this.selects.shift()
      })
    }
  }
}

// How far apart the two ends' bit times may be for a byte to arrive: 3 parts in 100. Our own limit, not from a document
const TOLERANCE = 0.03

// A serial line between two machines, both ways. a, b: { machine, serial }. A byte that one end has sent is handed to the
// other end at the rig's next beat, and arrives there one byte time later, as serial.js has it. A byte sent at a speed
// the other end does not listen at does not arrive: on a real line it would arrive as noise, which serial.js does not model.
export class SerialWire {
  passed = [0, 0]                // bytes handed over: from a to b, from b to a
  garbled = [0, 0]               // bytes not handed over because the speeds differ
  watch = null                   // called with (direction 0 or 1, byte) when a byte is handed over

  // steady: each byte is handed on exactly one beat after it was sent, so that bytes keep their distance whatever the beat's length. A receiver
  // that takes a gap for a message's end needs this once a beat is longer than a byte. Without it a byte comes at the beat itself
  constructor(rig, a, b, { steady = false } = {}) {
    for (const end of [a, b]) if (rig.order(end.machine) < 0) throw new Error('both machines must be added to the rig first')
    rig.beats = true
    const join = (from, to, direction) => {
      from.serial.sent = byte => { const at = rig.time(from.machine); rig.post(() => {
        const sent = from.serial.byteTime / from.machine.hz, heard = to.serial.byteTime / to.machine.hz
        if (!(Math.abs(sent - heard) <= TOLERANCE * sent)) { this.garbled[direction]++; return }
        this.passed[direction]++
        const wait = steady ? Math.round((at + rig.beat - rig.now) / rig.unit * to.machine.hz) : 0
        if (wait > 0) to.machine.clock.after(wait, () => to.serial.feed([byte])); else to.serial.feed([byte])
        this.watch?.(direction, byte)
      }) }
    }
    join(a, b, 0); join(b, a, 1)
  }
}
