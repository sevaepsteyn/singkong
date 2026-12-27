// The wheel on its stand, where a ride starts, with KingSong's program deciding: the lift switch at a standstill makes it stop the motor, the
// rider is off, the wheel tips back and rests; let go and brought upright, it balances again with no restart; and on a
// rolling wheel the switch does nothing. Needs a controller file. Run: node --test sim/web/test/park.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Worker } from 'node:worker_threads'
import { files, image } from '../../engine/test/versions.js'

const file = files.findLast(f => f.includes('_v255')) ?? files.at(-1), more = { skip: !file && 'needs a controller file', timeout: 240_000 }
const RIDER = { mass: 80, height: 1.75 }, NOBODY = { mass: 0, height: 0 }, DEGREES = 180 / Math.PI

// A ride in the worker, for `body` to steer: send(message), until(what holds for the latest state), pass(seconds). Its
// clock runs fast, so a ride is as quick as the computer; every state and every word to the page are kept
async function ride(rider, body, on = true) {
  const worker = new Worker(new URL('./host.js', import.meta.url), { workerData: { hurry: 50 } }), states = [], says = []
  let check = null, fail
  const failed = new Promise((_, no) => { fail = no; worker.on('error', no) }); failed.catch(() => {})
  worker.on('message', data => { if (data.say) says.push(data.say); if (data.state) states.push(data.state); check?.() })
  const last = () => states.at(-1), send = message => worker.postMessage(message)
  // wait for it, for at most this many seconds of the wheel's time
  const until = (met, within = 20) => { const end = (last()?.time ?? 0) + within
    return Promise.race([failed, new Promise(done => { check = () => { if (last() && met(last())) { check = null; done(last()) } else if (last()?.time > end) fail(new Error(`did not happen within ${within} s: ${met}`)) }; check() })]) }
  const pass = seconds => { const to = last().time + seconds; return until(s => s.time >= to, seconds + 1) }
  try {
    send({ on, firmware: new Uint8Array(image(file)), rider })
    if (on) { await until(s => s.driven); await pass(1) } else await until(() => true)
    await body({ send, until, pass, last, states, says })
  } finally { await worker.terminate() }
}

test('the lift switch at a standstill: the motor stops, the rider is off, it rests 45 degrees back; upright again it balances', more, () => ride(RIDER, async ({ send, until, pass, last, states, says }) => {
  assert.equal(last().aboard, true)
  const pressed = last().time; send({ lifted: true })
  // 41 counts of a task that runs 100 times a second (0800b57c): 0.41 s; the page looks every 0.02 s, and the message takes a few of those
  const off = await until(s => !s.driven, 2); assert.ok(off.time - pressed > 0.4 && off.time - pressed < 0.8, `off after ${off.time - pressed} s`)
  assert.equal(off.aboard, false)
  await until(s => s.parked, 2); await pass(3)
  assert.ok(Math.abs(last().pitch * DEGREES + 45) < 1e-6, `pitch ${last().pitch * DEGREES}`); assert.equal(last().kmh, 0)
  assert.ok(Math.abs(last().used - 25 * 9.81 / 44.1 / 1000) < 0.001, `only the 25 kg shell on the spring: ${last().used}`)
  assert.equal(last().shown.stop, true, 'the display is told of stop mode')
  assert.match(says.at(-1), /stand/)
  // the switch let go on the stand: too far from level to start
  send({ lifted: false }); await pass(3)
  assert.deepEqual([last().driven, last().parked, last().powered], [false, true, true])
  const told = says.length; send({ upright: true })
  await until(s => s.driven, 5); await until(s => s.aboard, 5); await pass(5)
  assert.deepEqual([last().aboard, last().parked, last().held, last().driven], [true, false, false, true])
  assert.ok(Math.abs(last().pitch) < 0.02 && Math.abs(last().kmh) < 0.5, `pitch ${last().pitch}, ${last().kmh} km/h`)
  assert.ok(states.every(s => !s.fallen)); assert.ok(states.every(s => s.powered), 'never switched off')
  assert.ok(!says.slice(told).some(s => /switching on/i.test(s)), 'no restart')
  const up = states.filter(s => s.aboard && s.time > pressed + 4)
  assert.ok(up.every(s => Math.abs(s.pitch) < 5 / DEGREES), `with the rider back it never tilts 5 degrees: ${Math.max(...up.map(s => Math.abs(s.pitch))) * DEGREES}`)
}))

test('pressed while rolling, the program keeps driving and the rider stays on', more, () => ride(RIDER, async ({ send, until, pass, last, states }) => {
  send({ lean: 0.03 }); await until(s => s.kmh > 5)
  send({ lifted: true }); await pass(1.5)
  assert.deepEqual([last().driven, last().aboard, last().parked], [true, true, false])
  send({ lifted: false, lean: 0 }); await pass(0.1)
  assert.ok(states.every(s => !s.fallen))
}))

test('nobody on it and switched off: it goes onto its stand; "Stand it up" brings it upright, where a hand holds it', more, () => ride(NOBODY, async ({ send, until, pass, last }) => {
  assert.equal(last().aboard, false)
  send({ button: true }); await pass(3); send({ button: false }); await until(s => !s.powered)          // it goes off when the button is let go
  await until(s => s.parked, 3); assert.equal(last().fallen, false)
  send({ stand: true }); await until(s => s.pitch === 0, 3); await pass(2)
  assert.deepEqual([last().held, last().powered, last().pitch], [true, false, 0])
  send({ button: true }); await pass(1.6); send({ button: false }); await until(s => s.driven, 6); await pass(3)
  assert.deepEqual([last().held, last().driven, last().fallen, last().parked], [false, true, false, false])
}))

test('a ride starts on the stand, switched off, with nobody on it; the power button and Space start it, in either order', more, async () => {
  for (const first of ['power', 'space']) await ride(RIDER, async ({ send, until, pass, last, states, says }) => {
    await pass(3)
    assert.ok(states.every(s => s.parked && !s.powered && !s.driven && !s.aboard && !s.fallen && s.shown === null && s.beeps === 0))
    assert.ok(Math.abs(last().pitch * DEGREES + 45) < 1e-6); assert.match(says.at(-1), /The wheel is off.*Hold P/)
    assert.ok(Math.abs(last().used - 25 * 9.81 / 44.1 / 1000) < 0.001, `the shell alone on the spring: ${last().used}`)
    const press = async () => { send({ button: true }); await pass(2); send({ button: false }); await until(s => s.powered, 2); await pass(2) }
    const raise = async () => { send({ upright: true }); await until(s => s.pitch === 0 && !s.parked, 3) }
    if (first === 'power') { await press(); assert.deepEqual([last().parked, last().driven], [true, false], 'switched on it waits on its stand'); await raise() }
    else { await raise(); await pass(2); assert.deepEqual([last().held, last().powered], [true, false], 'a hand holds it, still off'); await press() }
    await until(s => s.aboard, 8); await pass(3)
    assert.deepEqual([last().driven, last().held, last().parked, last().fallen], [true, false, false, false])
    assert.ok(Math.abs(last().pitch) < 0.02 && Math.abs(last().kmh) < 0.5, `pitch ${last().pitch}, ${last().kmh} km/h`)
  }, false)
})
