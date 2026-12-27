// The worker with the App settings panel in use: commands go in, answers come back, and the level calibration goes the whole
// way: the program restarts, switches off, calibrates at the next press, switches off, and rides at the press after that.
// Needs the controller files; takes about 10 s on a quiet computer. Run: node --test sim/web/test/worker-phone.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Worker } from 'node:worker_threads'
import { files, image } from '../../engine/test/versions.js'
import { action, opening, setting, take } from '../settings.js'

const file = files.find(f => f.includes('_v255'))

test('settings and the level calibration through the worker', { skip: !file && 'needs the controller files', timeout: 480_000 }, async t => {
  const worker = new Worker(new URL('./host.js', import.meta.url), { workerData: { hurry: 50 } }), known = {}; let state = null, check = null, line = null
  t.after(() => worker.terminate())                  // also when it runs out of time: a worker left alone would ride on for ever
  const until = met => new Promise(done => { check = () => { if (met()) { check = null; done() } }; check() })
  worker.on('message', data => { if (data.state) state = data.state; if (data.line) line = data.line; for (const m of data.heard ?? []) Object.assign(known, take(m)); check?.() })
  const failed = new Promise((_, fail) => worker.on('error', fail)), wait = met => Promise.race([failed, until(met)])
  // Hold the power button until the wheel has been on for a second. The worker can be ahead of this thread, so go by what it reports
  // and not by when the press was sent. A longer hold is fine too, but while calibrating the program lets go of its power pin 2 s
  // into the press and takes it back when the button comes up: so look again only after that. Returns when it came on
  const press = async () => {
    worker.postMessage({ button: true }); await wait(() => state.powered); const on = state.time
    await wait(() => state.time > on + 1); worker.postMessage({ button: false }); await wait(() => state.time > on + 4); return on
  }
  worker.postMessage({ firmware: new Uint8Array(image(file)), rider: { mass: 80, height: 1.75 } })
  worker.postMessage({ phone: opening() })
  await wait(() => known.pitch === 0 && known.headlight !== undefined && known.idle === 10); assert.equal(line, 'ours')
  worker.postMessage({ phone: [...setting('idle').write(30, known), setting('idle').read] }); await wait(() => known.idle === 30)      // not the pedal angle: the wheel would roll away, and calibrates only below 1 km/h
  assert.equal(state.powered, true)

  let from = state.time; await wait(() => state.time > from + 0.5)     // the program saves a change to flash a moment later
  worker.postMessage({ phone: [action('calibrate').bytes] })
  await wait(() => !state.powered); from = state.time
  await wait(() => state.time > from + 3); assert.equal(state.powered, false); assert.equal(state.held, true); assert.equal(state.fallen, false)
  from = await press()
  await wait(() => !state.powered); assert.ok(state.time - from > 6 && state.time - from < 11, `on for ${state.time - from} s to calibrate`)
  await press(); assert.equal(state.powered, true); assert.equal(state.driven, true)
  delete known.idle; worker.postMessage({ phone: [setting('idle').read] }); await wait(() => known.idle !== undefined); assert.equal(known.idle, 30)
})
