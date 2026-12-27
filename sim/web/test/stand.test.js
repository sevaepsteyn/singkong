// The page's worker after a fall: "Stand it up" must leave the wheel standing still, switched on and balancing, not
// falling again. Needs a controller file; takes about 20 s. Run: node --test sim/web/test/stand.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Worker } from 'node:worker_threads'
import { files, image } from '../../engine/test/versions.js'

const file = files.findLast(f => f.includes('_v255')) ?? files.at(-1)

// A ride in the worker that falls the given way, is stood up, and is watched for five seconds of the wheel's time
async function stoodUp(fall) {
  const worker = new Worker(new URL('./host.js', import.meta.url)), states = []
  let check = null
  const until = met => new Promise(done => { check = () => { if (met()) { check = null; done() } }; check() })
  worker.on('message', data => { if (data.state) states.push(data.state); check?.() })
  const failed = new Promise((_, fail) => worker.on('error', fail))
  try {
    worker.postMessage({ firmware: new Uint8Array(image(file)), rider: { mass: 80, height: 1.75 } })
    await Promise.race([failed, until(() => states.length >= 50)])
    worker.postMessage(fall)
    await Promise.race([failed, until(() => states.at(-1).fallen)])
    worker.postMessage({ stand: true })
    await Promise.race([failed, until(() => !states.at(-1).fallen)])
    const from = states.at(-1).time
    await Promise.race([failed, until(() => states.at(-1).time >= from + 5)])
    return states.filter(state => state.time >= from)
  } finally { await worker.terminate() }
}

for (const [name, fall] of [['sideways', { tip: 1.5 }], ['forwards, from a lean too far for the motor', { lean: 0.7 }]]) {
  test(`a wheel that fell ${name} and is stood up stands still and balances`, { skip: !file && 'needs a controller file', timeout: 180_000 }, async () => {
    const after = await stoodUp(fall), last = after.at(-1)
    assert.ok(after.every(state => !state.fallen), 'it fell again')
    assert.equal(last.powered, true); assert.equal(last.driven, true); assert.equal(last.held, false)
    assert.ok(Math.abs(last.pitch) < 0.02 && Math.abs(last.roll) < 0.02, `pitch ${last.pitch}, roll ${last.roll}`)
    assert.ok(Math.abs(last.kmh ?? 0) < 0.5 && last.lean === 0, `speed ${last.kmh}, lean ${last.lean}`)
  })
}
