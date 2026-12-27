// The dirt road in the page: the Suspension panel's words for an obstacle, and a ride of 2.55 in the page's worker that leaves the paved road,
// crosses the grass and goes over the first bump. Run: node --test sim/web/test/obstacle.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { obstacleRows } from '../obstacle.js'
import { ride, more } from './riding.js'
import { RIDERS } from '../../engine/rider.js'

test('the rows: nothing before the first obstacle, then its size, the flight, the landing and the travel, with a warning for the stop', () => {
  const rows = obstacleRows(0.088), text = s => rows.map(([, words]) => words(s)), warn = s => rows.map(([, , warns]) => warns(s))
  assert.deepEqual(text({}), ['nothing yet', '…', '…', '…']); assert.deepEqual(warn({}), [false, false, false, false])
  const obstacle = { kind: 'jump', size: 0.22, kmh: 15.2, air: 0.352, far: 1.54, down: 2.26, used: 0.088, hits: 1 }
  assert.deepEqual(text({ air: 0, obstacle }), ['jump of 22 cm, at 15 km/h', '0.35 s, 1.5 m', '2.3 m/s', '88 mm, 100 %: hit the stop']); assert.deepEqual(warn({ air: 0, obstacle }), [false, false, false, true])
  assert.equal(text({ air: 0.1, obstacle })[0], 'in the air')
  assert.deepEqual(text({ air: 0, obstacle: { ...obstacle, air: 0, used: 0.044, hits: 0 } }).slice(1), ['not at all', 'not in the air', '44 mm, 50 %'])
})

test('a ride from the paved road over the grass to the dirt: level until there, then off the ground at the first bump and down again', more, () => ride(RIDERS[0], async ({ send, until, last, states }) => {
  // steered as with the keys: the lean to the side turns the wheel towards a line ahead, first the dirt road's middle
  const aim = side => { const s = last(), want = Math.max(-0.5, Math.min(0.5, (side - s.z) * 0.25)); send({ lean: (12 / 3.6 - s.kmh / 3.6) * 0.04 + 0.01, tip: Math.max(-0.25, Math.min(0.25, (want - s.heading) * 0.5)) }) }
  const go = async (side, met, within) => { const end = last().time + within; while (!met(last())) { assert.ok(last().time < end && !last().fallen, `${JSON.stringify(last())}`); aim(side); const t = last().time; await until(s => s.time > t + 0.09) } }
  await go(0, s => s.x > 12, 20); assert.equal(last().obstacle, null)
  await go(8, s => s.x > 48, 30); assert.ok(Math.abs(last().z - 8) < 1, `${last().z}`)
  assert.ok(states.every(s => s.air === 0 && s.ground === 0 && s.obstacle === null))
  await go(8, s => s.x > 60, 12)
  const { obstacle } = last(); assert.equal(obstacle.kind, 'bump'); assert.equal(obstacle.size, 0.06); assert.equal(obstacle.start, 50)
  assert.ok(obstacle.air > 0.1 && obstacle.used > 0.03 && obstacle.hits === 0, JSON.stringify(obstacle)); assert.equal(last().hits, 0)
  const over = states.filter(s => s.x > 50 && s.x < 52)
  assert.ok(over.some(s => s.air > 0 && s.ground > 0.02)); assert.ok(Math.max(...over.map(s => s.ground)) > 0.055)
  // and back over the grass to the paved road, which is level again
  await go(0, s => s.z < 2, 20); assert.equal(last().ground, 0); assert.equal(last().air, 0)
}))
