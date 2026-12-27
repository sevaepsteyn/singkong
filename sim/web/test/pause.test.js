// The ride waits while the page is out of sight, and goes on where it was. Needs a controller file; takes about 10 s.
// Run: node --test sim/web/test/pause.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Worker } from 'node:worker_threads'
import { files, image } from '../../engine/test/versions.js'

const file = files.findLast(f => f.includes('_v255')) ?? files.at(-1)
const wait = ms => new Promise(done => setTimeout(done, ms))

test('paused, the wheel\'s time stands still; let go, it goes on from there', { skip: !file && 'needs a controller file', timeout: 120_000 }, async t => {
  const worker = new Worker(new URL('./host.js', import.meta.url))
  t.after(() => worker.terminate())
  let time = null, states = 0
  const failed = new Promise((_, fail) => worker.on('error', fail))
  worker.on('message', data => { if (data.state) { time = data.state.time; states++ } })
  worker.postMessage({ on: true, firmware: new Uint8Array(image(file)), rider: { mass: 80, height: 1.75 } })
  await Promise.race([failed, (async () => { while (states < 10) await wait(50) })()])
  worker.postMessage({ pause: true })
  await wait(300)                                    // what was on its way has come
  const held = time, count = states
  await wait(1000)
  assert.equal(time, held); assert.equal(states, count)
  worker.postMessage({ pause: false })
  await wait(1000)
  assert.ok(time > held + 0.1, `${time} after ${held}`)             // riding again (a busy computer rides slowly: no more is asked)
  assert.ok(time < held + 1.3, `${time} after ${held}`)             // and not racing to make up the second it waited
})

test('"Stand it up" does nothing to a wheel that is riding: no restart', { skip: !file && 'needs a controller file', timeout: 120_000 }, async t => {
  const worker = new Worker(new URL('./host.js', import.meta.url))
  t.after(() => worker.terminate())
  const failed = new Promise((_, fail) => worker.on('error', fail))
  let time = null, states = 0, state = null
  const said = []
  worker.on('message', data => { if (data.state) { state = data.state; time = data.state.time; states++ } if (data.say) said.push(data.say) })
  worker.postMessage({ on: true, firmware: new Uint8Array(image(file)), rider: { mass: 80, height: 1.75 } })
  await Promise.race([failed, (async () => { while (states < 25 || !state.driven) await wait(50) })()])
  const before = time, heard = said.length
  worker.postMessage({ stand: true })
  await wait(1500)
  assert.equal(said.length, heard, said.slice(heard).join(' / '))       // no "Standing it up and switching on…"
  assert.ok(state.driven && !state.fallen)
  assert.ok(time > before + 0.1 && time < before + 2, `${time} after ${before}`)   // the wheel's time went on from where it was: nothing started over
})
