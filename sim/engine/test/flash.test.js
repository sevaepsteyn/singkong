// Tests for the chip's flash controller, from ST's flash programming manual (PM0075 Rev 2, sections 2.3 and 3). The times
// for writing a half-word and erasing a page are not in that manual: they are given to the part. No firmware is needed.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Clock } from '../clock.js'
import { Flash } from '../flash.js'

const BASE = 0x40022000, KEYR = 4, SR = 0xC, CR = 0x10, AR = 0x14
const BSY = 1, PGERR = 4, EOP = 0x20, PG = 1, PER = 2, STRT = 0x40, LOCK = 0x80
const WRITE = 3960, ERASE = 2_160_000                       // cycles: 55 millionths of a second and 30 thousandths, at 72 MHz
const PAGE = 0x0803F000

// A flash controller over a made-up memory of bytes, all FF at first
function setup() {
  const clock = new Clock(), bytes = new Map()
  const byte = a => bytes.get(a) ?? 0xFF
  const memory = { read16: a => byte(a) | byte(a + 1) << 8, load: (a, data) => data.forEach((b, i) => bytes.set(a + i, b)) }
  const flash = new Flash({ clock, memory, hz: 72_000_000 }); flash.base = BASE
  const set = (o, v) => flash.write(BASE + o, 4, v), get = o => flash.read(BASE + o, 4)
  const unlock = () => { set(KEYR, 0x45670123); set(KEYR, 0xCDEF89AB) }
  return { clock, flash, memory, set, get, unlock }
}

test('after reset the controller is locked, and only the two keys in order open it', () => {
  const t = setup()
  assert.equal(t.get(CR), LOCK)
  t.set(CR, PG); assert.equal(t.get(CR), LOCK)
  t.unlock(); assert.equal(t.get(CR), 0)
  t.set(CR, PG); assert.equal(t.get(CR), PG)
})

test('a wrong key locks it for good', () => {
  const t = setup()
  t.set(KEYR, 0x45670123); t.set(KEYR, 0x12345678); t.unlock()
  assert.equal(t.get(CR), LOCK)
})

test('the program can lock it again, and open it again', () => {
  const t = setup()
  t.unlock(); t.set(CR, LOCK); t.set(CR, PG); assert.equal(t.get(CR), LOCK)
  t.unlock(); assert.equal(t.get(CR), 0)
})

test('a half-word written with "program" on takes its time, then is in memory and "done" is set', () => {
  const t = setup()
  t.unlock(); t.set(CR, PG)
  t.flash.program(PAGE + 4, 2, 0x1234)
  assert.equal(t.get(SR), BSY)
  t.clock.advance(WRITE - 1); assert.equal(t.get(SR), BSY)
  t.clock.advance(WRITE); assert.deepEqual([t.get(SR), t.memory.read16(PAGE + 4)], [EOP, 0x1234])
})

test('a place that is not blank cannot be written again, except with 0', () => {
  const t = setup()
  t.unlock(); t.set(CR, PG)
  t.flash.program(PAGE, 2, 0x1234); t.clock.advance(WRITE)
  t.flash.program(PAGE, 2, 0x0204); t.clock.advance(2 * WRITE)
  assert.deepEqual([t.get(SR) & PGERR, t.memory.read16(PAGE)], [PGERR, 0x1234])
  t.flash.program(PAGE, 2, 0); t.clock.advance(3 * WRITE)
  assert.equal(t.memory.read16(PAGE), 0)
})

test('a write is refused when the controller is locked, "program" is off, or it is not a half-word', () => {
  const t = setup()
  t.flash.program(PAGE, 2, 1); t.unlock(); t.flash.program(PAGE, 2, 1)
  t.set(CR, PG); t.flash.program(PAGE, 4, 1); t.flash.program(PAGE, 1, 1)
  t.clock.advance(10 * WRITE)
  assert.deepEqual([t.memory.read16(PAGE), t.flash.refused, t.get(SR)], [0xFFFF, 4, 0])
})

test('erasing a page takes its time and blanks that page only', () => {
  const t = setup()
  t.memory.load(PAGE - 2, [1, 2, 3, 4]); t.memory.load(PAGE + 0x7FE, [5, 6, 7, 8])
  t.unlock(); t.set(CR, PER); t.set(AR, PAGE + 0x10); t.set(CR, PER | STRT)
  assert.deepEqual([t.get(SR), t.get(CR)], [BSY, PER])      // "start" reads back as 0
  t.clock.advance(ERASE - 1); assert.equal(t.memory.read16(PAGE), 0x0403)
  t.clock.advance(ERASE)
  assert.deepEqual([t.get(SR), t.memory.read16(PAGE - 2), t.memory.read16(PAGE), t.memory.read16(PAGE + 0x7FE), t.memory.read16(PAGE + 0x800)], [EOP, 0x0201, 0xFFFF, 0xFFFF, 0x0807])
})

test('while it is busy the controller takes no orders and no data', () => {
  const t = setup()
  t.unlock(); t.set(CR, PG); t.flash.program(PAGE, 2, 0x1111)
  t.set(CR, 0); t.flash.program(PAGE + 2, 2, 0x2222)
  t.clock.advance(10 * WRITE)
  assert.deepEqual([t.get(CR), t.memory.read16(PAGE), t.memory.read16(PAGE + 2), t.flash.refused], [PG, 0x1111, 0xFFFF, 1])
})

test('the status flags are cleared by writing 1 to them', () => {
  const t = setup()
  t.unlock(); t.set(CR, PG); t.flash.program(PAGE, 2, 1); t.clock.advance(WRITE); t.flash.program(PAGE, 2, 2)
  assert.equal(t.get(SR), EOP | PGERR)
  t.set(SR, PGERR); assert.equal(t.get(SR), EOP)
  t.set(SR, 0x35); assert.equal(t.get(SR), 0)
})
