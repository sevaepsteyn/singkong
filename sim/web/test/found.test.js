// What the TLA+ models of the page and its worker found (docs/state-machines.md, tla/), tried in the real code.
// A test marked `todo` shows a fault that is still there: it fails, and Node does not count that against the run. When the
// fault is repaired the test passes; take the mark away then, and bring tools/tla_check.py and the page up to date.
// The worker's tests need a controller file. Run: node --test sim/web/test/found.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { ride, more, RIDER } from './riding.js'
import { Remote } from '../remote.js'

const FAULT = 'a fault that is still there: docs/state-machines.md'

// Ride.tla, LoopWhileChipRuns. The worker's loop ends when the chip stops; stand() makes a new chip and no new loop
test('after "The chip stopped", "Stand it up" brings the ride back', { ...more, todo: FAULT }, () => ride(RIDER, async ({ send, last, states, says }) => {
  const soon = (met, seconds) => new Promise(done => { const end = Date.now() + seconds * 1000, timer = setInterval(() => { if (met() || Date.now() > end) { clearInterval(timer); done(met()) } }, 20) })
  send({ breakChip: true })
  assert.ok(await soon(() => says.some(say => say.startsWith('The chip stopped')), 20), 'the chip did not stop')
  const before = states.length
  send({ stand: true })
  // stand() runs four seconds of the wheel's time at once; with the test's fast clock the ride is back within a second or two
  assert.ok(await soon(() => states.length > before + 50, 10), `"${says.at(-1)}", and then nothing: ${states.length - before} more states in ten seconds`)
  assert.ok(last().powered && last().driven && !last().fallen); assert.match(says.at(-1), /^Riding/)
}, true, { breakable: true }))

// Remote.tla, RefusedMeansNotTaken. The worker reports the settings only when they differ from its last report
// (worker.js, tell), so a value that is put back to what the wheel had is never heard of again
test('a setting put back to what the wheel has all along is not called refused', { todo: FAULT }, () => {
  const sent = [], remote = new Remote(commands => sent.push(...commands))
  remote.has({ mode: 0 })                            // the wheel's ride mode is Hard
  remote.set('mode', 1, 10)                          // Comfortable: sent while riding, when the program takes no ride mode
  remote.set('mode', 0, 10.5)                        // and back to Hard half a second later
  assert.equal(sent.length, 2)
  // the wheel holds 0 as before, so the worker has nothing new to report; two seconds later:
  remote.tick(12.6, true)
  assert.equal(remote.value('mode'), 0)
  assert.equal(remote.word('mode'), '', 'the panel says "The wheel did not take this" of the value the wheel holds')
})

// Hold.tla, NoRideWithoutItsRider. The worker's code allows the program to drive off while the rider stands beside the
// wheel; the model cannot say whether KingSong's program does. Run with 2.55: it does not start the motor again on a wheel
// that is tipping back onto its stand, however soon the lift switch is let go
for (const wait of [0, 0.3]) test(`2.55 does not ride off without its rider: the lift switch let go ${wait} s after the rider stepped off`, more, () => ride(RIDER, async ({ send, until, pass, last, states }) => {
  send({ lifted: true }); await until(s => !s.driven && !s.aboard, 10)
  const from = states.length
  if (wait) await pass(wait)
  send({ lifted: false }); await pass(6)
  const alone = states.slice(from).filter(s => s.driven && !s.aboard && !s.held && !s.parked && !s.fallen)
  assert.equal(alone.length, 0, `the program drove with the rider beside the wheel from ${alone[0]?.time} s`)
  assert.equal(last().parked, true)
}))
