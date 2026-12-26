// Tests for an SPI bus of the chip as master, from the chip's manual (RM0008 Rev 21, chapter 25). A byte takes 8 clock periods;
// the clock is the bus clock divided by 2, 4, ... 256. No firmware is needed.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Clock } from '../clock.js'
import { Spi } from '../spi.js'

const BASE = 0x40013000, CR1 = 0, CR2 = 4, SR = 8, DR = 0xC, TXE = 2, RXNE = 1, BSY = 0x80, OVR = 0x40

function setup() {
  const clock = new Clock(), asked = [], wire = []
  const spi = new Spi({ clock, system: { request: n => asked.push([clock.now, n]) }, irq: 35, scale: 1 })
  spi.base = BASE
  spi.exchange = out => { wire.push([clock.now, out]); return out ^ 0xFF }
  const set = (o, v) => spi.write(BASE + o, 4, v), get = o => spi.read(BASE + o, 4)
  return { clock, spi, asked, wire, set, get }
}

test('after reset the bus is ready to send and its other registers have their reset values', () => {
  const t = setup()
  assert.deepEqual([t.get(SR), t.get(0x10)], [TXE, 7])
})

test('a byte written goes out and one comes back, after 8 periods of the chosen clock', () => {
  const t = setup()
  t.set(CR1, 0x35F)                                         // master, on, clock = bus / 16: 4.5 MHz at 72 MHz
  t.set(DR, 0xF5)
  assert.equal(t.get(SR), TXE | BSY)
  t.clock.advance(127); assert.equal(t.get(SR) & RXNE, 0)
  t.clock.advance(128); assert.equal(t.get(SR), TXE | RXNE)
  assert.deepEqual([t.get(DR), t.get(SR), t.wire], [0x0A, TXE, [[128, 0xF5]]])
})

test('a faster clock makes a shorter byte', () => {
  const t = setup()
  t.set(CR1, 0x34F); t.set(DR, 1)                           // bus / 4: 18 MHz
  t.clock.advance(31); assert.equal(t.get(SR) & RXNE, 0)
  t.clock.advance(32); assert.equal(t.get(SR) & RXNE, RXNE)
})

test('a second byte waits behind the first; an unread byte makes the next one an overrun', () => {
  const t = setup()
  t.set(CR1, 0x35F); t.set(DR, 1); t.set(DR, 2)
  assert.equal(t.get(SR) & TXE, 0)
  t.clock.advance(128); assert.equal(t.get(SR) & (TXE | BSY), TXE | BSY)
  t.clock.advance(256)
  assert.deepEqual(t.wire.map(w => w[1]), [1, 2])
  assert.equal(t.get(SR) & (OVR | BSY), OVR)
  assert.equal(t.get(DR), 0xFE)                             // the first answer is kept
})

test('a byte written while the bus is off goes out when it is switched on', () => {
  const t = setup()
  t.set(CR1, 0x31F); t.set(DR, 7); t.clock.advance(1000)
  assert.deepEqual(t.wire, [])
  t.set(CR1, 0x35F); t.clock.advance(1128)
  assert.deepEqual(t.wire, [[1128, 7]])
})

test('with no device on the bus every byte reads 0, and the interrupt comes only when switched on', () => {
  const t = setup(); t.spi.exchange = null
  t.set(CR1, 0x35F); t.set(DR, 1); t.clock.advance(128)
  assert.deepEqual([t.get(DR), t.asked], [0, []])
  t.set(CR2, 0x40); t.set(DR, 1); t.clock.advance(256)
  assert.deepEqual(t.asked, [[256, 35]])
})
