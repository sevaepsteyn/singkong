// Tests for a serial line of the chip (USART), from the chip's manual (RM0008 Rev 21, chapter 27). One bit lasts as many cycles
// of the part's bus clock as the rate register says; a byte is 10 bits with its start and stop bits. No firmware is needed.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Clock } from '../clock.js'
import { Serial } from '../serial.js'

const BASE = 0x40013800, SR = 0, DR = 4, BRR = 8, CR1 = 0xC, CR3 = 0x14
const TXE = 0x80, TC = 0x40, RXNE = 0x20, IDLE = 0x10, ORE = 8
const BYTE = 6250                                           // 10 bits of 625 cycles: 115,200 baud at 72 MHz

function setup(scale = 1) {
  const clock = new Clock(), asked = [], out = []
  const line = new Serial({ clock, system: { request: n => asked.push([clock.now, n]) }, irq: 37, scale })
  line.base = BASE
  line.sent = byte => out.push([clock.now, byte])
  const set = (o, v) => line.write(BASE + o, 4, v), get = o => line.read(BASE + o, 4)
  set(BRR, 625); set(CR1, 0x200C)                           // on, sending and receiving
  return { clock, line, asked, out, set, get }
}

test('after reset the line says "ready to send" and "nothing being sent"', () => {
  assert.equal(setup().get(SR), TXE | TC)
})

test('a byte leaves in ten bit times; a second byte can wait behind it', () => {
  const t = setup()
  t.set(DR, 0x41); assert.equal(t.get(SR) & (TXE | TC), TXE)        // it is on the wire, and there is room for the next
  t.set(DR, 0x42); assert.equal(t.get(SR) & (TXE | TC), 0)
  t.clock.advance(BYTE); assert.equal(t.get(SR) & (TXE | TC), TXE)
  t.clock.advance(2 * BYTE); assert.equal(t.get(SR) & (TXE | TC), TXE | TC)
  assert.deepEqual(t.out, [[BYTE, 0x41], [2 * BYTE, 0x42]])
})

test('the bit time follows the rate register and the bus the part is on', () => {
  const t = setup(2)                                        // a part on the half-speed bus
  t.set(BRR, 3750); t.set(DR, 0x55)
  t.clock.advance(100_000)
  assert.deepEqual(t.out, [[75_000, 0x55]])                 // 10 x 3,750 x 2 cycles: 9,600 baud at 72 MHz
})

test('with transfers on, the line asks for the next byte as soon as there is room, until none is left', () => {
  const t = setup(), message = [1, 2, 3]
  t.line.transferOut = () => { if (!message.length) return false; t.set(DR, message.shift()); return true }
  t.set(CR3, 0x80)
  t.clock.advance(10 * BYTE)
  assert.deepEqual(t.out, [[BYTE, 1], [2 * BYTE, 2], [3 * BYTE, 3]])
  assert.equal(t.get(SR) & TC, TC)
  message.push(9); t.line.offer()                           // the transfer channel was set up again
  t.clock.advance(11 * BYTE)
  assert.deepEqual(t.out.at(-1), [11 * BYTE, 9])
})

test('nothing is sent while the sender is off', () => {
  const t = setup()
  t.set(CR1, 0x2004); t.set(DR, 0x41)
  t.clock.advance(10 * BYTE)
  assert.deepEqual(t.out, [])
})

test('a byte from outside arrives after ten bit times and is read once', () => {
  const t = setup()
  t.line.feed([0x7E])
  t.clock.advance(BYTE - 1); assert.equal(t.get(SR) & RXNE, 0)
  t.clock.advance(BYTE); assert.equal(t.get(SR) & RXNE, RXNE)
  assert.equal(t.get(DR), 0x7E)
  assert.equal(t.get(SR) & RXNE, 0)
})

test('bytes come one after another; a full bit-time gap after the last one sets "line idle", with its interrupt if on', () => {
  const t = setup(), got = []
  t.line.transferIn = () => got.push([t.clock.now, t.get(DR)])
  t.set(CR3, 0x40); t.set(CR1, 0x201C)
  t.line.feed([1, 2, 3])
  t.clock.advance(3 * BYTE + BYTE - 1)
  assert.deepEqual(got, [[BYTE, 1], [2 * BYTE, 2], [3 * BYTE, 3]])
  assert.deepEqual([t.get(SR) & IDLE, t.asked.length], [0, 0])
  t.clock.advance(4 * BYTE)
  assert.deepEqual([t.get(SR) & IDLE, t.asked], [IDLE, [[4 * BYTE, 37]]])
})

test('more bytes before the gap is over put "line idle" off until they end', () => {
  const t = setup()
  t.line.feed([1]); t.clock.advance(BYTE + 100); t.get(DR)
  t.line.feed([2]); t.clock.advance(2 * BYTE + 100 + BYTE - 1)
  assert.equal(t.get(SR) & IDLE, 0)
  t.clock.advance(3 * BYTE + 100); assert.equal(t.get(SR) & IDLE, IDLE)
})

test('"line idle" is cleared by reading the status and then the data', () => {
  const t = setup()
  t.line.feed([1]); t.clock.advance(2 * BYTE)
  t.get(DR); assert.equal(t.get(SR) & IDLE, IDLE)           // the data alone does not clear it
  t.get(DR); assert.equal(t.get(SR) & IDLE, 0)
})

test('a byte that arrives before the last one was read is lost, and "overrun" is set', () => {
  const t = setup()
  t.line.feed([1, 2]); t.clock.advance(2 * BYTE)
  assert.equal(t.get(SR) & ORE, ORE)
  assert.equal(t.get(DR), 1)
  assert.equal(t.get(SR) & (ORE | RXNE), 0)
})

test('the interrupts for "byte arrived" and "all sent" come only when switched on', () => {
  const t = setup()
  t.line.feed([1]); t.set(DR, 5); t.clock.advance(BYTE)
  assert.deepEqual(t.asked, [])
  t.get(DR); t.set(CR1, 0x206C)                             // both on; "all sent" is already set, so it is asked for at once
  assert.deepEqual(t.asked, [[BYTE, 37]])
  t.line.feed([2]); t.clock.advance(2 * BYTE)
  assert.deepEqual(t.asked.at(-1), [2 * BYTE, 37])
})

test('a receiver that is off hears nothing', () => {
  const t = setup()
  t.set(CR1, 0x2008); t.line.feed([1, 2]); t.clock.advance(5 * BYTE)
  assert.equal(t.get(SR) & (RXNE | IDLE), 0)
})
