// The odometer set from the page, through the worker: on a wheel that is off, on its stand and balancing with a rider, and what the
// program then takes as a speed limit. Needs a controller file; takes about 15 s.
// Run: node --test sim/web/test/odometer-ride.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { ride, more, RIDER } from './riding.js'
import { setting } from '../settings.js'

const kit = ({ send, until, told }) => {
  const now = () => told.findLast(t => t.settings), wound = async metres => { const from = told.length; send({ odometer: metres }); await until(() => told.slice(from).some(t => t.wound)); return told.findLast(t => t.wound).wound.done }
  // ask for a tilt-back speed, and say what the wheel holds a second later
  const limit = async (speed, pass) => { send({ commands: setting('limit').write(speed, now().settings) }); await pass(1); return now().settings.limit }
  return { now, wound, limit }
}

test('switched off on its stand: nothing is started; switched on, the program takes the higher limit', more, () => ride(RIDER, async all => {
  const { send, until, pass, last } = all, { now, wound, limit } = kit(all)
  send({ settings: true }); await until(() => now()?.distance); assert.deepEqual([now().distance.odometer, now().distance.trip, now().distance.caps.below], [0, undefined, 50])
  assert.equal(await wound(6000), true); await pass(0.5); assert.deepEqual([last().powered, last().parked, now().distance.odometer], [false, true, 6000])
  send({ button: true }); await pass(1.5); send({ button: false }); await pass(3); assert.equal(last().powered, true)
  assert.equal(await limit(60, pass), 60)
  // on its stand and on: started again, still there and still on, and the limit stays
  assert.equal(await wound(100), true); await pass(1); assert.deepEqual([last().powered, last().parked, now().distance.odometer, now().settings.limit], [true, true, 100, 60])
  assert.equal(await limit(20, pass), 20); assert.equal(await limit(51, pass), 20, 'under 5 km more than 50 is refused')
}, false))

test('balancing at a standstill it is started again and balances; rolling it is refused', more, () => ride(RIDER, async all => {
  const { send, until, pass, last, states } = all, { now, wound, limit } = kit(all)
  send({ settings: true }); await until(() => now()?.distance); assert.equal(await limit(60, pass), 20)
  assert.equal(await wound(5001), true); await pass(1); assert.deepEqual([last().driven, last().fallen, last().aboard, now().distance.odometer], [true, false, true, 5001])
  assert.equal(await limit(60, pass), 60)
  send({ lean: 0.03 }); await until(s => s.kmh > 5); const from = states.length; assert.equal(await wound(0), false); await pass(1)
  assert.ok(states.slice(from).every(s => s.powered)); assert.ok(now().distance.odometer >= 5001 && now().distance.trip > 0)
}))
