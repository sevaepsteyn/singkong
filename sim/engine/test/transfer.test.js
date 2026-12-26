// Tests for the chip's transfer controller (DMA), which copies between a register and memory when a part asks, without the
// program's help. Worked out by hand from how the chip's manual describes it (RM0008 Rev 21, chapter 13). No firmware is needed.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Transfers } from '../transfer.js'

const BASE = 0x40020000, ISR = 0x00, IFCR = 0x04
const CCR = n => 0x08 + 20 * (n - 1), COUNT = n => CCR(n) + 4, REGISTER = n => CCR(n) + 8, MEMORY = n => CCR(n) + 12
const EN = 1, DONE_INTERRUPT = 2, HALF_INTERRUPT = 4, FROM_MEMORY = 0x10, ROUND = 0x20, STEP = 0x80, HALVES = 0x500

// A transfer controller with a made-up bus: every address holds what was last stored; fetches are logged
function setup() {
  const asked = [], held = new Map(), fetched = []
  const bus = { fetch: (a, size) => { fetched.push([a, size]); return held.get(a) ?? 0 }, store: (a, size, v) => held.set(a, [size, v]) }
  const dma = new Transfers({ system: { request: n => asked.push(n) }, bus, irqs: [11, 12, 13, 14, 15, 16, 17] })
  dma.base = BASE
  const set = (offset, value) => dma.write(BASE + offset, 4, value), get = offset => dma.read(BASE + offset, 4)
  return { dma, asked, held, fetched, set, get }
}

test('register to memory, round and round: each request copies one value to the next place', () => {
  const t = setup()
  t.set(COUNT(1), 3); t.set(REGISTER(1), 0x4001244C); t.set(MEMORY(1), 0x20003350); t.set(CCR(1), EN | ROUND | STEP | HALVES)
  for (const value of [10, 11, 12, 13]) { t.held.set(0x4001244C, value); t.dma.request(1) }
  assert.deepEqual([0, 2, 4].map(o => t.held.get(0x20003350 + o)), [[2, 13], [2, 11], [2, 12]])
  assert.equal(t.get(COUNT(1)), 2)
  assert.deepEqual(t.fetched[0], [0x4001244C, 2])
  assert.deepEqual(t.asked, [])
})

test('memory to register, once: it stops when the count is used up, and says so', () => {
  const t = setup()
  for (let i = 0; i < 3; i++) t.held.set(0x20003552 + i, 0x41 + i)
  t.set(COUNT(4), 3); t.set(REGISTER(4), 0x40013804); t.set(MEMORY(4), 0x20003552); t.set(CCR(4), EN | DONE_INTERRUPT | FROM_MEMORY | STEP)
  const sent = []
  for (let i = 0; i < 5; i++) { if (t.dma.request(4)) sent.push(t.held.get(0x40013804)) }
  assert.deepEqual(sent, [[1, 0x41], [1, 0x42], [1, 0x43]])
  assert.equal(t.get(COUNT(4)), 0)
  assert.deepEqual(t.asked, [14])
  assert.equal(t.get(ISR), 0x3 << 12 | 0x4 << 12)           // channel 4: any, done, half
})

test('the flags are cleared by writing 1 to them', () => {
  const t = setup()
  t.set(COUNT(2), 2); t.set(CCR(2), EN | STEP)
  t.dma.request(2); t.dma.request(2)
  assert.equal(t.get(ISR), 0x70)
  t.set(IFCR, 0x20); assert.equal(t.get(ISR), 0x50)
  t.set(IFCR, 0x10); assert.equal(t.get(ISR), 0)
})

test('"half done" comes at half the count, with its interrupt if switched on', () => {
  const t = setup()
  t.set(COUNT(3), 4); t.set(CCR(3), EN | STEP | HALF_INTERRUPT)
  t.dma.request(3); assert.equal(t.get(ISR), 0)
  t.dma.request(3); assert.equal(t.get(ISR), 0x500)
  assert.deepEqual(t.asked, [13])
})

test('a channel that is off does nothing, and its count can only be set while it is off', () => {
  const t = setup()
  t.set(COUNT(1), 3)
  assert.equal(t.dma.request(1), false)
  t.set(CCR(1), EN); t.set(COUNT(1), 9)
  assert.equal(t.get(COUNT(1)), 3)
  t.set(CCR(1), 0); t.set(COUNT(1), 9); assert.equal(t.get(COUNT(1)), 9)
})

test('switching a finished channel off and on with a new count starts it again', () => {
  const t = setup()
  t.set(COUNT(4), 1); t.set(MEMORY(4), 0x20000000); t.set(CCR(4), EN | FROM_MEMORY | STEP)
  t.dma.request(4)
  assert.equal(t.dma.request(4), false)
  t.set(CCR(4), FROM_MEMORY | STEP); t.set(COUNT(4), 2); t.set(CCR(4), EN | FROM_MEMORY | STEP)
  assert.deepEqual([t.dma.request(4), t.dma.request(4), t.dma.request(4)], [true, true, false])
  assert.deepEqual(t.fetched.map(f => f[0]), [0x20000000, 0x20000000, 0x20000001])
})

test('two channels can share one interrupt, as channels 4 and 5 of the second controller do', () => {
  const asked = [], dma = new Transfers({ system: { request: n => asked.push(n) }, bus: { fetch: () => 0, store() {} }, irqs: [56, 57, 58, 59, 59] })
  dma.base = BASE
  for (const n of [4, 5]) { dma.write(BASE + COUNT(n), 4, 1); dma.write(BASE + CCR(n), 4, EN | DONE_INTERRUPT); dma.request(n) }
  assert.deepEqual(asked, [59, 59])
})

test('the register and memory can have different sizes: each side is used at its own', () => {
  const t = setup()
  t.set(COUNT(1), 2); t.set(REGISTER(1), 0x40013804); t.set(MEMORY(1), 0x20000100); t.set(CCR(1), EN | STEP | 0x400)      // bytes from the register, halves in memory
  t.held.set(0x40013804, 0x7F); t.dma.request(1); t.dma.request(1)
  assert.deepEqual(t.fetched, [[0x40013804, 1], [0x40013804, 1]])
  assert.deepEqual([t.held.get(0x20000100), t.held.get(0x20000102)], [[2, 0x7F], [2, 0x7F]])
})

test('whoever asked is told when a channel is switched on: a part with a byte to give can then offer it', () => {
  const t = setup(), seen = []
  t.dma.enabled = n => seen.push(n)
  t.set(CCR(4), EN); t.set(CCR(4), EN | STEP); t.set(CCR(4), 0); t.set(CCR(2), EN)
  assert.deepEqual(seen, [4, 2])
})

test('a part that asks again while its value is being stored gets the next value, not the same one twice', () => {
  // a serial line with nothing on the wire has room again as soon as a byte is written to it, and asks at once
  const t = setup(), sent = []
  for (let i = 0; i < 4; i++) t.held.set(0x20003552 + i, 0x41 + i)
  t.set(COUNT(4), 4); t.set(REGISTER(4), 0x40013804); t.set(MEMORY(4), 0x20003552); t.set(CCR(4), EN | DONE_INTERRUPT | FROM_MEMORY | STEP)
  const store = t.dma.bus.store
  t.dma.bus.store = (a, size, v) => { store(a, size, v); sent.push(v); if (sent.length === 1) t.dma.request(4) }
  t.dma.request(4); t.dma.request(4); t.dma.request(4)
  assert.deepEqual(sent, [0x41, 0x42, 0x43, 0x44])
  assert.deepEqual([t.get(COUNT(4)), t.asked], [0, [14]])
})
