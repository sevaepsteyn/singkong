// The suspension: one spring and one damper between the wheel and everything that rides on it. Checked against results
// worked out by hand. Run: node --test sim/engine/test/suspension.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Suspension, ROADS } from '../suspension.js'

const near = (a, b, by) => assert.ok(Math.abs(a - b) <= by, `${a}, expected ${b}`)
const SOFT = { mass: 100, travel: 0.08, stiffness: 25000, preload: 400, compression: 800, rebound: 1600 }
const run = (s, seconds, height = () => 0, each = () => {}) => { for (let t = 0; t < seconds; t += 0.001) { s.step(0.001, height(t)); each(t) } }

test('standing still it sinks until the spring carries the weight: (100 kg x 9.81 - 400 N) / 25 N/mm = 23.24 mm', () => {
  const s = new Suspension(SOFT)
  near(s.sag, 0.02324, 1e-6)
  run(s, 5); near(s.used, 0.02324, 1e-4); near(s.rate, 0, 1e-4)
  s.settle(); near(s.used, 0.02324, 1e-9)
  near(s.rise, 0.08 - 0.02324, 1e-9)
})

test('a preload above the weight holds it fully out, and a spring too soft lets it sit on the stop', () => {
  assert.equal(new Suspension({ ...SOFT, preload: 1200 }).sag, 0)
  assert.equal(new Suspension({ ...SOFT, preload: 0, stiffness: 5000 }).sag, 0.08)
  const s = new Suspension({ ...SOFT, preload: 1200 }); run(s, 1); near(s.used, 0, 1e-9)
})

test('with no damping it bounces with the period 2 pi sqrt(mass / stiffness) = 0.3974 s', () => {
  const s = new Suspension({ ...SOFT, compression: 0, rebound: 0 }); s.settle(); s.used += 0.005
  const crossings = []; let before = s.used - s.sag
  run(s, 2, () => 0, t => { const now = s.used - s.sag; if (before > 0 && now <= 0) crossings.push(t); before = now })
  assert.ok(crossings.length >= 4)
  near((crossings.at(-1) - crossings[0]) / (crossings.length - 1), 0.3974, 0.002)
})

test('more rebound damping lets it come back more slowly after being pushed down', () => {
  const back = rebound => { const s = new Suspension({ ...SOFT, rebound }); s.settle(); s.used += 0.03; let at = null
    run(s, 3, () => 0, t => { if (at === null && s.used - s.sag < 0.005) at = t }); return at }
  const quick = back(1000), slow = back(6000)
  assert.ok(quick > 0.02 && slow > quick * 2, `${quick} s and ${slow} s`)
})

test('compression damping works only while it is being pushed in: it changes how far a step in the road pushes it, and not the return', () => {
  const peak = compression => { const s = new Suspension({ ...SOFT, compression }); s.settle(); let most = 0
    run(s, 1, t => Math.min(0.03, t * 3), () => { most = Math.max(most, s.used) }); return most }
  assert.ok(peak(4000) < peak(300) - 0.002, `${peak(4000)} and ${peak(300)}`)
  const back = compression => { const s = new Suspension({ ...SOFT, compression, rebound: 0 }); s.settle(); s.used += 0.03; let at = null
    run(s, 1, () => 0, t => { if (at === null && s.used <= s.sag) at = t }); return at }
  assert.equal(back(4000), back(300))
})

test('a kerb taken at once uses all the travel and no more, and that is counted once', () => {
  const s = new Suspension(SOFT); s.settle(); let most = 0, least = 1
  run(s, 2, t => t < 0.1 ? 0 : 0.2, () => { most = Math.max(most, s.used); least = Math.min(least, s.used) })
  assert.equal(most, 0.08); assert.ok(least >= 0); assert.equal(s.hits, 1)
  near(s.used, s.sag, 1e-3)
  near(s.height, 0.2 + s.rise, 1e-9)
})

test('the settings can be changed while riding', () => {
  const s = new Suspension(SOFT); s.settle(); s.stiffness = 50000; run(s, 5)
  near(s.used, (981 - 400) / 50000, 1e-4)
})

test('the roads: flat; bumps 5 cm high and 0.6 m long every 20 m; rough ground within 1.5 cm', () => {
  assert.equal(ROADS.smooth(123.4), 0)
  near(ROADS.bumps(10), 0.05, 1e-9); near(ROADS.bumps(30), 0.05, 1e-9); assert.equal(ROADS.bumps(10.31), 0); assert.equal(ROADS.bumps(20), 0); near(ROADS.bumps(10.15), 0.025, 1e-9)
  let low = 1, high = -1; for (let x = 0; x < 200; x += 0.01) { low = Math.min(low, ROADS.rough(x)); high = Math.max(high, ROADS.rough(x)) }
  assert.ok(low >= 0 && high <= 0.015 && high - low > 0.008, `${low} to ${high}`)
})
