// Tests for the chip's independent watchdog, from the chip's manual (RM0008 Rev 21, chapter 19): a counter on a 40 kHz clock
// of its own; the chip restarts when it runs out. No firmware is needed.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Clock } from '../clock.js'
import { Watchdog } from '../watchdog.js'

const BASE = 0x40003000, KR = 0, PR = 4, RLR = 8, COUNT = 1800      // cycles of a 72 MHz processor in one period of 40 kHz

function setup() {
  const clock = new Clock(), bites = []
  const dog = new Watchdog({ clock, hz: 72_000_000 }); dog.base = BASE
  dog.expired = () => bites.push(clock.now)
  return { clock, dog, bites, set: (o, v) => dog.write(BASE + o, 4, v), get: o => dog.read(BASE + o, 4) }
}

test('it does nothing until it is started', () => {
  const t = setup()
  t.clock.advance(1e9)
  assert.deepEqual(t.bites, [])
})

test('started as it is after reset it runs out after 4,096 counts of 4 periods: 409.6 ms, as in the manual', () => {
  const t = setup()
  t.set(KR, 0xCCCC)
  t.clock.advance(4096 * 4 * COUNT - 1); assert.deepEqual(t.bites, [])
  t.clock.advance(4096 * 4 * COUNT); assert.deepEqual(t.bites, [4096 * 4 * COUNT])            // 0.4096 s
})

test('as KingSong sets it, it runs out 4.44 s after it was started or last served', () => {
  const t = setup(), time = 2778 * 64 * COUNT
  t.set(KR, 0x5555); t.set(PR, 4); t.set(RLR, 0xAD9); t.set(KR, 0xAAAA); t.set(KR, 0xCCCC)      // the reload before the start counts
  assert.ok(Math.abs(time / 72e6 - 4.4448) < 1e-4)
  const other = setup()
  other.set(KR, 0x5555); other.set(PR, 4); other.set(RLR, 0xAD9); other.set(KR, 0xAAAA); other.set(KR, 0xCCCC)
  other.clock.advance(time); assert.deepEqual(other.bites, [time])
  t.clock.advance(time - 1); t.set(KR, 0xAAAA)
  t.clock.advance(2 * time - 2); assert.deepEqual(t.bites, [])
  t.clock.advance(2 * time - 1); assert.deepEqual(t.bites, [2 * time - 1])
  assert.equal(t.dog.served, 2)
})

test('the divider and the reload value can only be changed after the key', () => {
  const t = setup()
  t.set(PR, 4); t.set(RLR, 5)
  assert.deepEqual([t.get(PR), t.get(RLR)], [0, 0xFFF])
  t.set(KR, 0x5555); t.set(PR, 4); t.set(RLR, 5); t.set(KR, 0xAAAA); t.set(PR, 1)
  assert.deepEqual([t.get(PR), t.get(RLR)], [4, 5])
})

test('once started it cannot be stopped, and it runs out only once', () => {
  const t = setup()
  t.set(KR, 0xCCCC); t.set(KR, 0); t.clock.advance(1e9)
  assert.equal(t.bites.length, 1)
})
