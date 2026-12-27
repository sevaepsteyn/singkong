// What the corner's third button offers for each way the wheel can stand. Run: node --test sim/web/test/corner.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { offered, WALK } from '../corner.js'

const RIDING = { fallen: false, parked: false, powered: true, driven: true, held: false, kmh: 0 }
const words = state => { const o = offered({ ...RIDING, ...state }); return [o.label, o.act, o.off] }

test('on the stand, or on the way there, it stands the wheel up', () => {
  assert.deepEqual(words({ parked: true, powered: false, driven: false }), ['Stand it up', 'stand', false])
  assert.deepEqual(words({ parked: true, driven: false }), ['Stand it up', 'stand', false])
  assert.deepEqual(words({ driven: false }), ['Stand it up', 'stand', false])                          // switched on, the motor off, going down
  assert.deepEqual(words({ powered: false, driven: false, held: true }), ['Stand it up', 'stand', false])   // off and held upright
})

test('balanced by the program it parks, but only slower than a walk and not while it is being stood up', () => {
  assert.deepEqual(words({}), ['Park', 'park', false])
  assert.deepEqual(words({ kmh: -(WALK - 0.1) }), ['Park', 'park', false])
  assert.deepEqual(words({ kmh: WALK }), ['Park', 'park', true])
  assert.deepEqual(words({ kmh: -25 }), ['Park', 'park', true])
  assert.deepEqual(words({ held: true }), ['Park', 'park', true])
})

test('after a fall, or off with nothing holding it, it resets', () => {
  assert.deepEqual(words({ fallen: true }), ['Reset', 'stand', false])
  assert.deepEqual(words({ fallen: true, powered: false, driven: false }), ['Reset', 'stand', false])
  assert.deepEqual(words({ powered: false, driven: false }), ['Reset', 'stand', false])
})

test('a chip that has stopped can only be reset, however the wheel stood when it did', () => {
  for (const state of [{}, { kmh: 25 }, { held: true }, { parked: true, driven: false }]) assert.deepEqual(words({ ...state, halted: true }), ['Reset', 'stand', false])
  assert.equal(offered({ ...RIDING, parked: true, halted: true, plugged: true }).off, true)      // with the charger's cable in, the wheel is not stood up
})
