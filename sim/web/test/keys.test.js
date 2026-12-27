// How the keys move the rider's lean. Run with: node --test sim/web/test/
// The figures are made up for the feel of the keys; the tests fix what a rider at the keyboard can count on.

import { test } from 'node:test'
import assert from 'node:assert/strict'
import { leaned, tapped, LEAN, TIP, TAP, FAR } from '../keys.js'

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

test('the lean forward or back stays when the key is let go; the lean to the side dies away', () => {
  let at = hold({ lean: 0, tip: 0 }, { ahead: 1, side: 1 }, 0.4)
  const lean = at.lean
  at = hold(at, {}, 5)
  assert.equal(at.lean, lean)
  assert.equal(at.tip, 0)
  assert.ok(hold(at, { ahead: -1 }, 0.2).lean < lean)        // the other key takes it back
})

test('Space stands the rider upright quickly, whatever else is held', () => {
  const at = hold({ lean: LEAN, tip: TIP }, { upright: true, ahead: 1, side: 1 }, 0.5)
  assert.deepEqual(at, { lean: 0, tip: 0 })
})

test('the keys do nothing to the lean in no time', () => {
  assert.deepEqual(leaned({ lean: 3, tip: -2 }, { ahead: 1, side: 1, upright: false }, 0), { lean: 3, tip: -2 })
})

test('every press leans the rider by a step, however short it was, within the same limit', () => {
  assert.deepEqual(tapped({ lean: 0, tip: 3 }, 2), { lean: 2 * TAP, tip: 3 })
  assert.deepEqual(tapped({ lean: 2 * TAP, tip: 0 }, -2), { lean: 0, tip: 0 })          // as many back as forward: upright, exactly
  assert.equal(tapped({ lean: LEAN, tip: 0 }, 1).lean, LEAN)
})

test('with Shift the keys lean much further and faster; without it a lean that far only comes back', () => {
  const far = hold({ lean: 0, tip: 0 }, { ahead: 1, side: -1, far: true }, 5)
  assert.deepEqual([far.lean, far.tip], [FAR.lean, -FAR.tip])
  assert.ok(FAR.lean > 2 * LEAN && FAR.tip > TIP)
  assert.ok(hold({ lean: 0, tip: 0 }, { ahead: 1, far: true }, 0.2).lean > hold({ lean: 0, tip: 0 }, { ahead: 1 }, 0.2).lean)
  assert.equal(tapped({ lean: 0, tip: 0 }, 1, true).lean, FAR.tap)
  // Shift let go: the forward key adds nothing to a lean past its own limit, and does not pull it back; the back key takes it back
  const kept = { lean: far.lean, tip: 0 }
  assert.equal(hold(kept, { ahead: 1 }, 1).lean, FAR.lean); assert.equal(tapped(kept, 2).lean, FAR.lean)
  assert.ok(hold(kept, { ahead: -1 }, 0.5).lean < FAR.lean); assert.equal(tapped(kept, -1).lean, FAR.lean - TAP)
  assert.equal(hold(kept, { upright: true }, 2).lean, 0)
})
