// The state behind the App settings panel: what is known, what is asked, and whether the wheel took a change
import test from 'node:test'
import assert from 'node:assert/strict'
import { Remote } from '../remote.js'
import { opening, setting, action } from '../settings.js'

// An answer of the wheel to the pitch question, in degrees
const pitch = v => [0xAA, 0x55, 0, 0, v * 10 & 0xFF, v * 10 >> 8 & 0xFF, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x8A, 0x14, 0x5A, 0x5A]
const made = () => { const sent = [], remote = new Remote(list => sent.push(...list)); return { remote, sent, taken: () => sent.splice(0) } }

test('nothing is sent until the panel is open and the wheel is on; then every question is', () => {
  const { remote, taken } = made()
  remote.tick(1, { open: false, powered: true }); remote.tick(2, { open: true, powered: false }); assert.deepEqual(taken(), [])
  remote.tick(3, { open: true, powered: true }); assert.deepEqual(taken(), opening())
  remote.tick(3.5, { open: true, powered: true }); assert.deepEqual(taken(), [])          // the wheel has time to answer
})

test('what stays unanswered is asked again after two seconds, and only that', () => {
  const { remote, taken } = made()
  remote.tick(3, { open: true, powered: true }); taken()
  remote.heard([pitch(1)]); remote.tick(5.1, { open: true, powered: true })
  const again = taken().map(String)
  assert.ok(!again.includes(String(setting('pitch').read))); assert.ok(again.includes(String(setting('roll').read)))
})

test('a change is sent with its question behind it, and is done when the wheel says the new value', () => {
  const { remote, taken } = made()
  remote.heard([pitch(0)]); remote.set('pitch', 2, 10)
  assert.deepEqual(taken(), [...setting('pitch').write(2, {}), setting('pitch').read]); assert.equal(remote.word('pitch'), 'sent')
  remote.heard([pitch(2)]); assert.equal(remote.word('pitch'), ''); assert.equal(remote.known.pitch, 2)
})

test('a change that the wheel does not take is given up after 1.5 seconds, and a later one starts clean', () => {
  const { remote } = made()
  remote.heard([pitch(0)]); remote.set('pitch', 2, 10); remote.heard([pitch(0)])
  remote.tick(11, { open: true, powered: true }); assert.equal(remote.word('pitch'), 'sent')
  remote.tick(11.6, { open: true, powered: true }); assert.equal(remote.word('pitch'), 'refused'); assert.equal(remote.known.pitch, 0)
  remote.set('pitch', 3, 12); assert.equal(remote.word('pitch'), 'sent')
})

test('a change that needs what the wheel has not told yet is not sent', () => {
  const { remote, taken } = made()
  remote.set('headlight', 0x12, 1); assert.deepEqual(taken(), []); assert.equal(remote.word('headlight'), 'refused')
})

test('switching off forgets everything, as the next power-on may differ; so does an action that changes all', () => {
  const { remote, taken } = made()
  remote.heard([pitch(2)]); remote.tick(5, { open: true, powered: false }); assert.deepEqual(remote.known, {})
  remote.heard([pitch(2)]); remote.press('beep', 6); assert.equal(remote.known.pitch, 2); taken()
  remote.press('factory', 7); assert.deepEqual(taken(), [action('factory').bytes]); assert.deepEqual(remote.known, {})
  remote.tick(7.2, { open: true, powered: true }); assert.deepEqual(taken(), [])           // first the wheel puts its own values back
  remote.tick(8.1, { open: true, powered: true }); assert.deepEqual(taken(), opening())
})
