// How the keys move the rider's lean. Run with: node --test sim/web/test/
// The figures are made up for the feel of the keys; the tests fix what a rider at the keyboard can count on.

import { test } from 'node:test'
import assert from 'node:assert/strict'
import { leaned, LEAN, TIP } from '../keys.js'

const still = { ahead: 0, side: 0, upright: false }
// Hold these keys for so many seconds, in pictures of 1/60 s
const hold = (from, keys, seconds) => { let at = from; for (let i = 0; i < Math.round(seconds * 60); i++) at = leaned(at, { ...still, ...keys }, 1 / 60); return at }

test('a held key leans the rider further, up to a limit the wheel can hold', () => {
  const short = hold({ lean: 0, tip: 0 }, { ahead: 1 }, 0.2), long = hold({ lean: 0, tip: 0 }, { ahead: 1 }, 5)
  assert.ok(short.lean > 1 && short.lean < long.lean)
  assert.equal(long.lean, LEAN)
  assert.ok(LEAN <= 10)                                // 15.5° held from a standstill threw the wheel over, seen in Chrome with the default rider
  assert.equal(hold({ lean: 0, tip: 0 }, { ahead: -1 }, 5).lean, -LEAN)
  assert.equal(hold({ lean: 0, tip: 0 }, { side: 1 }, 5).tip, TIP)
})

test('with the keys let go the rider comes back upright: two taps do not leave a lean behind', () => {
  let at = hold({ lean: 0, tip: 0 }, { ahead: 1 }, 0.4)
  at = hold(at, {}, 0.3); at = hold(at, { ahead: 1 }, 0.4)
  const peak = at.lean
  at = hold(at, {}, 1)
  assert.ok(at.lean < peak / 4, `${at.lean} of ${peak}`)
  assert.deepEqual(hold(at, {}, 4), { lean: 0, tip: 0 })     // and all the way, not nearly
})

test('Space stands the rider upright quickly, whatever else is held', () => {
  const at = hold({ lean: LEAN, tip: TIP }, { upright: true, ahead: 1, side: 1 }, 0.5)
  assert.deepEqual(at, { lean: 0, tip: 0 })
})

test('the keys do nothing to the lean in no time', () => {
  assert.deepEqual(leaned({ lean: 3, tip: -2 }, { ahead: 1, side: 1, upright: false }, 0), { lean: 3, tip: -2 })
})
