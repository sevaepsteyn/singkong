// The wheel on its stand, where a ride starts, with KingSong's program deciding: the lift switch at a standstill makes it stop the motor, the
// rider is off, the wheel tips back and rests; let go and brought upright, it balances again with no restart; and on a
// rolling wheel the switch does nothing. Needs a controller file. Run: node --test sim/web/test/park.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { ride, more, RIDER, NOBODY, DEGREES } from './riding.js'

test('the lift switch at a standstill: the motor stops, the rider is off, it rests 64 degrees back; upright again it balances', more, () => ride(RIDER, async ({ send, until, pass, last, states, says }) => {
  assert.equal(last().aboard, true)
  const pressed = last().time; send({ lifted: true })
  // 41 counts of a task that runs 100 times a second (0800b57c): 0.41 s; the page looks every 0.02 s, and the message takes a few of those
  const off = await until(s => !s.driven, 2); assert.ok(off.time - pressed > 0.4 && off.time - pressed < 0.8, `off after ${off.time - pressed} s`)
  assert.equal(off.aboard, false)
  await until(s => s.parked, 2); await pass(3)
  assert.ok(Math.abs(last().pitch * DEGREES + 64) < 1e-6, `pitch ${last().pitch * DEGREES}`); assert.equal(last().kmh, 0)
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
    assert.ok(Math.abs(last().pitch * DEGREES + 64) < 1e-6); assert.match(says.at(-1), /The wheel is off.*Hold the power button/)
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

// Switched off with the power button: the motor stops when the button is let go, and the power goes some 2.5 s later. Before
// this was looked after, nobody held the wheel in between, and with the least lean it fell with its rider
for (const [name, start] of [['exactly upright', async () => {}],
  ['a little off upright, as after a ride', async ({ send, until }) => { send({ lean: 0.05 }); await until(s => s.kmh > 5); send({ lean: -0.05 }); await until(s => s.kmh < 2); send({ lean: 0 }); await until(s => Math.abs(s.kmh) < 0.1) }]])
  test(`switched off at a standstill, ${name}: the rider steps off and it goes onto its stand; P and Space start it again`, more, () => ride(RIDER, async at => {
    const { send, until, pass, last, states, says } = at
    await start(at)
    send({ button: true }); await pass(2.5); send({ button: false })
    await until(s => !s.driven, 3); await until(s => s.parked, 3); await until(s => !s.powered, 5); await pass(1)
    assert.ok(states.every(s => !s.fallen), 'it never fell')
    assert.deepEqual([last().aboard, last().parked, last().held, last().kmh], [false, true, false, 0])
    assert.ok(Math.abs(last().pitch * DEGREES + 64) < 1e-6); assert.match(says.at(-1), /The wheel is off, resting on its stand.*Hold the power button/)
    send({ button: true }); await pass(2); send({ button: false }); await until(s => s.powered, 2); await pass(2); send({ upright: true })
    await until(s => s.aboard && s.driven, 8); await pass(2)
    assert.ok(Math.abs(last().kmh) < 0.5 && !last().fallen)
  }))

test('the power button held while riding: the program refuses to switch off, and the ride goes on', more, () => ride(RIDER, async ({ send, until, pass, last, states }) => {
  send({ lean: 0.03 }); await until(s => s.kmh > 6); send({ lean: 0, button: true }); await pass(4); send({ button: false }); await pass(3)
  assert.ok(states.every(s => s.driven && s.powered && s.aboard && !s.fallen)); assert.ok(last().kmh > 2)
}))
