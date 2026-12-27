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

// ---- As a slave: the master on the wire gives the clock (manual, 25.3.2, 25.3.5 and 25.3.9) --------------------------------
// The display's bus is set to 0x43: on, slave, select on its pin, clock idle high. clocked(byte) is the wire: one byte each way
const SLAVE = 0x43, SSM = 0x200, SSI = 0x100

test('slave: it listens only when switched on, set as a slave and selected', () => {
  const t = setup()
  t.set(DR, 0x5A)
  assert.equal(t.spi.clocked(1), null)                      // switched off
  t.set(CR1, SLAVE)
  assert.equal(t.spi.clocked(1), null)                      // the select pin is high
  t.spi.selected = true
  assert.equal(t.spi.clocked(1), 0x5A)
  t.set(CR1, SLAVE | 4)
  assert.equal(t.spi.clocked(1), null)                      // a master does not answer another master
  assert.deepEqual(t.wire, [])                              // and a slave never drives the clock itself
})

test('slave: the byte written before the clock comes goes out; the byte that came can then be read', () => {
  const t = setup(); t.set(CR1, SLAVE); t.spi.selected = true
  t.set(DR, 0xA5)
  assert.equal(t.get(SR), 0)                                // waiting to go: not empty, nothing received
  assert.equal(t.spi.clocked(0x3C), 0xA5)
  assert.equal(t.get(SR), TXE | RXNE)
  assert.deepEqual([t.get(DR), t.get(SR)], [0x3C, TXE])
})

test('slave: with nothing written, 0 goes out and the miss is counted; an unread byte makes the next an overrun', () => {
  const t = setup(); t.set(CR1, SLAVE); t.spi.selected = true
  assert.deepEqual([t.spi.clocked(1), t.spi.clocked(2), t.spi.underruns], [0, 0, 2])
  assert.equal(t.get(SR) & OVR, OVR)
  assert.equal(t.get(DR), 1)                                // the first byte is kept, the second is lost
})

test('slave: select by the program instead of the pin', () => {
  const t = setup()
  t.set(CR1, SLAVE | SSM | SSI); t.set(DR, 7)
  assert.equal(t.spi.clocked(1), null)                      // the program says "not selected"
  t.set(CR1, SLAVE | SSM)
  assert.equal(t.spi.clocked(1), 7)
})

test('slave: interrupts for "sent" and "received" when switched on', () => {
  const t = setup(); t.set(CR1, SLAVE); t.spi.selected = true
  t.set(DR, 1); t.spi.clocked(9)
  assert.deepEqual(t.asked, [])
  t.get(DR); t.set(CR2, 0xC0); t.set(DR, 2); t.spi.clocked(9)
  assert.deepEqual(t.asked.map(a => a[1]), [35, 35])
})

test('slave: with transfers switched on it asks for the next byte to send and hands over each byte that came', () => {
  const t = setup(), out = [0x11, 0x22, 0x33], came = [], asks = []
  t.spi.ask = what => {
    asks.push(what)
    if (what === 'tx' && out.length) t.set(DR, out.shift())
    if (what === 'rx' && came.length < 3) came.push(t.get(DR))
  }
  t.set(CR2, 3)                                             // both transfers: the first byte to send is fetched at once
  assert.deepEqual([asks, t.get(SR)], [['tx'], 0])
  t.set(CR1, SLAVE); t.spi.selected = true
  const got = [0xA1, 0xA2, 0xA3, 0xA4].map(b => t.spi.clocked(b))
  assert.deepEqual([got, came, t.spi.underruns], [[0x11, 0x22, 0x33, 0], [0xA1, 0xA2, 0xA3], 1])
  assert.equal(t.get(SR) & RXNE, RXNE)                      // the fourth byte waits: nobody took it
})

test('slave: serve() asks again for a transfer that was wanted while nobody answered, and only while it is wanted', () => {
  const t = setup(); let ready = false, asks = 0
  t.spi.ask = what => { asks++; if (ready && what === 'tx') t.set(DR, 0x77) }
  t.set(CR2, 2); t.set(CR1, SLAVE); t.spi.selected = true
  assert.equal(t.get(SR) & TXE, TXE)                        // asked, but the transfer channel was not switched on yet
  ready = true; t.spi.serve()
  assert.equal(t.get(SR) & TXE, 0)
  const before = asks
  t.spi.serve(); t.set(CR2, 2)                              // a byte is waiting to go: there is nothing to ask for
  assert.equal(asks, before)
  assert.equal(t.spi.clocked(0), 0x77)
})

test('slave: without transfers switched on nothing is asked of the transfer controller', () => {
  const t = setup(), asks = []
  t.spi.ask = what => asks.push(what)
  t.set(CR1, SLAVE); t.spi.selected = true
  t.set(DR, 1); t.spi.clocked(2); t.spi.serve()
  assert.deepEqual(asks, [])
  t.set(CR2, 1); assert.deepEqual(asks, ['rx'])             // only the receiving side: the byte that came is offered
})
