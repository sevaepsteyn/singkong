// Tests for the rig: several machines, each with its own processor and speed, run side by side and joined by wires.
// The programs are written here with the tests' small assembler; the expected bytes and times are worked out by hand.
// No firmware is needed. Run: node --test sim/engine/test/rig.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Machine } from '../machine.js'
import { Spi } from '../spi.js'
import { Serial } from '../serial.js'
import { Pins } from '../pins.js'
import { Rig, SpiWire, SerialWire } from '../rig.js'
import { Thumb } from './thumb.js'

const BASE = 0x08000000, LOG = 0x20000100, SPI = 0x40003800, PORT = 0x40011400, LINE = 0x40013800
const FAST = 72_000_000, SLOW = 64_000_000              // the controller's and the display's speeds
const COUNT = 20

// A machine of this speed with a program, and the parts given as [address, part]
function machine(hz, program, parts) {
  const m = new Machine({ hz })
  for (const [address, part] of parts(m)) m.bus.add(address, 0x400, part)
  m.load(BASE, program.image(BASE)); m.reset(BASE)
  return m
}

// The first bytes of a machine's log
const log = (m, count) => Array.from({ length: count }, (_, i) => m.core.read8(LOG + i))

// SPI master: switch the bus on at 1/8 of the clock, then send 1, 2, 3 ... COUNT, and log each byte that comes back.
// With `select`, pin 2 of the port is an output: low before the first byte, high again after byte number `select`
function master(select = 0) {
  const p = new Thumb().set(0, SPI).set(3, LOG)
  if (select) p.set(4, PORT).set(1, 0x44444344).str(1, 4, 0).movs(5, 4).str(5, 4, 0x14)       // output; then low through the "clear" register
  p.set(1, 0x354).str(1, 0, 0).movs(1, 1)                 // control: master, on, clock / 8, selected by the program
  p.at('next').str(1, 0, 0xC)
    .at('wait').ldr(2, 0, 8).lsls(2, 2, 31).beq('wait')   // until a byte has come
    .ldr(2, 0, 0xC).strb(2, 3, 0).adds(3, 1)
  if (select) p.cmp(1, select).bne('on').str(5, 4, 0x10).at('on')                               // high through the "set" register
  return p.adds(1, 1).cmp(1, COUNT + 1).bne('next').at('end').b('end')
}

// SPI slave: switch on, offer 0x80, then log each byte that comes and offer it back with 0x80 added.
// control: 0x240 to listen always (selected by the program), 0x040 to listen while the select pin is low
function slave(control = 0x240) {
  return new Thumb().set(0, SPI).set(3, LOG).set(1, control).str(1, 0, 0).movs(1, 0x80).str(1, 0, 0xC)
    .at('wait').ldr(2, 0, 8).lsls(2, 2, 31).beq('wait')
    .ldr(2, 0, 0xC).strb(2, 3, 0).adds(3, 1).adds(2, 0x80).str(2, 0, 0xC).b('wait')
}

// Two machines on an SPI wire. Returns everything, with a list of [master's cycle, byte out, byte back] for each byte
function pair({ select = 0, quantum, control = select ? 0x040 : 0x240 } = {}) {
  let spiA, spiB, pinsA, pinsB
  const a = machine(FAST, master(select), m => [[SPI, spiA = new Spi({ clock: m.clock, system: m.system, irq: 51, scale: 1 })], [PORT, pinsA = new Pins()]])
  const b = machine(SLOW, slave(control), m => [[SPI, spiB = new Spi({ clock: m.clock, system: m.system, irq: 36, scale: 1 })], [PORT, pinsB = new Pins()]])
  const rig = new Rig(quantum ? { quantum } : {})
  rig.add(a); rig.add(b)
  const wire = new SpiWire(rig, { machine: a, spi: spiA, ...(select ? { pins: pinsA, pin: 2 } : {}) }, { machine: b, spi: spiB, ...(select ? { pins: pinsB, pin: 12 } : {}) })
  const seen = []
  wire.watch = (out, back) => seen.push([a.clock.now, out, back, b.core.steps])
  return { rig, a, b, wire, seen, spiB, pinsB }
}

test('the rig counts time in a unit that every machine\'s cycle divides, and brings each machine to the time asked for', () => {
  const { rig, a, b } = pair()
  assert.equal(rig.unit, 576_000_000)
  rig.run(0.001)
  assert.equal(rig.seconds, 0.001)
  // Each machine stands at the first instruction boundary at or after the time: 72,000 and 64,000 cycles are both boundaries
  assert.equal(a.clock.now, 72_000)
  assert.equal(b.clock.now, 64_000)
  rig.run(1 / 576_000_000)                                 // one unit more: each machine runs one instruction
  assert.deepEqual([a.clock.now, b.clock.now], [72_002, 64_002])
})

test('a machine that ran before it joined counts from when it joined', () => {
  const idle = () => machine(SLOW, new Thumb().at('end').b('end'), () => []), old = idle(), rig = new Rig()
  old.run(500); assert.equal(old.clock.now, 1000)                                  // 500 instructions of 2 cycles
  rig.add(old); rig.add(idle()); assert.equal(rig.time(old), 0)
  rig.run(0.001); assert.equal(old.clock.now, 65_000); assert.equal(rig.time(old), rig.now)
})

test('a machine cannot join a rig that has started', () => {
  const { rig } = pair()
  rig.run(0.0001)
  assert.throws(() => rig.add(new Machine()), /started/)
})

test('an SPI master and slave swap counted bytes', () => {
  const { rig, a, b, wire, seen, spiB } = pair()
  rig.run(0.0005)
  assert.deepEqual(log(b, COUNT + 1), [...Array.from({ length: COUNT }, (_, i) => i + 1), 0])
  // The slave's answer to a byte goes back with the next byte: first the 0x80 it offered at the start
  assert.deepEqual(log(a, COUNT + 1), [...Array.from({ length: COUNT }, (_, i) => 0x80 + i), 0])
  assert.deepEqual([wire.bytes, wire.unheard, spiB.underruns], [COUNT, 0, 0])
  // The first byte is written by the master's 19th instruction, which begins at cycle 36, and takes 8 bits of 8 cycles each
  assert.deepEqual(seen[0].slice(0, 3), [36 + 64, 1, 0x80])
  // At each byte the slave stands at its first instruction boundary at or after the master's time
  for (const [cycle, , , steps] of seen) assert.equal(steps, Math.ceil(cycle * 8 / 9 / 2), `at the master's cycle ${cycle}`)
})

// Everything a run leaves behind that the slice size could change
const left = ({ rig, a, b, seen, wire }) => ({ seen, time: rig.now, a: [...a.core.r, a.clock.now], b: [...b.core.r, b.clock.now], logs: [log(a, 32), log(b, 32)], bytes: wire.bytes })

test('the run is the same whatever the size of the slices: one unit of time, odd sizes, 20 ms', () => {
  const whole = pair(); whole.rig.run(0.02)
  const expected = left(whole)
  assert.equal(expected.seen.length, COUNT)
  const tiny = pair(); for (let i = 0; i < 40_000; i++) tiny.rig.to(tiny.rig.now + 1 + i % 7)
  tiny.rig.to(expected.time)
  assert.deepEqual(left(tiny), expected)
  const odd = pair(); for (const s of [0.000_001, 0.000_333, 0.000_05, 0.019_616]) odd.rig.run(s)
  assert.deepEqual(left(odd), expected)
})

test('the rig agrees with the simplest scheduler: one instruction at a time, whichever machine is behind', () => {
  const fast = pair(); fast.rig.run(0.0005)
  // The same machines and parts, joined by hand: the slave is always at or just past the master's time
  let spiA, spiB
  const a = machine(FAST, master(), m => [[SPI, spiA = new Spi({ clock: m.clock, system: m.system, irq: 51, scale: 1 })]])
  const b = machine(SLOW, slave(), m => [[SPI, spiB = new Spi({ clock: m.clock, system: m.system, irq: 36, scale: 1 })]])
  const seen = []
  spiA.exchange = out => { const back = spiB.clocked(out); seen.push([a.clock.now, out, back, b.core.steps]); return back }
  while (a.clock.now < 36_000) { if (b.clock.now * 9 < a.clock.now * 8) b.run(1); else a.run(1) }
  assert.deepEqual(log(a, 32), log(fast.a, 32))
  assert.deepEqual(log(b, 32), log(fast.b, 32))
  assert.equal(seen.length, COUNT)
  // The same bytes at the same cycles of the master. The slave may be one instruction off here, either way: this
  // scheduler compares the two only between instructions, and a byte ends at the end of one of the master's
  seen.forEach(([cycle, out, back, steps], i) => {
    assert.deepEqual([cycle, out, back], fast.seen[i].slice(0, 3))
    assert.ok(Math.abs(steps - fast.seen[i][3]) <= 1, `byte ${i}: ${steps} against ${fast.seen[i][3]}`)
  })
})

test('a select pin on the wire: the slave hears only while it is low, and its own pin follows', () => {
  const { rig, a, b, wire, pinsB } = pair({ select: 12 })
  assert.equal(pinsB.level(12), 1)                          // nothing has run: the master's pin is not an output yet, the wire rests high
  rig.run(0.0005)
  assert.deepEqual(log(b, 13), [...Array.from({ length: 12 }, (_, i) => i + 1), 0])
  // Unheard bytes come back as 0: that is this wire's choice, the line is not driven then
  assert.deepEqual(log(a, COUNT), [...Array.from({ length: 12 }, (_, i) => 0x80 + i), ...new Array(8).fill(0)])
  assert.deepEqual([wire.bytes, wire.unheard], [COUNT, 8])
  assert.equal(pinsB.level(12), 1)
  assert.deepEqual(wire.selects, [0, 1])
})

test('the wire must lead from a machine that was added to the rig before the one it leads to', () => {
  const { rig, a, b } = pair()
  const spi = m => new Spi({ clock: m.clock, system: m.system, irq: 1, scale: 1 })
  assert.throws(() => new SpiWire(rig, { machine: b, spi: spi(b) }, { machine: a, spi: spi(a) }), /before/)
})

// ---- serial lines ---------------------------------------------------------------------------------------------------

// Switch a serial line on at `rate` clock cycles a bit; then, with `first`, send it and whatever comes back plus one, up to
// COUNT bytes, logging what comes; without, send back each byte that comes with one added
function talker(rate, first) {
  const p = new Thumb().set(0, LINE).set(3, LOG).set(1, rate).str(1, 0, 8).set(1, 0x200C).str(1, 0, 0xC)
  if (first) p.movs(1, first).str(1, 0, 4)
  p.at('wait').ldr(2, 0, 0).lsls(2, 2, 26).bpl('wait')    // until a byte has arrived (status bit 5)
    .ldr(2, 0, 4).strb(2, 3, 0).adds(3, 1).adds(2, 1)
  if (first) p.cmp(2, first + 2 * COUNT).beq('end')
  return p.str(2, 0, 4).b('wait').at('end').b('end')
}

// Two machines on a serial line, at 100,000 bits a second unless the second is given another rate
function line(rate = 640) {
  let serialA, serialB
  const a = machine(FAST, talker(720, 0x21), m => [[LINE, serialA = new Serial({ clock: m.clock, system: m.system, irq: 37, scale: 1 })]])
  const b = machine(SLOW, talker(rate), m => [[LINE, serialB = new Serial({ clock: m.clock, system: m.system, irq: 37, scale: 1 })]])
  const rig = new Rig()
  rig.add(a); rig.add(b)
  const wire = new SerialWire(rig, { machine: a, serial: serialA }, { machine: b, serial: serialB })
  return { rig, a, b, wire }
}

test('two machines pass a count back and forth on a serial line', () => {
  const { rig, a, b, wire } = line()
  rig.run(0.02)
  assert.deepEqual(log(b, COUNT + 1), [...Array.from({ length: COUNT }, (_, i) => 0x21 + 2 * i), 0])
  assert.deepEqual(log(a, COUNT + 1), [...Array.from({ length: COUNT }, (_, i) => 0x22 + 2 * i), 0])
  assert.deepEqual(wire.passed, [COUNT, COUNT])
  assert.deepEqual(wire.garbled, [0, 0])
})

test('a byte takes its own time on the wire, waits for the rig\'s next beat, and then the receiver\'s time: 0.2 to 0.3 ms each way', () => {
  const { rig, a, wire } = line()
  const times = []
  wire.watch = () => times.push(rig.now / rig.unit)
  rig.run(0.02)
  assert.equal(times.length, 2 * COUNT)
  // Handed over on a beat of 0.1 ms, and never sooner than the byte's 0.1 ms after the one before arrived, 0.1 ms after its own beat
  for (const t of times) assert.ok(Math.abs(t * 10_000 - Math.round(t * 10_000)) < 1e-6, `${t} is not on a beat`)
  for (let i = 1; i < times.length; i++) {
    const gap = times[i] - times[i - 1]
    assert.ok(gap > 0.000_199 && gap < 0.000_301, `byte ${i} handed over ${gap} s after the one before`)
  }
  assert.equal(a.core.read8(LOG + COUNT - 1), 0x22 + 2 * (COUNT - 1))
})

test('a serial line is the same whatever the size of the slices', () => {
  const end = ({ rig, a, b, wire }) => ({ time: rig.now, a: [...a.core.r, a.clock.now], b: [...b.core.r, b.clock.now], logs: [log(a, 32), log(b, 32)], passed: wire.passed })
  const whole = line(); whole.rig.run(0.004)
  const pieces = line(); for (const s of [0.000_001, 0.000_333, 0.000_05, 0.000_1, 0.003_516]) pieces.rig.run(s)
  assert.deepEqual(end(pieces), end(whole))
  const small = line(); while (small.rig.now < whole.rig.now) small.rig.to(Math.min(whole.rig.now, small.rig.now + 997))
  assert.deepEqual(end(small), end(whole))
})

test('a steady line hands each byte on one beat after it was sent, however long the beat', () => {
  const idle = hz => machine(hz, new Thumb().at('end').b('end'), () => []), a = idle(FAST), b = idle(SLOW), rig = new Rig({ quantum: 0.001 }), heard = []; rig.add(a); rig.add(b)
  const end = m => ({ machine: m, serial: { byteTime: m.hz / 10_000, feed: ([byte]) => heard.push([byte, b.clock.now / SLOW]) } }), from = end(a)
  new SerialWire(rig, from, end(b), { steady: true })
  const sent = [0.0002, 0.0003, 0.00095, 0.001, 0.0024]; sent.forEach((t, i) => a.clock.after(Math.round(t * FAST), () => from.serial.sent(i)))
  rig.run(0.0012); rig.run(0.0038); assert.deepEqual(heard.map(h => h[0]), [0, 1, 2, 3, 4])
  heard.forEach(([, t], i) => assert.ok(Math.abs(t - sent[i] - 0.001) < 1e-7, `${t} is not 1 ms after ${sent[i]}`))
})

test('a line that is not steady hands its bytes on at the beat itself', () => {
  const idle = hz => machine(hz, new Thumb().at('end').b('end'), () => []), a = idle(FAST), b = idle(SLOW), rig = new Rig({ quantum: 0.001 }), heard = []; rig.add(a); rig.add(b)
  const end = m => ({ machine: m, serial: { byteTime: m.hz / 10_000, feed: () => heard.push(b.clock.now / SLOW) } }), from = end(a); new SerialWire(rig, from, end(b))
  for (const t of [0.0002, 0.0007, 0.0013]) a.clock.after(Math.round(t * FAST), () => from.serial.sent(1))
  rig.run(0.003); assert.equal(heard.length, 3); [0.001, 0.001, 0.002].forEach((t, i) => assert.ok(Math.abs(heard[i] - t) < 1e-5, `${heard[i]}`))
})

test('bytes sent at another speed than the receiver listens at do not arrive, and are counted', () => {
  const { rig, a, b, wire } = line(320)                     // the second machine talks and listens twice as fast
  rig.run(0.002)
  assert.deepEqual(log(b, 2), [0, 0])
  assert.deepEqual(log(a, 2), [0, 0])
  assert.deepEqual([wire.passed, wire.garbled], [[0, 0], [1, 0]])
})

test('a machine that has stopped for good does not hold the rig up', () => {
  const { rig, a, b } = pair()
  rig.run(0.0001)
  b.stop('test')
  rig.run(0.0001)
  assert.equal(a.clock.now, 14_400)
  assert.ok(b.clock.now < 6_410, `${b.clock.now}`)
})

test('a machine that stops for good in the middle of a run does not hold the rig up', { timeout: 20_000 }, () => {
  const { rig, a, b } = pair()
  b.clock.after(1_000, () => b.stop('test'))
  rig.run(0.001)
  assert.equal(a.clock.now, 72_000)
  assert.ok(b.clock.now >= 1_000 && b.clock.now < 1_010, `${b.clock.now}`)
})

test('a machine cannot be brought up to a time from inside its own run', () => {
  const { rig, a } = pair()
  a.clock.after(100, () => rig.until(a, rig.unit))
  assert.throws(() => rig.run(0.001), /wait for each other/)
})

test('an SPI wire needs two machines: the same one at both ends is refused', () => {
  const { rig, a } = pair()
  const spi = new Spi({ clock: a.clock, system: a.system, irq: 51, scale: 1 })
  assert.throws(() => new SpiWire(rig, { machine: a, spi }, { machine: a, spi }), /before the slave/)
})

test('bytes that pass while the two ends are set to different clock edges are counted as skewed; with the same settings none are', () => {
  const same = pair(), other = pair({ control: 0x241 })      // 0x241: the slave samples on the second edge
  same.rig.run(0.001); other.rig.run(0.001)
  assert.deepEqual([same.wire.bytes, same.wire.unheard, same.wire.skewed], [COUNT, 0, 0])
  assert.deepEqual([other.wire.bytes, other.wire.unheard, other.wire.skewed], [COUNT, 0, COUNT])
  assert.deepEqual(log(other.b, COUNT), log(same.b, COUNT))  // the bytes still pass whole
})

test('when the select line changes, the slave has been brought up to the master\'s time: within one of its instructions', () => {
  const { rig, a, b, wire } = pair({ select: 3 })
  const seen = []
  wire.select = level => seen.push([level, rig.time(a), rig.time(b)])
  rig.run(0.001)
  assert.deepEqual(seen.map(([level]) => level), [0, 1])
  for (const [, master, slave] of seen) assert.ok(slave >= master && slave < master + 2 * 9, `${slave} against ${master}`)   // 9 units in one of the slave's cycles
})

test('without a line that waits for beats, each machine runs to the time asked for in one go; nothing can then be left for a beat', () => {
  const rig = new Rig(), machine = rig.add(new Machine({ hz: 72_000_000 }))
  let runs = 0
  machine.run = steps => { runs++; machine.clock.advance(machine.clock.now + steps * machine.cycles); return steps }
  rig.run(0.02)
  assert.equal(runs, 1); assert.equal(machine.clock.now, 1_440_000); assert.equal(rig.seconds, 0.02)
  assert.throws(() => rig.post(() => {}), /beats/)
  rig.beats = true; rig.run(0.02)
  assert.equal(runs, 201)                                    // 0.02 s are 200 beats of 0.1 ms
})
