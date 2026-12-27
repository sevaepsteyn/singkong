// The page's worker after a fall: "Stand it up" must leave the wheel standing still, switched on and balancing, not
// falling again, with a rider and with none. Needs a controller file; takes about 30 s. Run: node --test sim/web/test/stand.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Worker } from 'node:worker_threads'
import { files, image } from '../../engine/test/versions.js'

const file = files.findLast(f => f.includes('_v255')) ?? files.at(-1)

// A ride in the worker that falls the given way, is stood up, and is watched for five seconds of the wheel's time
async function stoodUp(fall, rider) {
  const worker = new Worker(new URL('./host.js', import.meta.url)), states = []
  let check = null
  const until = met => new Promise(done => { check = () => { if (met()) { check = null; done() } }; check() })
  worker.on('message', data => { if (data.state) states.push(data.state); check?.() })
  const failed = new Promise((_, fail) => worker.on('error', fail))
  try {
    worker.postMessage({ on: true, firmware: new Uint8Array(image(file)), rider })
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

const RIDER = { mass: 80, height: 1.75 }, NOBODY = { mass: 0, height: 0 }
for (const [name, fall, rider] of [['sideways', { tip: 1.5 }, RIDER], ['forwards, from a lean too far for the motor', { lean: 0.7 }, RIDER], ['sideways with no rider', { tip: 1.5 }, NOBODY]]) {
  test(`a wheel that fell ${name} and is stood up stands still and balances`, { skip: !file && 'needs a controller file', timeout: 180_000 }, async () => {
    const after = await stoodUp(fall, rider), last = after.at(-1)
    assert.ok(after.every(state => !state.fallen), 'it fell again')
    assert.equal(last.powered, true); assert.equal(last.driven, true); assert.equal(last.held, false)
    assert.ok(Math.abs(last.pitch) < 0.02 && Math.abs(last.roll) < 0.02, `pitch ${last.pitch}, roll ${last.roll}`)
    assert.ok(Math.abs(last.kmh ?? 0) < 0.5 && last.lean === 0, `speed ${last.kmh}, lean ${last.lean}`)
    // the spring, 44.1 N/mm at the wheel, carries the 25 kg shell and the rider: 25 x 9.81 / 44.1 = 5.6 mm with nobody on it
    const sag = (25 + rider.mass) * 9.81 / 44.1 / 1000
    assert.ok(Math.abs(last.used - sag) < 0.001, `pushed in ${last.used} m, expected ${sag}`)
  })
}

test('"Stand it up" pressed while the wheel rides: nothing happens, no notice and no restart', { skip: !file && 'needs a controller file', timeout: 180_000 }, async () => {
  const worker = new Worker(new URL('./host.js', import.meta.url)), says = [], states = []
  try {
    await new Promise((done, fail) => {
      let asked = false
      worker.on('error', fail)
      worker.on('message', data => {
        if (data.say) says.push(data.say)
        if (!asked && /^Riding/.test(data.say)) { asked = true; worker.postMessage({ stand: true }) }
        // a second and a half of riding: time enough for a restart to show
        if (asked && data.state && states.push(data.state) >= 75) done()
      })
      worker.postMessage({ on: true, firmware: new Uint8Array(image(file)), rider: RIDER })
    })
    assert.match(says.at(-1), /^Riding/); assert.ok(!says.some(say => /Standing it up/.test(say)))
    assert.ok(states.every(s => s.powered && s.driven && !s.held && !s.fallen))
  } finally { await worker.terminate() }
})
