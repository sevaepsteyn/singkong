// The part of the Architecture drawing that is in sight: the whole of it at first, then nearer or moved by hand.
// Expected values are worked by hand.
// Run: node --test sim/web/test/viewport.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { whole, nearer, shifted, spot, beside, NEAREST } from '../viewport.js'

const picture = [-100, 0, 1000, 500], stage = { width: 800, height: 500 }

test('whole: the picture fills the stage one way and is centred the other', () => {
  assert.deepEqual(whole(picture, stage), { x: -100, y: -62.5, scale: 0.8 })             // 800 / 1000; 500 high shows 625
  assert.deepEqual(whole(picture, { width: 2000, height: 500 }), { x: -600, y: 0, scale: 1 })
})

test('spot: where a point of the drawing lies on the stage', () => {
  assert.deepEqual(spot({ x: -100, y: -50, scale: 2 }, [0, 0]), [200, 100])
})

test('nearer: the point under the pointer stays where it is; no further away than the whole, no nearer than the limit', () => {
  const start = whole(picture, stage), at = [600, 100], view = nearer(start, 2, at, picture, stage)
  assert.equal(view.scale, 1.6)
  const under = [start.x + at[0] / start.scale, start.y + at[1] / start.scale]
  assert.deepEqual(spot(view, under).map(v => Math.round(v * 1e6) / 1e6), at)
  assert.deepEqual(nearer(view, 0.01, [0, 0], picture, stage), start)                     // out again: the whole of it
  assert.equal(nearer(view, 1000, at, picture, stage).scale, NEAREST)
})

test('shifted: the picture moves with the pointer, and its middle stays in reach', () => {
  const view = { x: 100, y: 100, scale: 2 }
  assert.deepEqual(shifted(view, [20, -10], picture, stage), { x: 90, y: 105, scale: 2 })
  const far = shifted(view, [1e6, 1e6], picture, stage)
  assert.deepEqual(far, { x: -300, y: -125, scale: 2 })                                   // the picture's corner at the middle of the stage
})

test('beside: a card lies next to its box and does not cover it while there is room, and is always inside the stage', () => {
  const card = { width: 300, height: 200 }, room = { width: 1000, height: 500 }
  assert.deepEqual(beside([100, 50, 150, 40], card, room), { left: 258, top: 50 })
  assert.deepEqual(beside([800, 400, 150, 40], card, room), { left: 492, top: 292 })      // no room to the right: to the left, and moved up
  assert.deepEqual(beside([200, 50, 650, 40], card, room), { left: 200, top: 98 })        // neither: below
  assert.deepEqual(beside([200, 400, 650, 40], card, room), { left: 200, top: 192 })      // or above
  assert.deepEqual(beside([-900, -900, 10, 10], card, room), { left: 8, top: 8 })
  const { left, top } = beside([20, 20, 300, 200], { width: 320, height: 230 }, { width: 340, height: 250 }); assert.ok(left >= 0 && top >= 0 && left + 320 <= 340 && top + 230 <= 250)
})

test('beside: a second card goes where it covers no other, and as little as it can if there is no such place', () => {
  const card = { width: 300, height: 200 }, room = { width: 1000, height: 500 }, lying = (left, top) => ({ left, top, width: 300, height: 200 })
  assert.deepEqual(beside([400, 50, 100, 40], card, room, [lying(600, 300)]), { left: 508, top: 50 })                     // not in the way
  assert.deepEqual(beside([400, 50, 100, 40], card, room, [lying(508, 50)]), { left: 92, top: 50 })                       // the other side
  assert.deepEqual(beside([400, 50, 100, 40], card, room, [lying(508, 50), lying(92, 50)]), { left: 508, top: 258 })      // past the first: 50 + 200 + 8
  // two tall cards for boxes at the left: the second stands beside the first, not on it
  assert.deepEqual(beside([20, 100, 60, 30], { width: 400, height: 450 }, room, [{ left: 88, top: 42, width: 400, height: 450 }]), { left: 496, top: 42 })
})
