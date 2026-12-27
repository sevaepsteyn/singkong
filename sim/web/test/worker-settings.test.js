// The worker with the Wheel settings panel in use: commands go in, what the wheel then holds comes back, and the level calibration goes the whole
// way: the program restarts, switches off, calibrates at the next press, switches off, and rides at the press after that.
// Needs the controller files; takes about 10 s on a quiet computer. Run: node --test sim/web/test/worker-settings.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Worker } from 'node:worker_threads'
import { files, image } from '../../engine/test/versions.js'
import { action, setting } from '../settings.js'

const file = files.find(f => f.includes('_v255'))

test('settings and the level calibration through the worker', { skip: !file && 'needs the controller files', timeout: 90_000 }, async t => {
  const worker = new Worker(new URL('./host.js', import.meta.url), { workerData: { hurry: 50 } }), told = []; let state = null, check = null, known = {}
  t.after(() => worker.terminate())                  // also when it runs out of time: a worker left alone would ride on for ever
  const until = met => new Promise(done => { check = () => { if (met()) { check = null; done() } }; check() })
  worker.on('message', data => { if (data.state) state = data.state; if (data.settings !== undefined) { known = data.settings ?? {}; told.push(data.version) } check?.() })
  const failed = new Promise((_, fail) => worker.on('error', fail)), wait = met => Promise.race([failed, until(met)])
  // Hold the power button until the wheel has been on for a second. The worker can be ahead of this thread, so go by what it reports
  // and not by when the press was sent. A longer hold is fine too, but while calibrating the program lets go of its power pin 2 s
  // into the press and takes it back when the button comes up: so look again only after that. Returns when it came on
  const press = async () => {
    worker.postMessage({ button: true }); await wait(() => state.powered); const on = state.time
    await wait(() => state.time > on + 1); worker.postMessage({ button: false }); await wait(() => state.time > on + 4); return on
  }
  worker.postMessage({ on: true, firmware: new Uint8Array(image(file)), rider: { mass: 80, height: 1.75 } })
  await wait(() => state?.time > 5); assert.deepEqual(told, [], 'nothing is read while the panel is closed')
  worker.postMessage({ settings: true })
  await wait(() => known.pitch === 0); assert.deepEqual([known.headlight !== undefined, known.idle, told], [true, 10, ['2.55']])
  worker.postMessage({ commands: setting('idle').write(30, known) }); await wait(() => known.idle === 30)      // not the pedal angle: the wheel would roll away, and calibrates only below 1 km/h
  assert.equal(state.powered, true)

  let from = state.time; await wait(() => state.time > from + 0.5)     // the program saves a change to flash a moment later
  worker.postMessage({ commands: [action('calibrate').bytes] })
  await wait(() => !state.powered); from = state.time
  await wait(() => state.time > from + 3); assert.deepEqual([known.idle, known.headlight], [30, undefined], 'off: what flash kept')
  assert.equal(state.powered, false); assert.equal(state.held, true); assert.equal(state.fallen, false)
  let tilted = 0; worker.on('message', data => { if (data.state) tilted = Math.max(tilted, Math.abs(data.state.pitch)) })
  from = await press()
  await wait(() => !state.powered); assert.ok(tilted < 0.01, `upright all through the calibration, not on its stand: ${tilted}`); assert.ok(state.time - from > 6 && state.time - from < 11, `on for ${state.time - from} s to calibrate`)
  await press(); await wait(() => !state.held); assert.equal(state.aboard, true); assert.equal(state.powered, true); assert.equal(state.driven, true)
  await wait(() => known.headlight !== undefined); assert.equal(known.idle, 30)
  worker.postMessage({ settings: false }); from = state.time; await wait(() => state.time > from + 0.5); const count = told.length
  worker.postMessage({ commands: setting('idle').write(20, known) }); from = state.time; await wait(() => state.time > from + 1); assert.equal(told.length, count, 'closed: no more is read')
})

test('parked and never switched on in this ride, the panel gets what the made chip has in flash; switched on, it takes a change', { skip: !file && 'needs the controller files', timeout: 90_000 }, async t => {
  const worker = new Worker(new URL('./host.js', import.meta.url), { workerData: { hurry: 50 } }); let state = null, known, version, check = null
  t.after(() => worker.terminate())
  worker.on('message', data => { if (data.state) state = data.state; if (data.settings !== undefined) { known = data.settings; version = data.version } check?.() })
  const failed = new Promise((_, fail) => worker.on('error', fail)), wait = met => Promise.race([failed, new Promise(done => { check = () => { if (met()) { check = null; done() } }; check() })])
  worker.postMessage({ firmware: new Uint8Array(image(file)), rider: { mass: 80, height: 1.75 } }); worker.postMessage({ settings: true })
  await wait(() => state?.time > 2)
  // the figures after a reset are docs/controller/reference.md's: a limit of 20 km/h, alarms at 18, 19 and 20
  assert.deepEqual([state.powered, version, known?.limit, known?.alarm1, known?.alarm2, known?.alarm3, known?.headlight], [false, '2.55', 20, 18, 19, 20, undefined])
  worker.postMessage({ button: true }); await wait(() => state.powered); const on = state.time
  await wait(() => state.time > on + 1); worker.postMessage({ button: false }); await wait(() => state.time > on + 3 && known?.headlight !== undefined)
  worker.postMessage({ commands: setting('idle').write(30, known) }); await wait(() => known?.idle === 30)
})

test('the counts for the drawing: the settings are looked at in flash while the wheel is off and in RAM while it is on, and a set odometer is counted once', { skip: !file && 'needs the controller files', timeout: 90_000 }, async t => {
  const worker = new Worker(new URL('./host.js', import.meta.url), { workerData: { hurry: 50 } }); let state = null, counts = null, wound = null, check = null
  t.after(() => worker.terminate())
  worker.on('message', data => { if (data.state) state = data.state; if (data.activity) counts = data.activity.counts; if (data.wound) wound = data.wound; check?.() })
  const failed = new Promise((_, fail) => worker.on('error', fail)), wait = met => Promise.race([failed, new Promise(done => { check = () => { if (met()) { check = null; done() } }; check() })])
  worker.postMessage({ firmware: new Uint8Array(image(file)), rider: { mass: 80, height: 1.75 } }); worker.postMessage({ watch: true })
  await wait(() => counts && state?.time > 1); assert.deepEqual([counts.settingsRead, counts.settingsFlashRead], [0, 0], 'the panel is closed')
  worker.postMessage({ settings: true }); await wait(() => counts.settingsFlashRead > 5); assert.deepEqual([counts.settingsRead, counts.odometerSet], [0, 0])
  worker.postMessage({ odometer: 5_100 }); await wait(() => wound); await wait(() => counts.odometerSet > 0); assert.deepEqual([wound.done, counts.odometerSet], [true, 1])
  worker.postMessage({ odometer: -1 }); wound = null; await wait(() => wound); const at = state.time; await wait(() => state.time > at + 0.5); assert.deepEqual([wound.done, counts.odometerSet], [false, 1], 'refused: nothing was written')
  worker.postMessage({ button: true }); await wait(() => state.powered && counts.settingsRead > 0); const flash = counts.settingsFlashRead, ram = counts.settingsRead
  await wait(() => counts.settingsRead > ram + 5); assert.equal(counts.settingsFlashRead, flash, 'on: only RAM')
})
