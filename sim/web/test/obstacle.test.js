// The dirt road in the page: the Suspension panel's words for an obstacle, and a ride of 2.55 in the page's worker that leaves the paved road,
// crosses the grass and goes over the first bump. Run: node --test sim/web/test/obstacle.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { obstacleRows } from '../obstacle.js'
import { ride, more } from './riding.js'
import { RIDERS } from '../../engine/rider.js'
import { riderParts, joints } from '../rider.js'
import { crouched, crouch } from '../crouch.js'

test('the rows: nothing before the first obstacle, then its size, the flight, the landing and the travel, with a warning for the stop', () => {
  const rows = obstacleRows(0.088), text = s => rows.map(([, words]) => words(s)), warn = s => rows.map(([, , warns]) => warns(s))
  assert.deepEqual(text({}), ['nothing yet', '…', '…', '…', '…', '…']); assert.deepEqual(warn({}), Array(6).fill(false))
  const obstacle = { kind: 'jump', size: 0.22, kmh: 15.2, air: 0.352, far: 1.54, down: 2.26, used: 0.088, hits: 1, knees: 0.1626, thrown: true }
  assert.deepEqual(text({ air: 0, obstacle }), ['jump of 22 cm, at 15 km/h', '0.35 s, 1.5 m', '2.3 m/s', '88 mm, 100 %: hit the stop', '16 cm', 'thrown off: the knees were bent right through']); assert.deepEqual(warn({ air: 0, obstacle }), [false, false, false, true, false, true])
  assert.equal(text({ air: 0.1, obstacle })[0], 'in the air')
  assert.deepEqual(text({ air: 0, obstacle: { ...obstacle, air: 0, used: 0.044, hits: 0, knees: 0.06, thrown: false } }).slice(1), ['not at all', 'not in the air', '44 mm, 50 %', '6 cm', 'stayed on'])
})

test('the drawn knees: shin and thigh keep their lengths, the feet stay, the knee goes forward, and level again nothing has moved', () => {
  for (const rider of RIDERS.filter(r => r.mass)) {
    const at = joints(rider), long = (a, b) => Math.hypot(...a.map((v, k) => v - b[k]))
    for (const down of [-0.01, 0, 0.05, 0.114]) {
      const legs = crouched(rider, down)
      assert.ok(Math.abs(long(legs.ankle, legs.knee) - long(at.ankle, at.knee)) < 1e-9 && Math.abs(long(legs.knee, legs.hip) - long(at.knee, at.hip)) < 1e-9)
      assert.ok(Math.abs(at.hip[1] - legs.hip[1] - down) < 0.02); if (down > 0) assert.ok(legs.knee[0] > at.knee[0])
      if (!down) assert.ok(long(legs.knee, at.knee) < 1e-6)
    }
    const parts = riderParts(rider), first = parts.map(p => [...p.place]); crouch(parts, rider, 0.1)
    const head = parts.findIndex(p => p.name === 'head'); assert.ok(Math.abs(first[head][13] - parts[head].place[13] - 0.1) < 1e-6)
    assert.ok(parts.every((p, k) => p.group === 'rider' || p.place.every((v, i) => v === first[k][i])))
    crouch(parts, rider, 0); parts.forEach((p, k) => assert.deepEqual([...p.place], first[k]))
  }
})

test('a ride from the paved road over the grass to the dirt: level until there, then off the ground at the first bump and down again', more, () => ride(RIDERS[0], async ({ send, until, last, states }) => {
  // steered as with the keys: the lean to the side turns the wheel towards a line ahead, first the dirt road's middle
  const aim = side => { const s = last(), want = Math.max(-0.5, Math.min(0.5, (side - s.z) * 0.25)); send({ lean: (12 / 3.6 - s.kmh / 3.6) * 0.04 + 0.01, tip: Math.max(-0.25, Math.min(0.25, (want - s.heading) * 0.5)) }) }
  const go = async (side, met, within) => { const end = last().time + within; while (!met(last())) { assert.ok(last().time < end && !last().fallen, `${JSON.stringify(last())}`); aim(side); const t = last().time; await until(s => s.time > t + 0.09) } }
  await go(0, s => s.x > 12, 20); assert.equal(last().obstacle, null)
  await go(8, s => s.x > 48, 30); assert.ok(Math.abs(last().z - 8) < 1, `${last().z}`)
  assert.ok(states.every(s => s.air === 0 && s.ground === 0 && s.obstacle === null))
  await go(8, s => s.x > 60, 12)
  const { obstacle } = last(); assert.equal(obstacle.kind, 'bump'); assert.equal(obstacle.size, 0.1); assert.equal(obstacle.start, 50)
  assert.ok(obstacle.air > 0.1 && obstacle.used > 0.03 && obstacle.hits === 0, JSON.stringify(obstacle)); assert.equal(last().hits, 0)
  assert.ok(obstacle.knees > 0.06 && !obstacle.thrown); assert.ok(Math.max(...states.map(s => s.knees)) > 0.01 && Math.min(...states.map(s => s.knees)) < -0.01)      // the knees bend and straighten
  const over = states.filter(s => s.x > 50 && s.x < 52)
  assert.ok(over.some(s => s.air > 0 && s.ground > 0.02)); assert.ok(Math.max(...over.map(s => s.ground)) > 0.095)
  // and back over the grass to the paved road, which is level again
  await go(0, s => s.z < 2, 20); assert.equal(last().ground, 0); assert.equal(last().air, 0)
}))
