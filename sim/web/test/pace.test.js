// The small helpers that keep the page and the worker from doing work twice or waiting for nothing.
// Run: node --test sim/web/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { soon, differs } from '../pace.js'

test('soon runs the work later, not at once, each piece once and in the order asked', async () => {
  const guard = setTimeout(() => {}, 5000), ran = []
  await new Promise(done => { soon(() => ran.push('a')); soon(() => { ran.push('b'); done() }); assert.deepEqual(ran, []) })
  assert.deepEqual(ran, ['a', 'b'])
  clearTimeout(guard)
})

test('soon does not wait for a timer: 300 turns, each asking for the next, take far less than 300 timers would', async () => {
  const guard = setTimeout(() => {}, 5000), began = performance.now()
  let turns = 0
  await new Promise(done => { const turn = () => ++turns < 300 ? soon(turn) : done(); soon(turn) })
  assert.equal(turns, 300)
  assert.ok(performance.now() - began < 250, `${(performance.now() - began).toFixed(0)} ms`)     // timers in Node: 1 ms each at best
  clearTimeout(guard)
})

test('differs says yes the first time and whenever the value is not the last one given', () => {
  const changed = differs()
  assert.equal(changed('a'), true); assert.equal(changed('a'), false); assert.equal(changed('b'), true)
  assert.equal(changed('a'), true); assert.equal(changed(undefined), true); assert.equal(changed(undefined), false)
  const other = differs()
  assert.equal(other('a'), true)                                                    // each keeps its own last value
})
