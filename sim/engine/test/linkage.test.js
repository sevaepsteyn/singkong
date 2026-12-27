// The linkage between the shock and the wheel, with the figures KingSong publishes: 88 mm at the wheel, 51 mm at the
// shock, a 750 lb spring. Checked against results worked out by hand. Run: node --test sim/engine/test/linkage.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Linkage, POUND_INCH, PUBLISHED, DAMPING, suspended } from '../linkage.js'
import { Suspension, SPRUNG } from '../suspension.js'
import { ridden, RIDERS } from '../rider.js'

const near = (a, b, by) => assert.ok(Math.abs(a - b) <= by, `${a}, expected ${b}`)
const run = (s, seconds, each = () => {}) => { for (let t = 0; t < seconds; t += 0.001) { s.step(0.001, 0); each(t) } }

test('a pound an inch is 4.4482 N / 25.4 mm = 175.127 N/m, so a 750 lb spring is 131.345 N/mm', () => {
  near(POUND_INCH, 175.1268, 1e-4); near(750 * POUND_INCH, 131345.1, 0.1)
})

test('KingSong\'s figures: 88 mm at the wheel, 51 mm at the shock, 750 lb an inch', () => {
  assert.deepEqual(PUBLISHED, { travel: 0.088, stroke: 0.051, rate: 750 * POUND_INCH })
})

test('with an even leverage the shock moves 51 / 88 = 0.5795 of the wheel\'s movement, and the wheel feels 131.345 x 0.5795^2 = 44.115 N/mm', () => {
  const l = new Linkage(PUBLISHED)
  for (const used of [0, 0.03, 0.088]) { near(l.ratio(used), 0.579545, 1e-6); near(l.shock(used), used * 51 / 88, 1e-12); near(l.stiffness(used), 44115.3, 0.1) }
  near(l.force(0), 0, 1e-9); near(l.force(0.02), 882.31, 0.01); near(l.force(0.088), 3882.15, 0.02)
})

test('preload is in millimetres of spring: 5 mm pushes 131.345 x 5 x 0.5795 = 380.60 N at the wheel before it moves', () => {
  const l = new Linkage({ ...PUBLISHED, preload: 0.005 })
  near(l.force(0), 380.60, 0.01); near(l.stiffness(0.04), 44115.3, 0.1)
  near(l.sag(1084.005), (1084.005 - 380.60) / 44115.3, 1e-6)
})

test('sag: 110.5 kg sinks 1084.0 N / 44.115 N/mm = 24.57 mm, 27.9 % of the travel; 96.9 kg 21.55 mm; and it stays between the stops', () => {
  const l = new Linkage(PUBLISHED)
  near(l.sag(110.5 * 9.81), 0.024572, 1e-6); near(l.sag(96.9 * 9.81), 0.021548, 1e-6)
  assert.equal(new Linkage({ ...PUBLISHED, preload: 0.02 }).sag(1084), 0)                 // 1522 N of preload holds it fully out
  assert.equal(l.sag(5000), 0.088)                                                         // more than 3882 N puts it on the stop
})

test('a linkage that gets stiffer: the shock still moves 51 mm in all, slowly at first (0.7 of the even leverage) and fast at the end (1.3)', () => {
  const l = new Linkage({ ...PUBLISHED, progression: 0.3 })
  near(l.ratio(0), 0.579545 * 0.7, 1e-6); near(l.ratio(0.044), 0.579545, 1e-6); near(l.ratio(0.088), 0.579545 * 1.3, 1e-6)
  near(l.shock(0), 0, 1e-12); near(l.shock(0.088), 0.051, 1e-12)
  // half way the shock has moved 0.5795 x (44 + 0.3 x (44^2 / 88 - 44)) = 0.5795 x 37.4 mm = 21.675 mm
  near(l.shock(0.044), 0.021675, 1e-6)
  assert.ok(l.stiffness(0.08) > l.stiffness(0.01) * 2)
})

test('whatever the leverage curve, pushing the wheel through its travel puts the same energy into the spring: 131.345 N/mm x (55^2 - 4^2) mm^2 / 2 = 197.61 J', () => {
  for (const progression of [-0.3, 0, 0.3, 0.6]) {
    const l = new Linkage({ ...PUBLISHED, preload: 0.004, progression }); let work = 0
    for (let k = 0; k < 8800; k++) work += l.force((k + 0.5) * 1e-5) * 1e-5
    near(work, 197.609, 0.01)
  }
})

test('the stiffness is the slope of the force, also where the leverage changes', () => {
  const l = new Linkage({ ...PUBLISHED, preload: 0.003, progression: 0.4 })
  for (const used of [0.01, 0.05, 0.08]) near(l.stiffness(used), (l.force(used + 1e-6) - l.force(used - 1e-6)) / 2e-6, 0.5)
})

test('the sag of a curved linkage is where its push equals the weight', () => {
  const l = new Linkage({ ...PUBLISHED, progression: 0.3 }), sag = l.sag(1084.005)
  assert.ok(sag > 0.024572 && sag < 0.088); near(l.force(sag), 1084.005, 1e-3)
})

test('a suspension on the linkage rests at the linkage\'s sag and bounces with the period 2 pi sqrt(110.5 kg / 44.115 N/mm) = 0.3145 s', () => {
  const s = new Suspension({ mass: 110.5, travel: 0.088, spring: new Linkage(PUBLISHED) })
  near(s.sag, 0.024572, 1e-6); run(s, 0.5); assert.ok(s.used > 0)
  s.settle(); near(s.used, 0.024572, 1e-6); s.used += 0.005
  const crossings = []; let before = s.used - s.sag
  run(s, 2, t => { const now = s.used - s.sag; if (before > 0 && now <= 0) crossings.push(t); before = now })
  assert.ok(crossings.length >= 5); near((crossings.at(-1) - crossings[0]) / (crossings.length - 1), 0.31446, 0.002)
})

test('the spring can be changed while riding: a 550 lb spring lets 110.5 kg sink 1084.0 / (96.320 x 0.5795^2) = 33.51 mm', () => {
  const s = suspended(110.5); s.settle(); s.spring.rate = 550 * POUND_INCH; run(s, 5)
  near(s.used, 0.033508, 1e-4); near(s.sag, 0.033508, 1e-6)
})

test('the page\'s suspension: KingSong\'s figures, our damping, the rider\'s load; the test rides\' SPRUNG is not touched', () => {
  const s = suspended(ridden(RIDERS.find(r => r.name === 'Average male')).carried)
  assert.equal(s.mass, 110.5); assert.equal(s.travel, 0.088); assert.equal(s.spring.stroke, 0.051); assert.equal(s.spring.rate, 750 * POUND_INCH); assert.equal(s.spring.preload, 0)
  assert.deepEqual(DAMPING, { compression: 1100, rebound: 2200 }); assert.equal(s.compression, 1100); assert.equal(s.rebound, 2200)
  // about a quarter and a half of the damping at which 110.5 kg (the average male on the 25 kg shell) on 44.115 N/mm
  // stops bouncing: 2 sqrt(44115 x 110.5) = 4416 N s/m
  near(DAMPING.compression / 4416, 0.25, 0.01); near(DAMPING.rebound / 4416, 0.5, 0.01)
  assert.deepEqual(SPRUNG, { mass: 102, travel: 0.08, stiffness: 25000, preload: 400, compression: 800, rebound: 1600 })
  const plain = new Suspension(SPRUNG); assert.equal(plain.spring, null); near(plain.sag, (102 * 9.81 - 400) / 25000, 1e-9)
})
