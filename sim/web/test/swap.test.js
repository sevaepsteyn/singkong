// Another rider while the ride goes on, with KingSong's program deciding: below 4 km/h the wheel, the suspension and the
// program go on with the new one, with no restart; from 4 km/h on nothing changes. Needs a controller file.
// Run: node --test sim/web/test/swap.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { ride, more, RIDER, NOBODY, DEGREES } from './riding.js'

const HEAVY = { name: 'heavy', build: 'male', mass: 180, height: 2.3 }, LIGHT = { name: 'light', build: 'female', mass: 30, height: 1.2 }
// Where the suspension rests: the 25 kg shell and the rider on the spring's 44.1 N/mm at the wheel
const sag = rider => (25 + rider.mass) * 9.81 / 44.1 / 1000
const rests = (state, rider) => assert.ok(Math.abs(state.used - sag(rider)) < 0.001, `pushed in ${state.used}, expected ${sag(rider)}`)
const tilt = states => Math.max(...states.map(s => Math.abs(s.pitch))) * DEGREES
// The ride went on: always switched on, never down, no word of a start, and no gap in the wheel's time
const wentOn = (states, says) => {
  assert.ok(states.every(s => s.powered && s.driven && !s.fallen)); assert.ok(!says.some(s => /switching on|ready/i.test(s)))
  states.forEach((s, k) => { if (k) assert.ok(s.time - states[k - 1].time < 0.021, `a gap at ${s.time}`) })
}

test('rolling below 4 km/h a heavier and then a lighter rider take over at once: the wheel rolls on, the spring goes to the new load', more, () => ride(RIDER, async ({ send, until, pass, last, states, says, swaps }) => {
  rests(last(), RIDER); send({ lean: 0.02 }); await until(s => s.kmh > 2); const from = states.length, told = says.length
  for (const [k, rider] of [HEAVY, LIGHT].entries()) {
    const before = last(); send({ swap: rider, number: k + 1 }); await until(() => swaps.at(-1)?.rider.name === rider.name, 1)
    assert.deepEqual(swaps.at(-1), { rider, done: true, number: k + 1 })      // the answer says which request it answers
    // the speed does not jump: a push of some newton metres on 73 kg or more gives well under 1 km/h in a tenth of a second
    await pass(0.1); assert.ok(Math.abs(last().kmh - before.kmh) < 1, `${before.kmh} to ${last().kmh} km/h`); assert.equal(last().aboard, true)
    send({ lean: 0 }); await pass(2); rests(last(), rider); send({ lean: -0.01 }); await until(s => s.kmh < 2.5)
  }
  wentOn(states.slice(from), says.slice(told)); assert.ok(tilt(states.slice(from)) < 6, `tilted ${tilt(states.slice(from))} degrees`)
}))

test('at 4 km/h and faster it is refused and nothing changes; slowed down, it is taken', more, () => ride(RIDER, async ({ send, until, pass, last, states, says, swaps }) => {
  send({ lean: 0.03 }); await until(s => s.kmh > 5); const from = states.length
  send({ swap: HEAVY, number: 1 }); await pass(0.3); assert.deepEqual(swaps, [{ rider: HEAVY, done: false, number: 1 }])
  await pass(0.5); rests(last(), RIDER); assert.ok(last().kmh > 4 && last().aboard)
  send({ lean: -0.04 }); await until(s => s.kmh < 3); send({ swap: HEAVY, number: 2, lean: 0 }); await pass(2)
  assert.deepEqual(swaps.at(-1), { rider: HEAVY, done: true, number: 2 }); rests(last(), HEAVY); wentOn(states.slice(from), says.slice(1))
}))

test('no rider and back at a standstill: the program balances the wheel alone, and goes on when somebody steps on', more, () => ride(RIDER, async ({ send, pass, last, states, says, swaps }) => {
  const from = states.length, told = says.length
  send({ swap: NOBODY }); await pass(3); assert.deepEqual([last().aboard, last().driven, last().held, last().parked], [false, true, false, false]); rests(last(), NOBODY)
  send({ swap: LIGHT }); await pass(3); assert.equal(last().aboard, true); rests(last(), LIGHT)
  assert.ok(Math.abs(last().kmh) < 0.5); assert.ok(swaps.every(s => s.done)); wentOn(states.slice(from), says.slice(told)); assert.ok(tilt(states.slice(from)) < 5)
}))

test('chosen while the wheel rests on its stand, switched off or on: it stays there, and the new rider is the one who steps on', more, () => ride(RIDER, async ({ send, until, pass, last, swaps }) => {
  send({ swap: NOBODY }); await pass(0.5); send({ swap: LIGHT }); await pass(0.5)
  assert.deepEqual([last().parked, last().powered, last().aboard], [true, false, false]); rests(last(), NOBODY)
  send({ button: true }); await pass(2); send({ button: false }); await until(s => s.powered, 2); await pass(2)
  send({ swap: HEAVY }); await pass(0.5); assert.deepEqual([last().parked, last().aboard], [true, false]); rests(last(), NOBODY); assert.ok(swaps.every(s => s.done))
  send({ upright: true }); await until(s => s.aboard, 8); await pass(3); rests(last(), HEAVY)
  assert.deepEqual([last().driven, last().held, last().fallen], [true, false, false]); assert.ok(tilt([last()]) < 2)
}, false))

test('chosen after a fall: the wheel stays down, and stands up with the new rider', more, () => ride(RIDER, async ({ send, until, pass, last }) => {
  send({ tip: 1.5 }); await until(s => s.fallen); send({ swap: LIGHT, tip: 0 }); await pass(0.3); assert.equal(last().fallen, true)
  send({ stand: true }); await until(s => !s.fallen && s.driven, 20); await pass(2)
  rests(last(), LIGHT); assert.deepEqual([last().aboard, last().driven, last().fallen], [true, true, false])
}))
