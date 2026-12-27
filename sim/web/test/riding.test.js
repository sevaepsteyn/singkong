// What a rider at the keyboard can count on, ridden through the page's worker with KingSong's program and a heavy rider,
// 88.5 kg and 1.854 m, the hardest to carry that was tried; that one only with the KS_VERSIONS setting, and otherwise the newest with the page's default rider:
// upright means that the wheel gains no more speed, and comes to rest; tilt-back at speed slows the ride and does not throw
// it into reverse; and one can ride, stop, park with the lift switch, stand the wheel up and ride again.
// Needs a controller file. Run: node --test sim/web/test/riding.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Worker } from 'node:worker_threads'
import { files, image, pick } from '../../engine/test/versions.js'
import { RIDERS } from '../../engine/rider.js'
import { leaned } from '../keys.js'

const DEGREES = 180 / Math.PI, STILL = { ahead: 0, side: 0, upright: false }
// The newest, the one before it, and two of those that swung their pedals under the stiff rider
// Of these the newest only, unless the KS_VERSIONS setting says otherwise (pick() in versions.js)
const tried = pick(['_v237', '_v250', '_v254', '_v255'].map(v => files.find(f => f.includes(v))).filter(Boolean))

// A ride for `body` to steer with the page's own keys: hold({ ahead: 1 }, seconds), then the lean stays, as on the page;
// each returns the states of that time. send(message) for the buttons, until(what holds) to wait
async function ride(file, rider, body) {
  const worker = new Worker(new URL('./host.js', import.meta.url), { workerData: { hurry: 50 } }), states = []
  let at = { lean: 0, tip: 0 }, keys = STILL, check = null, fail
  const failed = new Promise((_, no) => { fail = no; worker.on('error', no) }); failed.catch(() => {})
  const last = () => states.at(-1), send = message => worker.postMessage(message)
  worker.on('message', data => {
    if (!data.state) return
    states.push(data.state)
    const to = data.state.aboard ? leaned(at, keys, 0.02) : { lean: 0, tip: 0 }
    if (to.lean !== at.lean || to.tip !== at.tip) send({ lean: to.lean / DEGREES, tip: to.tip / DEGREES })
    at = to; check?.()
  })
  const until = (met, within = 20) => { const end = (last()?.time ?? 0) + within
    return Promise.race([failed, new Promise(done => { check = () => { if (last() && met(last())) { check = null; done(last()) } else if (last()?.time > end) fail(new Error(`did not happen within ${within} s: ${met}; ${last().kmh} km/h, pitch ${last().pitch * DEGREES}`)) }; check() })]) }
  const pass = async seconds => { const from = states.length, to = last().time + seconds; await until(s => s.time >= to, seconds + 1); return states.slice(from) }
  const hold = async (held, seconds) => { keys = { ...STILL, ...held }; const seen = await pass(seconds); keys = STILL; return seen }
  try {
    send({ on: true, firmware: new Uint8Array(image(file)), rider })
    await until(s => s.driven); await pass(1)
    await body({ send, until, pass, hold, last, states })
  } finally { await worker.terminate() }
}
const tilt = seen => Math.max(...seen.map(s => Math.abs(s.pitch))) * DEGREES

const HEAVY = { mass: 88.5, height: 1.854 }
// one version chosen: only the page's default rider; with KS_VERSIONS each version carries the heavy one as well as the newest the default
const rides = [...(process.env.KS_VERSIONS ? tried.map(f => [f, HEAVY]) : []), ...tried.slice(-1).map(f => [f, RIDERS[0]])]
for (const [file, rider] of rides) {
  const name = `${file.match(/v(\d)(\d+)/).slice(1).join('.')}, ${rider.mass} kg`, more = { timeout: 120_000 }

  test(`${name}: two taps forward speed it up evenly; upright, it gains no more speed; braked and upright, it comes to rest`, more, () => ride(file, rider, async ({ until, pass, hold, last }) => {
    await hold({ ahead: 1 }, 0.12); await pass(0.2); await hold({ ahead: 1 }, 0.12)
    const speeds = []; for (let i = 0; i < 6; i++) { await pass(1); speeds.push(last().kmh) }
    // the lean is 2.88 degrees: g m l sin(lean) over (torque arm and moving mass) gives each second about the same gain
    const gains = speeds.slice(1).map((v, i) => v - speeds[i])
    assert.ok(gains.every(g => g > 0.5) && Math.max(...gains) < 1.4 * Math.min(...gains), `gains ${gains.map(g => g.toFixed(2))} km/h a second`)
    await hold({ upright: true }, 0.4)
    await pass(0.6); const from = last().kmh
    const after = await pass(4)
    assert.ok(after.every(s => s.kmh < from + 0.1), `from ${from} up to ${Math.max(...after.map(s => s.kmh))} km/h`)
    assert.ok(last().kmh < from - 0.2, `${from} to ${last().kmh} km/h`)
    // from here it only rolls out: that takes about 0.1 km/h off each second at 6 km/h, seen with 2.55. A short brake, then upright again
    await hold({ ahead: -1 }, 0.3); await until(s => s.kmh < 4); await hold({ upright: true }, 0.4)
    await until(s => Math.abs(s.kmh) < 0.3, 15); const rest = await pass(5)
    assert.ok(rest.every(s => Math.abs(s.kmh) < 0.3), 'it stays'); assert.ok(tilt(rest) < 1, `tilted ${tilt(rest)}`)
  }))

  test(`${name}: tilt-back slows a rider who goes on leaning, and upright again the ride slows on and never goes into reverse`, more, () => ride(file, rider, async ({ send, until, pass, hold, last, states }) => {
    // a new wheel's limit is 20 km/h and the pedals come back from 24 (docs/controller/tilt-back.md)
    await hold({ ahead: 1 }, 0.45); send({ pushing: true }); await until(s => s.pitch * DEGREES < -5, 40)       // as with the key held
    assert.ok(last().kmh > 24, `${last().kmh} km/h`)
    await until(s => s.pitch * DEGREES < -13, 20); const top = Math.max(...states.map(s => s.kmh))
    await until(s => s.kmh < top - 4, 15)                       // it slows though the rider asks for the same lean
    const leaning = last().kmh; send({ pushing: false })
    await hold({ upright: true }, 0.4); const after = await pass(25)
    assert.ok(after.every(s => !s.fallen && s.kmh > -0.5), `down to ${Math.min(...after.map(s => s.kmh))} km/h`)
    assert.ok(last().kmh < leaning - 5, `${leaning} to ${last().kmh} km/h`)
    assert.ok(states.every(s => s.driven))
  }))

  test(`${name}: one press and no other key: the ride settles near where tilt-back starts, and does not go up and down`, more, () => ride(file, rider, async ({ pass, hold, states }) => {
    await hold({ ahead: 1 }, 0.35); await pass(55); const seen = await pass(20), speeds = seen.map(s => s.kmh)
    // the first time it goes over: 27 to 29 km/h with 2.54 and 2.55, 29 and 31 with 2.50 and 2.37, whose pedals swing
    assert.ok(Math.max(...states.map(s => s.kmh)) < 32, `up to ${Math.max(...states.map(s => s.kmh))}`)
    assert.ok(Math.min(...speeds) > 22 && Math.max(...speeds) - Math.min(...speeds) < 3, `${Math.min(...speeds)} to ${Math.max(...speeds)} km/h`)
    assert.ok(tilt(seen) < 6, `pedals ${tilt(seen)}`)
  }))

  test(`${name}: ride, then hold Space: it stops in a few seconds, never rolls back, and can be parked or switched off at once`, more, () => ride(file, rider, async ({ send, until, pass, hold, last, states }) => {
    await hold({ ahead: 1 }, 0.4); await until(s => s.kmh > 14)
    send({ stopping: true }); const seen = await hold({ upright: true }, 10); send({ stopping: false })
    assert.ok(Math.abs(last().kmh) < 0.2, `${last().kmh} km/h`); assert.ok(seen.every(s => s.kmh > -0.5))
    send({ button: true }); await pass(3); send({ button: false }); await until(s => s.parked, 3); await until(s => !s.powered, 5)
    assert.ok(states.every(s => !s.fallen)); assert.equal(last().aboard, false)
  }))

  test(`${name}: ride, brake, stand still, park, stand it up, ride again`, more, () => ride(file, rider, async ({ send, until, pass, hold, last, states }) => {
    for (const round of [1, 2]) {
      await hold({ ahead: 1 }, 0.4); await until(s => s.kmh > 12)
      await hold({ ahead: -1 }, 0.8); await until(s => s.kmh < 3, 15)
      await hold({ upright: true }, 0.4); await until(s => Math.abs(s.kmh) < 0.2, 10); await pass(2)
      assert.ok(Math.abs(last().kmh) < 0.2, `round ${round}: ${last().kmh} km/h`)
      send({ lifted: true }); await until(s => s.parked, 3); assert.equal(last().aboard, false)
      send({ lifted: false }); await pass(1); send({ upright: true })
      await until(s => s.aboard && s.driven, 8); await pass(1)
    }
    assert.ok(states.every(s => !s.fallen))
  }))
}
