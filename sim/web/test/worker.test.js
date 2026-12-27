// The page's worker, run whole with KingSong's controller program: what it tells the Architecture panel is counted in a
// real ride. This is the check that the drawing can light for the reasons it gives: every signal the drawing names comes
// in a sample, the lines that carry something count up, and the phone's line, with nothing connected, hears nothing.
// Needs the controller files; takes about 15 s. Run: node --test sim/web/test/worker.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Worker } from 'node:worker_threads'
import { files, image } from '../../engine/test/versions.js'
import { SIGNALS } from '../architecture.js'
import { COUNTS, LEVELS } from '../counters.js'

const file = files.findLast(f => f.includes('_v255')) ?? files.at(-1)

test('a ride in the worker: samples come only when asked for, and show what the program really does', { skip: !file && 'needs a controller file', timeout: 120_000 }, async () => {
  const worker = new Worker(new URL('./host.js', import.meta.url)), got = { states: 0, samples: [], made: null }
  // Wait until the messages so far satisfy a condition
  let check = null
  const until = met => new Promise(done => { check = () => { if (met()) { check = null; done() } }; check() })
  worker.on('message', data => { if (data.state) got.states++; if (data.activity) got.samples.push(data.activity); if (data.made) got.made = data.made; check?.() })
  const failed = new Promise((_, fail) => worker.on('error', fail))
  try {
    worker.postMessage({ firmware: new Uint8Array(image(file)), rider: { mass: 80, height: 1.75 } })
    await Promise.race([failed, until(() => got.states >= 20)])
    assert.equal(got.samples.length, 0)                               // the panel is closed: nothing is sent for it
    assert.deepEqual(got.made, { pack: 'KSS16+A-3062-2.19', display: [1, 13] })

    worker.postMessage({ watch: true })
    await Promise.race([failed, until(() => got.samples.length >= 22)])
    const first = got.samples[1], last = got.samples[21], seconds = last.time - first.time, rate = name => (last.counts[name] - first.counts[name]) / seconds
    assert.ok(Math.abs(seconds - 2) < 1e-6, `${seconds}`)             // a sample every 0.1 s of the wheel's time
    assert.deepEqual(Object.keys(last.counts).sort(), [...COUNTS].sort()); assert.deepEqual(Object.keys(last.levels).sort(), [...LEVELS].sort())
    for (const name of Object.keys(SIGNALS)) assert.ok(name in last.counts || name in last.levels, name)

    // standing still, switched on and balancing (2.55)
    assert.equal(last.counts.steps - first.counts.steps, 72_000_000)  // 72 MHz at 2 cycles an instruction, for 2 s
    assert.ok(Math.abs(rate('timer1Interrupts') - 16_000) < 20, `${rate('timer1Interrupts')}`)
    assert.ok(Math.abs(rate('beatInterrupts') - 2_000) < 5, `${rate('beatInterrupts')}`)
    assert.ok(Math.abs(rate('phaseSamples') - 32_000) < 40, `${rate('phaseSamples')}`)      // two phase currents in every PWM period
    assert.ok(Math.abs(rate('batterySamples') - 10_582) < 20, `${rate('batterySamples')}`)  // two of the nine inputs that converter 1 goes round
    assert.ok(Math.abs(rate('spareSamples') - 256_000) < 400, `${rate('spareSamples')}`)    // 16 in every PWM period, on converter 2
    assert.ok(Math.abs(rate('displayBytes') - 1050) < 25, `${rate('displayBytes')}`)        // 21 bytes every 20 ms
    assert.ok(Math.abs(rate('displayMessages') - 5) <= 1, `${rate('displayMessages')}`)
    for (const name of ['serial3Out', 'serial3In', 'serial4Out', 'serial4In', 'pack3Requests', 'pack4Requests', 'imuBytes', 'batterySamples', 'lightSamples', 'fixedSamples', 'converterInterrupts', 'watchdogServed', 'serial1Out'])
      assert.ok(last.counts[name] > 0, `${name} never counted`)
    assert.equal(last.counts.serial1In, 0)                            // nothing is connected to the phone's line
    assert.equal(last.levels.driven, 1); assert.equal(last.levels.powered, 1); assert.equal(last.levels.button, 0); assert.equal(last.levels.lifted, 0)
    assert.ok(last.levels.volts > 80 && last.levels.volts < 85, `${last.levels.volts}`)
    assert.ok(['42', '44', 'C1', 'C2'].includes(last.last.pack3), last.last.pack3); assert.equal(last.last.display, '01')
    assert.equal(rate('hallEdges'), 0); assert.equal(last.counts.leanChanges, 0)

    // lean forward and lift the switch: the wheel rolls, the Hall pins change, the pin is high
    const before = got.samples.length
    worker.postMessage({ lean: 0.05 }); worker.postMessage({ lifted: true })
    await Promise.race([failed, until(() => got.samples.length >= before + 15)])
    const now = got.samples.at(-1)
    assert.ok(now.counts.hallEdges > last.counts.hallEdges, 'no Hall change while rolling')
    assert.equal(now.counts.leanChanges, 1); assert.equal(now.levels.lifted, 1); assert.equal(now.levels.lean, 0.05)
    assert.ok(now.counts.motionChanges > last.counts.motionChanges)

    worker.postMessage({ watch: false })
    await Promise.race([failed, until(() => got.states > 0)]); const count = got.samples.length, states = got.states
    await Promise.race([failed, until(() => got.states >= states + 15)])
    assert.ok(got.samples.length <= count + 1, 'samples went on after the panel was closed')
  } finally { await worker.terminate() }
})
