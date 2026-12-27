// The state behind the Wheel settings panel: what the wheel holds, whether it took a change, and what the panel says
import test from 'node:test'
import assert from 'node:assert/strict'
import { Remote, sentence, travelled, metres } from '../remote.js'
import { setting, action } from '../settings.js'

const made = () => { const sent = [], remote = new Remote(list => sent.push(...list)); return { remote, taken: () => sent.splice(0) } }

test('what the wheel holds is shown as it comes, whoever changed it; when it cannot be read nothing is known', () => {
  const { remote, taken } = made()
  remote.has({ pitch: 1 }); assert.equal(remote.value('pitch'), 1)
  remote.has({ pitch: 2 }); assert.equal(remote.value('pitch'), 2); assert.equal(remote.word('pitch'), '')
  remote.has(null); assert.equal(remote.value('pitch'), undefined); assert.deepEqual(taken(), [], 'reading sends nothing')
})

test('a change is sent alone, and is done when the wheel holds the new value', () => {
  const { remote, taken } = made()
  remote.has({ pitch: 0 }); remote.set('pitch', 2, 10)
  assert.deepEqual(taken(), setting('pitch').write(2, {})); assert.deepEqual([remote.word('pitch'), remote.value('pitch')], ['sent', 2])
  remote.has({ pitch: 2 }); assert.equal(remote.word('pitch'), ''); assert.equal(remote.value('pitch'), 2)
})

test('a change that the wheel does not take is given up after 1.5 seconds, and a later one starts clean', () => {
  const { remote } = made()
  remote.has({ pitch: 0 }); remote.set('pitch', 2, 10)
  remote.tick(11, true); assert.equal(remote.word('pitch'), 'sent')
  remote.tick(11.6, true); assert.deepEqual([remote.word('pitch'), remote.value('pitch')], ['refused', 0])
  remote.set('pitch', 3, 12); assert.equal(remote.word('pitch'), 'sent')
  remote.tick(12.1, false); assert.deepEqual([remote.word('pitch'), remote.value('pitch')], ['', 0], 'switched off: nothing is waited for')
})

test('a change that needs what is not known is not sent', () => {
  const { remote, taken } = made()
  remote.set('headlight', 0x12, 1); assert.deepEqual(taken(), []); assert.equal(remote.word('headlight'), 'refused')
})

test('a button sends its one command; a new ride forgets everything', () => {
  const { remote, taken } = made()
  remote.has({ pitch: 2 }); remote.press('factory'); assert.deepEqual(taken(), [action('factory').bytes]); assert.equal(remote.value('pitch'), 2)
  remote.set('pitch', 3, 1); remote.forget(); assert.deepEqual([remote.known, remote.word('pitch')], [{}, ''])
})

test('the panel says where its numbers come from, and when they are not known', () => {
  const on = { time: 5, powered: true }, off = { time: 5, powered: false }
  assert.match(sentence({ riding: false, state: on, known: {} }), /No ride/)
  assert.match(sentence({ riding: true, state: {}, known: {} }), /starting/)
  assert.match(sentence({ riding: true, state: on, version: undefined, known: {} }), /^Reading/, 'nothing is claimed before the first look')
  assert.match(sentence({ riding: true, state: on, version: '2.55', known: {} }), /memory of the simulated chip\.$/)
  assert.match(sentence({ riding: true, state: off, version: '2.55', known: {} }), /switched off.*saved in its flash.*only while it is on/)
  assert.match(sentence({ riding: true, state: on, version: null, known: {} }), /not known.*buttons work/)
  assert.match(sentence({ riding: true, state: on, version: '2.55', known: { lock: 1, password: true } }), /locked.*password.*logged in/)
})

test('the counters in words, on and off, and what the odometer means for the speeds', () => {
  const caps = { below: 50, over: 5000, above: 60 }
  assert.deepEqual(travelled({ odometer: 5000, trip: 1234, on: 75, all: 7325, top: 21.04, caps }), { total: '5.00 km', trip: '1.23 km', on: '1 min 15 s', all: '2 h 2 min', top: '21.0 km/h',
    caps: 'Up to 5 km the program takes alarms and tilt-back up to 50 km/h. Past that, up to 60.' })
  const off = travelled({ odometer: 5001, all: 40, caps }); assert.deepEqual([off.trip, off.top, off.all, off.caps], ['switched off', 'switched off', '40 s', 'Past 5 km the program takes alarms and tilt-back up to 60 km/h.'])
  assert.equal(travelled(null).total, '…'); assert.equal(travelled({ odometer: 0, all: 0, caps: { ...caps, above: 50 } }).caps, 'Up to 5 km the program takes alarms and tilt-back up to 50 km/h.')
})

test('an odometer is typed in km, with a point or a comma, and kept in whole metres', () => {
  assert.deepEqual(['5.001', ' 12,5 ', '0', '999999', '', '-1', 'abc', '1000000'].map(metres), [5001, 12500, 0, 999_999_000, null, null, null, null])
})
