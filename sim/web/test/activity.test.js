// How the Architecture panel turns the worker's counts into light: a part or a link is lit when something passed, stays
// lit between two samples, and fades after. Expected values are worked by hand.
// Run: node --test sim/web/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Activity } from '../activity.js'

// A sample as the worker posts it: the wheel's time, the totals so far, and the levels now
const sample = (time, counts = {}, levels = {}, last = {}) => ({ time, counts, levels, last })
const near = (a, b, by = 1e-9) => assert.ok(Math.abs(a - b) <= by, `${a} is not ${b}`)

test('a count lights when its total has grown, holds, and fades by 1/e in each fade time after', () => {
  const a = new Activity({ hold: 0.15, fade: 0.4 })
  a.take(sample(0, { bytes: 10 }), 100)
  assert.equal(a.glow(['bytes'], 100), 0)                           // the first sample: nothing to compare with
  a.take(sample(0.1, { bytes: 13 }), 100.1)
  assert.equal(a.glow(['bytes'], 100.1), 1)
  assert.equal(a.glow(['bytes'], 100.2), 1)                         // held until the next sample is due
  near(a.glow(['bytes'], 100.65), Math.exp(-1), 1e-9)                     // 0.4 s after the hold
  near(a.glow(['bytes'], 101.05), Math.exp(-2))
  assert.equal(a.glow(['bytes'], 105), 0)                           // gone: exactly nothing, so nothing is written
})

test('a count that stands still does not light, and one that goes back is a new start', () => {
  const a = new Activity()
  a.take(sample(0, { bytes: 10 }), 0); a.take(sample(0.1, { bytes: 10 }), 0.1)
  assert.equal(a.glow(['bytes'], 0.1), 0)
  a.take(sample(0.2, { bytes: 3 }), 0.2)                            // a new ride counts from nothing again
  assert.equal(a.glow(['bytes'], 0.2), 0)
  a.take(sample(0.3, { bytes: 4 }), 0.3)
  assert.equal(a.glow(['bytes'], 0.3), 1)
})

test('a level is lit for as long as it is on, from the first sample, and fades when it goes off', () => {
  const a = new Activity({ hold: 0.15, fade: 0.4, thresholds: { amps: 0.05 } })
  a.take(sample(0, {}, { driven: 1, amps: 0.01 }), 10)
  assert.equal(a.glow(['driven'], 10), 1)
  assert.equal(a.glow(['driven'], 60), 1)                           // still on at the last sample: it stays lit
  assert.equal(a.glow(['amps'], 10), 0)                             // below what counts as flowing
  a.take(sample(0.1, {}, { driven: 0, amps: -2 }), 60)
  assert.equal(a.glow(['amps'], 60), 1)                             // either way round
  assert.equal(a.glow(['driven'], 60.1), 1)
  near(a.glow(['driven'], 60.55), Math.exp(-1))
})

test('several signals: the brightest counts; a name the worker never sent is dark', () => {
  const a = new Activity()
  a.take(sample(0, { out: 0, back: 0 }), 0); a.take(sample(0.1, { out: 5, back: 0 }), 0.1)
  assert.equal(a.glow(['back', 'out'], 0.1), 1)
  assert.equal(a.glow(['back'], 0.1), 0)
  assert.equal(a.glow(['nothing'], 0.1), 0)
  assert.equal(a.glow([], 0.1), 0)
})

test('the rate is the growth over the last second of the wheel\'s time, not of the clock on the wall', () => {
  const a = new Activity({ span: 1 })
  assert.equal(a.rate('bytes'), null)
  a.take(sample(5.0, { bytes: 100 }), 0)
  assert.equal(a.rate('bytes'), null)                               // one sample is no rate
  for (let k = 1; k <= 30; k++) a.take(sample(5 + k * 0.1, { bytes: 100 + k * 96 }), k * 0.5)    // the computer runs at a fifth of real time
  near(a.rate('bytes'), 960, 1e-6)
  for (let k = 31; k <= 45; k++) a.take(sample(5 + k * 0.1, { bytes: 100 + 30 * 96 }), k * 0.5)  // then silence for 1.5 s
  assert.equal(a.rate('bytes'), 0)
})

test('a level can be asked for by its sign: a current lights the way it goes', () => {
  const a = new Activity({ hold: 0.15, fade: 0.4, thresholds: { amps: 0.05 } })
  a.take(sample(0, {}, { amps: -3 }), 0)
  assert.deepEqual([a.glow(['amps'], 0), a.glow(['amps+'], 0), a.glow(['amps-'], 0)], [1, 0, 1])
  a.take(sample(0.1, {}, { amps: 3 }), 0.1)
  assert.equal(a.glow(['amps+'], 0.1), 1); near(a.glow(['amps-'], 0.65), Math.exp(-1))   // the other way fades
})

test('the last level and the last words are kept, and clear forgets everything', () => {
  const a = new Activity()
  a.take(sample(0, { bytes: 1 }, { volts: 83.9 }, { pack3: '42' }), 0); a.take(sample(0.1, { bytes: 2 }, { volts: 83.8 }, { pack3: '44' }), 0.1)
  assert.equal(a.level('volts'), 83.8); assert.equal(a.last.pack3, '44'); assert.equal(a.level('nothing'), undefined)
  a.clear()
  assert.equal(a.glow(['bytes'], 0.1), 0); assert.equal(a.rate('bytes'), null); assert.equal(a.level('volts'), undefined); assert.deepEqual(a.last, {})
})
