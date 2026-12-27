// Tests for the cells, the two-wire bus and the battery chip. Expected values are worked by hand from the datasheet's scales and
// steps (docs/sources.md [17]) and from the figures in cells.js. No firmware is needed: the test moves the two lines itself.
// Run: node --test sim/engine/test/dvc1124.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Clock } from '../clock.js'
import { Cells } from '../cells.js'
import { I2cDevice } from '../i2c.js'
import { Dvc1124, check, thermistor } from '../dvc1124.js'

const HZ = 1_000_000, close = (a, b, e = 1e-9) => assert.ok(Math.abs(a - b) <= e, `${a} is not ${b}`)

// ---- cells ------------------------------------------------------------------------------------------------------------
test('cells: volts by charge and current, and the charge that goes out', () => {
  const cells = new Cells()
  close(cells.volts(0), 4.2); close(cells.total(), 84); close(cells.volts(0, 10), 4.08); close(cells.total(10), 81.6); close(cells.total(-10), 86.4)
  cells.step(3600, 5); close(cells.charge[7], 0.5); close(cells.volts(7), 3.6)                 // 5 A for an hour is half of 10 Ah
  cells.step(360, -10); close(cells.charge[7], 0.6)
  cells.set(3, 3.3); close(cells.charge[3], 0.25); close(cells.volts(3), 3.3)
})

test('cells: only a cell that is drained through its resistor falls, by its voltage over 40 ohms', () => {
  const cells = new Cells(); cells.step(3600, 0, 1 << 4)
  close(cells.charge[4], 1 - 4.2 / 40 / 10); close(cells.charge[3], 1)
})

// ---- the bus -----------------------------------------------------------------------------------------------------------
// A master as a program is: it moves two lines, and reads the data line, which is low if either end pulls it
function bus(device, more = {}) {
  let pull = null, mine = 1, clock = 1
  const slave = new I2cDevice(device, { drive: level => { pull = level }, ...more })
  const data = level => { mine = level; slave.data(level) }, scl = level => { clock = level; slave.clock(level) }
  const line = () => mine && pull !== 0 ? 1 : 0
  const bit = out => { data(out); scl(1); const seen = line(); scl(0); return seen }
  return {
    scl, data, line,
    start() { data(1); scl(1); data(0); scl(0) },
    stop() { data(0); scl(1); data(1) },
    send(byte) { for (let i = 7; i >= 0; i--) bit(byte >> i & 1); return bit(1) === 0 },                       // was it taken?
    receive(more) { let byte = 0; for (let i = 0; i < 8; i++) byte = byte << 1 | bit(1); bit(more ? 0 : 1); return byte },
  }
}

test('bus: bytes go both ways, highest bit first, and only the device that is called answers', () => {
  const seen = [], give = [0x81, 0x7E, 0xFF]
  const wire = bus({ address: 0x40, begin: reading => seen.push(reading), take: byte => { seen.push(byte); return byte !== 0x99 }, give: () => give.shift() })
  wire.start(); assert.equal(wire.send(0x42), false); assert.equal(wire.send(0x11), false); wire.stop(); assert.deepEqual(seen, [])
  wire.start(); assert.equal(wire.send(0x40), true); assert.equal(wire.send(0xA5), true); assert.equal(wire.send(0x99), false); assert.equal(wire.send(0x01), false); wire.stop()
  wire.start(); assert.equal(wire.send(0x41), true); assert.equal(wire.receive(true), 0x81); assert.equal(wire.receive(true), 0x7E)
  assert.equal(wire.receive(false), 0xFF); assert.equal(wire.line(), 1); assert.equal(wire.receive(true), 0xFF); wire.stop()   // after "no more" the line is let go
  assert.deepEqual(seen, [false, 0xA5, 0x99, true]); assert.equal(give.length, 0)
})

test('bus: a transfer that lasts longer than the limit is given up until the next start; a second start does not give more time', () => {
  let now = 0; const seen = [], wire = bus({ address: 0x40, begin() {}, take: byte => { seen.push(byte); return true }, give: () => 0 }, { now: () => now, limit: 64 })
  wire.start(); wire.send(0x40); now = 64; assert.equal(wire.send(1), true); now = 65; assert.equal(wire.send(2), false); wire.stop()
  wire.start(); assert.equal(wire.send(0x40), true); now = 100; wire.start(); assert.equal(wire.send(0x40), true); now = 130; assert.equal(wire.send(3), false)
  assert.deepEqual(seen, [1])
})

test('bus: a level told twice is no start or stop, nor is the master\'s move while the device holds the line down', () => {
  const seen = [], wire = bus({ address: 0x40, begin() {}, take: byte => { seen.push(byte); return true }, give: () => 0x01 })
  wire.start(); for (const b of [0, 1, 0, 0, 0, 0, 0, 0]) { wire.data(b); wire.scl(1); wire.data(b); wire.scl(0) }                      // 40, each level told again while the clock is high
  wire.data(1); wire.scl(1); assert.equal(wire.line(), 0); wire.scl(0); assert.equal(wire.send(0x5A), true); wire.stop()
  wire.start(); wire.send(0x41); wire.data(1); wire.scl(1); assert.equal(wire.line(), 0)                                                // it gives 01: it holds the line
  wire.data(0); wire.data(1); wire.scl(0); for (let i = 1; i < 8; i++) { wire.scl(1); assert.equal(wire.line(), i < 7 ? 0 : 1, `bit ${i + 1}`); wire.scl(0) }
  assert.deepEqual(seen, [0x5A])
})

test('bus: at the limit the device lets go of the line; without a limit it waits for ever', () => {
  let now = 0; const part = () => ({ address: 0x40, begin() {}, take: () => true, give: () => 0 }), held = bus(part(), { now: () => now, limit: 64 }), patient = bus(part(), { now: () => now })
  for (const wire of [held, patient]) { wire.start(); wire.send(0x41); wire.data(1); assert.equal(wire.line(), 0) }
  now = 1000; for (const wire of [held, patient]) wire.scl(1)
  assert.equal(held.line(), 1); assert.equal(patient.line(), 0)
})

// ---- the battery chip ----------------------------------------------------------------------------------------------------
test('check byte: polynomial 07 from 0; "123456789" gives F4, the published value for it', () => {
  assert.equal([...'123456789'].reduce((crc, c) => check(c.charCodeAt(0), crc), 0), 0xF4)
})

// A chip on the bus with a master that knows its messages
function chip(more = {}) {
  const clock = new Clock(), cells = new Cells(), part = new Dvc1124({ cells, clock, hz: HZ, ...more }), wire = bus(part), switched = []
  part.changed = () => switched.push([part.output, part.charge])
  const crc = (...bytes) => bytes.reduce((c, b) => check(b, c), 0)
  return {
    clock, cells, part, wire, switched,
    write(at, ...values) { wire.start(); wire.send(0x40); wire.send(at); const ok = values.map((v, i) => wire.send(v) && wire.send(i ? crc(v) : crc(0x40, at, v))); wire.stop(); return ok.every(Boolean) },
    read(at, count = 1) {
      wire.start(); wire.send(0x40); wire.send(at); wire.start(); wire.send(0x41)
      const out = []
      for (let i = 0; i < count; i++) { const v = wire.receive(true), c = wire.receive(i < count - 1); assert.equal(c, i ? crc(v) : crc(0x40, at, 0x41, v)); out.push(v) }
      wire.stop()
      return out
    },
    word(at) { const [a, b] = this.read(at, 2); return a << 8 | b },
  }
}

test('measurements: cells by 0.1 mV on inputs 1 to 16, 18, 20, 22 and 24; pack by 12.8 mV; current by 5 uV over 1 milliohm', () => {
  const c = chip(); c.cells.set(0, 3.7); c.cells.set(16, 3.3); c.cells.set(19, 3.9)
  assert.equal(c.word(0x1D), 37_000); assert.equal(c.word(0x1D + 2 * 15), 42_000)
  assert.deepEqual([16, 17, 18, 19, 20, 21, 22, 23].map(n => c.word(0x1D + 2 * n)), [0, 33_000, 0, 42_000, 0, 42_000, 0, 39_000])
  assert.equal(c.word(0x07), Math.round((84 - 0.5 - 0.9 - 0.3) / 0.0128))
  c.part.carry(20); assert.equal(c.word(0x02), 4000); assert.equal(c.word(0x1D + 2), 39_600)                    // 4.2 V less 20 A x 0.012 ohm
  c.part.carry(-20); assert.equal(c.word(0x02), 65_536 - 4000)
  assert.deepEqual(c.read(4, 3), [0xF0, 0x60, 0x00])                                                               // -20 mV / 0.3125 uV = -64,000 in 20 bits, both switches off
  c.part.carry(500); assert.equal(c.word(0x02), 30_000)                                                            // the end of its range: 150 mV
})

test('temperatures: a 10 kilohm thermistor at 25 degrees halves the 1.8 V; it is on inputs 1, 2 and 4', () => {
  close(thermistor(25), 10_000); close(thermistor(50) / 10_000, Math.exp(3435 * (1 / 323.15 - 1 / 298.15)))
  const c = chip(); c.part.celsius = [25, 50, 0]
  assert.equal(c.word(0x0F), 18_000); assert.equal(c.word(0x11), 9000); assert.equal(c.word(0x15), 0)
  close(c.word(0x13), 18_000 / (1 + 10_000 / thermistor(50)), 0.5); close(c.word(0x17), 18_000 / (1 + 10_000 / thermistor(0)), 0.5)
  close(c.word(0x0D) * 0.24467 - 271.03, 30, 0.13)
})

test('writes: a wrong check byte is refused, measurements cannot be written, register numbers go round after 8F, 90 is refused', () => {
  const c = chip({ type: 5 })
  c.wire.start(); c.wire.send(0x40); c.wire.send(0x55); assert.equal(c.wire.send(0x12), true); assert.equal(c.wire.send(0), false); c.wire.stop()
  assert.deepEqual(c.read(0x55), [0]); assert.equal(c.write(0x55, 0x12, 0x34), true); assert.deepEqual(c.read(0x55, 2), [0x12, 0x34])
  c.write(0x1D, 1, 2); assert.equal(c.word(0x1D), 42_000); c.write(0x8F, 9); assert.deepEqual(c.read(0x8F, 2), [5, 0])
  c.wire.start(); c.wire.send(0x40); assert.equal(c.wire.send(0x90), false); c.wire.stop()
})

test('switches: both bits of a pair, the output in bits 2 and 3, charging in 0 and 1; register 6 tells how they stand', () => {
  const c = chip(); assert.deepEqual([c.part.output, c.part.charge], [false, false])
  c.write(0x51, 0x1C); assert.equal(c.read(6)[0] & 3, 2); c.write(0x51, 0x1F); assert.equal(c.read(6)[0] & 3, 3); c.write(0x51, 0x15); assert.equal(c.read(6)[0] & 3, 0)
  assert.deepEqual(c.switched, [[true, false], [true, true], [false, false]])
})

test('limits: 100 A for 76 ms cuts both switches, a dip starts it again, and clearing the flag puts them back', () => {
  const c = chip(); c.write(0x51, 0x1F); c.write(0x5E, 0x40 + 24, 0x40 + 9, 19, 250); c.write(0x62, 0x40 + 19, 128)                  // (24 + 1) x 4 mV, 19 x 4 ms; (9 + 1) x 4 mV, 1 s; (19 + 1) x 10 mV, 1 ms
  c.part.carry(100); c.clock.advance(200_000); assert.equal(c.part.output, true)                                    // at the limit is not over it
  c.part.carry(101); c.clock.advance(275_000); c.part.carry(50); c.clock.advance(276_000); c.part.carry(101); c.clock.advance(351_999); assert.equal(c.part.output, true)
  c.clock.advance(352_000); assert.deepEqual([c.part.output, c.part.charge], [false, false]); assert.equal(c.read(0)[0], 4)
  c.part.carry(0); assert.equal(c.read(0)[0], 4); c.write(0, 0); assert.equal(c.part.output, true); assert.equal(c.read(0)[0], 0)
  c.part.carry(-41); c.clock.advance(352_000 + 999_999); assert.equal(c.part.charge, true); c.clock.advance(1_352_000); assert.equal(c.part.charge, false); assert.equal(c.read(0)[0], 2)
  c.write(0, 0xFD); assert.equal(c.part.charge, true)                                                               // the current still flows: cut again after the same delay
  c.clock.advance(c.clock.now + HZ); assert.equal(c.part.charge, false)
})

test('limits: a short circuit, over 200 A, cuts the output alone after 128 x 7.81 us', () => {
  const c = chip(); c.write(0x51, 0x1F); c.write(0x62, 0x40 + 19, 128)
  c.part.carry(201); c.clock.advance(999); assert.equal(c.part.output, true); c.clock.advance(1000)
  assert.deepEqual([c.part.output, c.part.charge], [false, true]); assert.equal(c.read(0)[0], 1)
})

test('limits: one whose switch bit is not set does nothing', () => {
  const c = chip(); c.write(0x51, 0x1F); c.write(0x5E, 24, 9, 1, 1); c.write(0x62, 19, 1); c.part.carry(300); c.clock.advance(1e6); assert.equal(c.part.output, true)
})

test('charge that flows is taken from the cells, and a cell told to drain loses its own on top', () => {
  const c = chip(); c.part.carry(10); c.clock.advance(360 * HZ); c.part.settle(); close(c.cells.charge[0], 0.9, 1e-6)          // 10 A for 6 minutes is 1 of 10 Ah
  c.part.carry(0); c.write(0x67, 0x02, 0x00, 0x01); assert.equal(c.part.drain, 1 | 1 << 16)                         // input 18 is cell 17; input 1 is cell 1
  c.clock.advance(720 * HZ); c.part.settle(); close(c.cells.charge[1], 0.9, 1e-6)
  close(c.cells.charge[0], 0.9 - 4.08 / 40 * 0.1 / 10, 1e-5); close(c.cells.charge[16], c.cells.charge[0]); c.write(0x67, 0, 0, 0); assert.equal(c.part.drain, 0)
})

test('asleep it keeps its switches and limits, shut down it forgets them; a call on the bus wakes it', () => {
  const c = chip(); c.write(0x51, 0x1F); c.write(0x67, 0, 0, 1); c.write(1, 0x0E); assert.deepEqual([c.part.sleeping, c.part.output, c.part.drain], [1, true, 0])
  assert.deepEqual(c.read(0x51), [0x1F]); assert.equal(c.part.sleeping, 0)
  c.write(1, 0x0F); assert.deepEqual([c.part.sleeping, c.part.output], [2, false]); assert.deepEqual(c.read(0x51), [0]); assert.equal(c.part.sleeping, 0)
})

test('charge is counted for the current that flowed, up to the moment it changes', () => {
  const c = chip(); c.part.carry(10); c.clock.advance(360 * HZ); c.part.carry(0); c.clock.advance(3600 * HZ); c.part.settle(); close(c.cells.charge[0], 0.9, 1e-6)
})

test('limits: the delay begins anew when the flag is cleared, whatever the current did meanwhile', () => {
  const c = chip(); c.write(0x51, 0x1F); c.write(0x5E, 0x40 + 24, 0, 19, 0); c.part.carry(101); c.clock.advance(76_000); assert.equal(c.part.output, false)     // 19 x 4 ms
  c.part.carry(120); c.clock.advance(146_000); c.write(0, 0); assert.equal(c.part.output, true)
  c.clock.advance(221_999); assert.equal(c.part.output, true); c.clock.advance(222_000); assert.equal(c.part.output, false)
})

test('asleep the chip still cuts at its limit, and that wakes it (datasheet, "second level overcurrent wake-up")', () => {
  const c = chip(); c.write(0x51, 0x1F); c.write(0x5E, 0x40 + 24, 0, 19, 0); c.write(1, 0x0E); assert.equal(c.part.sleeping, 1)
  c.part.carry(101); c.clock.advance(76_000); assert.deepEqual([c.part.sleeping, c.part.output, c.part.tripped], [0, false, 4])
})

test('the slow current reading in steps of 0.3125 mA; the voltages beyond the switches are there only when a switch lets them through', () => {
  const c = chip(); c.part.carry(1.001); assert.deepEqual(c.read(4, 3), [0x00, 0xC8, 0x30])                                      // 1.001 mV / 0.3125 uV = 3,203 = C83
  c.part.carry(0); const full = Math.round(84 / 0.0128), beyond = () => [c.word(9), c.word(11)]
  assert.deepEqual(beyond(), [0, 0]); c.write(0x51, 0x03); assert.deepEqual(beyond(), [full, 0]); c.write(0x51, 0x0F); assert.deepEqual(beyond(), [full, full])
})

test('flags: only those written as 0 are cleared, one still set keeps the output cut, and none can be set', () => {
  const c = chip(); c.write(0x51, 0x1F); c.write(0, 0xFF); assert.deepEqual(c.read(0), [0]); assert.equal(c.part.output, true)
  c.write(0x5E, 0x40 + 24, 0, 1, 0); c.write(0x62, 0x40 + 19, 128); c.part.carry(300); c.clock.advance(5000); c.part.carry(0); assert.deepEqual(c.read(0), [5])
  c.write(0, 0xFB); assert.deepEqual(c.read(0), [1]); assert.deepEqual([c.part.output, c.part.charge], [false, true]); c.write(0, 0xFE); assert.equal(c.part.output, true)
})

test('draining counts for the cell that was drained at the time, and stops at a shut-down', () => {
  const c = chip(); c.write(0x67, 0, 0, 1); c.clock.advance(3600 * HZ); c.write(0x67, 0, 0, 2); const after = 1 - 4.2 / 40 / 10
  close(c.cells.charge[0], after, 1e-4); close(c.cells.charge[1], 1); c.clock.advance(7200 * HZ); c.write(1, 0x0F); c.clock.advance(36_000 * HZ); c.part.settle()
  close(c.cells.charge[0], after, 1e-4); close(c.cells.charge[1], after, 1e-4)
})
