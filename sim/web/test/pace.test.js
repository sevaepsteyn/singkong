// The small helpers that keep the page and the worker from doing work twice or waiting for nothing.
// Run: node --test sim/web/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Worker } from 'node:worker_threads'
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

test('work that keeps asking for its next turn lets messages from another thread in', async () => {
  // the worker always has more work, as a ride that is behind the clock does; it stops when it is told to
  const code = `const { parentPort } = require('node:worker_threads'); let turns = 0
    parentPort.on('message', () => { parentPort.postMessage(turns); process.exit() })
    import(${JSON.stringify(new URL('../pace.js', import.meta.url).href)}).then(({ soon }) => { const turn = () => { turns++; const end = performance.now() + 2; while (performance.now() < end); if (turns < 1500) soon(turn); }; turn(); parentPort.postMessage('going') })`
  const worker = new Worker(code, { eval: true }), turns = await new Promise((done, fail) => { worker.on('error', fail); worker.on('message', m => m === 'going' ? worker.postMessage('stop') : done(m)) })
  assert.ok(turns < 500, `let in after ${turns} turns`)
})
