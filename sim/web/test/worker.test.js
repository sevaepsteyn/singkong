// The page's worker, run whole with KingSong's controller program: what it tells the Architecture panel is counted in a
// real ride. This is the check that the drawing can light for the reasons it gives: every signal the drawing names comes
// in a sample, the lines that carry something count up, and the phone's line, with nothing connected, hears nothing.
// A second ride has KingSong's display program on its own chip: its counts must come too, and the ride must be the
// controller's own. Needs the controller files, and the display files for the second; takes about 15 s and 30 s. Run: node --test sim/web/test/worker.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Worker } from 'node:worker_threads'
import { files, image } from '../../engine/test/versions.js'
import { files as displays, image as displayImage } from '../../engine/test/display-jobs.js'
import { SIGNALS } from '../architecture.js'
import { COUNTS, LEVELS } from '../counters.js'

const file = files.findLast(f => f.includes('_v255')) ?? files.at(-1)

test('a ride in the worker: samples come only when asked for, and show what the program really does', { skip: !file && 'needs a controller file', timeout: 400_000 }, async t => {
  const worker = new Worker(new URL('./host.js', import.meta.url)), got = { states: 0, quiet: 0, samples: [], made: null }
  t.after(() => worker.terminate())                  // also when it runs out of time: a worker left alone would ride on for ever
  // Wait until the messages so far satisfy a condition
  let check = null
  const until = met => new Promise(done => { check = () => { if (met()) { check = null; done() } }; check() })
  worker.on('message', data => { if (data.state) { got.states++; got.quiet++; got.last = got.state = data.state; got.ridden = data.state.time } if (data.activity) { got.samples.push(data.activity); got.quiet = 0 } if (data.made) got.made = data.made; check?.() })
  const failed = new Promise((_, fail) => worker.on('error', fail))
  try {
    worker.postMessage({ on: true, firmware: new Uint8Array(image(file)), rider: { mass: 80, height: 1.75 } })
    await Promise.race([failed, until(() => got.states >= 20)])
    assert.equal(got.samples.length, 0)                               // the panel is closed: nothing is sent for it
    // the suspension rests on KingSong's spring behind the linkage: the 80 kg rider and the 25 kg shell, 105 kg x 9.81 / 44.115 N/mm = 23.349 mm of the 88 mm
    assert.ok(Math.abs(got.state.used - 0.023349) < 1e-5, `${got.state.used}`); assert.ok(Math.abs(got.state.rise - (0.088 - 0.023349)) < 1e-5)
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

    // lean forward and, once it rolls, hold the lift switch: the Hall pins change, the pin is high, and the program rides on
    // (on a busy computer the worker hears of it some turns later: the 1.5 s are counted from when it has)
    worker.postMessage({ lean: 0.05 }); await Promise.race([failed, until(() => got.state.kmh > 3)]); worker.postMessage({ lifted: true })
    await Promise.race([failed, until(() => got.samples.at(-1).levels.lifted === 1)])
    const before = got.samples.length
    await Promise.race([failed, until(() => got.samples.length >= before + 15)])
    const now = got.samples.at(-1)
    assert.ok(now.counts.hallEdges > last.counts.hallEdges, 'no Hall change while rolling')
    assert.equal(now.counts.leanChanges, 1); assert.equal(now.levels.lifted, 1); assert.equal(now.levels.lean, 0.05)
    assert.ok(now.counts.motionChanges > last.counts.motionChanges)

    // the charger: refused while the wheel balances; parked, with the battery model set to half, 5 A go in, and the packs report the level
    assert.equal(now.levels.plugged, 0); assert.equal(now.levels.chargeAmps, 0); assert.ok(now.counts.chargeSamples > 0)
    // first the switch is let go, and the rider brings the wheel to a standstill
    worker.postMessage({ lifted: false, lean: 0, stopping: true })
    await Promise.race([failed, until(() => Math.abs(got.last.kmh) < 0.1)]); worker.postMessage({ stopping: false })
    await Promise.race([failed, until(() => got.samples.at(-1).levels.driven === 1 && got.samples.at(-1).levels.lifted === 0)])
    const sofar = got.samples.length
    // (the level the display is told followed the packs 9 to 25 s later in two runs of 2.55, so the wait is long)
    worker.postMessage({ charger: 'stock' }); await Promise.race([failed, until(() => got.samples.length >= sofar + 5)])
    assert.equal(got.samples.at(-1).levels.plugged, 0)
    worker.postMessage({ lifted: true }); await Promise.race([failed, until(() => got.last.parked)]); worker.postMessage({ lifted: false })
    worker.postMessage({ level: 0.5 }); worker.postMessage({ charger: 'stock' })
    await Promise.race([failed, until(() => got.samples.length >= sofar + 15 && Math.max(...got.last.shown.battery) < 100 || got.samples.length >= sofar + 400)])
    const charging = got.samples.at(-1)
    assert.deepEqual([charging.levels.plugged, charging.levels.chargeStopped], [1, 0])
    assert.ok(Math.abs(charging.levels.chargeAmps - 5) < 1e-9, `${charging.levels.chargeAmps}`)
    assert.ok(got.last.plugged && got.last.level > 0.5 && got.last.level < 0.502, `${got.last.level}`)
    assert.equal(got.last.shown.charging, true); assert.deepEqual(got.last.shown.battery, [50, 50])
    assert.deepEqual([charging.levels.driven, got.last.fallen], [0, false])
    // out again and stood up, the rider is back
    worker.postMessage({ charger: null }); worker.postMessage({ upright: true }); await Promise.race([failed, until(() => got.last.aboard && got.last.driven)])

    // The panel is closed. The worker hears of it between two of its turns, and on a busy computer that can be several
    // turns later, so a sample or two may still come: wait for six states in a row with no sample among them (while
    // watched there is one in every five), and from then on none may come
    worker.postMessage({ watch: false })
    const asked = got.states
    await Promise.race([failed, until(() => got.quiet >= 6 || got.states >= asked + 250)])
    assert.ok(got.quiet >= 6, 'samples went on after the panel was closed')
    const count = got.samples.length, states = got.states
    await Promise.race([failed, until(() => got.states >= states + 15)])
    assert.equal(got.samples.length, count, 'a sample came after the panel was closed')

    // a softer spring and some preload, sent as the page's sliders send them: 550 lb/in is 96.320 N/mm, 32.351 N/mm at the
    // wheel; 4 mm of preload push 96.320 x 4 x 51 / 88 = 223.29 N; so it sinks (1030.05 - 223.29) / 32.351 = 24.94 mm
    worker.postMessage({ spring: { rate: 550 * 175.1268 } }); worker.postMessage({ spring: { preload: 0.004 } })
    const then = got.states; await Promise.race([failed, until(() => got.states >= then + 150)])
    assert.ok(Math.abs(got.state.used - 0.024938) < 2e-4, `${got.state.used}`)
  } finally { await worker.terminate() }
})

test('a ride with KingSong\'s display program: its chip\'s counts come, the wire and the messages are counted as before', { skip: (!file || !displays.length) && 'needs a controller file and a display file', timeout: 300_000 }, async t => {
  const worker = new Worker(new URL('./host.js', import.meta.url)), got = { states: [], samples: [], made: null }
  t.after(() => worker.terminate())                  // also when it runs out of time: a worker left alone would ride on for ever
  let check = null
  const until = met => new Promise(done => { check = () => { if (met()) { check = null; done() } }; check() })
  worker.on('message', data => { if (data.state) got.states.push(data.state); if (data.activity) got.samples.push(data.activity); if (data.made) got.made = data.made; check?.() })
  const failed = new Promise((_, fail) => worker.on('error', fail))
  try {
    worker.postMessage({ on: true, firmware: new Uint8Array(image(file)), rider: { mass: 80, height: 1.75 }, parts: { displayFile: new Uint8Array(displayImage(displays.at(-1))) } })
    worker.postMessage({ watch: true })
    await Promise.race([failed, until(() => got.samples.length >= 22)])
    assert.deepEqual(got.made, { pack: 'KSS16+A-3062-2.19', display: null })        // no display model answers in this ride
    const first = got.samples[1], last = got.samples[21], seconds = last.time - first.time, rate = name => (last.counts[name] - first.counts[name]) / seconds
    assert.ok(Math.abs(seconds - 2) < 1e-6, `${seconds}`)
    assert.deepEqual(Object.keys(last.counts).sort(), [...COUNTS].sort()); assert.deepEqual(Object.keys(last.levels).sort(), [...LEVELS].sort())
    // the controller's side is as in the ride with our model
    assert.equal(last.counts.steps - first.counts.steps, 72_000_000)
    assert.ok(Math.abs(rate('displayBytes') - 1050) < 25, `${rate('displayBytes')}`)
    assert.ok(Math.abs(rate('displayMessages') - 5) <= 1, `${rate('displayMessages')}`)
    assert.equal(last.last.display, '01'); assert.equal(last.levels.driven, 1)
    // the display's chip (1.13): 64 MHz at 2 cycles an instruction; timer 6 every 32,002 cycles and timer 2 every 6,402;
    // a round of 2,121 periods of 89 counts to each of the four strips; a microphone reading every 1,512 cycles
    assert.equal(last.counts.displaySteps - first.counts.displaySteps, 64_000_000)
    assert.ok(Math.abs(rate('displayBeatInterrupts') - 64e6 / 32_002) < 2, `${rate('displayBeatInterrupts')}`)
    assert.ok(Math.abs(rate('displaySoundInterrupts') - 64e6 / 6_402) < 5, `${rate('displaySoundInterrupts')}`)
    assert.ok(Math.abs(rate('stripRounds') - 4 * 64e6 / (89 * 2121)) < 4, `${rate('stripRounds')}`)
    assert.ok(Math.abs(rate('micSamples') - 64e6 / 1512) < 20, `${rate('micSamples')}`)
    assert.ok(rate('screenEdges') > 1000 && rate('displayTransferInterrupts') > 100, `${rate('screenEdges')}, ${rate('displayTransferInterrupts')}`)
    assert.equal(last.levels.supply, 1)
    // the page is given the picture the LED drivers hold, and the controller's message in words from the model that listens
    const state = got.states.at(-1)
    assert.equal(state.real.supply, true); assert.equal(state.real.rows.length, 16); assert.ok(state.real.rows.some(row => row))
    assert.equal(state.real.strips.length, 4); assert.equal(state.shown.screen !== undefined, true)
  } finally { await worker.terminate() }
})
