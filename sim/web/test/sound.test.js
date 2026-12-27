// The page's sounds: what is new in each state, what is said, and where the beeps go. The browser's sound is a made-up
// stand-in here that records what it was asked.
import test from 'node:test'
import assert from 'node:assert/strict'
import { spoken, Heard, Speaker, outputs } from '../sound.js'

test('heard: only what is new since the last state', () => {
  const h = new Heard()
  assert.deepEqual(h.take({ beeps: 2, voice: 0 }), { beeps: 2, voice: 0 })
  assert.deepEqual(h.take({ beeps: 2, voice: 6 }), { beeps: 0, voice: 6 })
  assert.deepEqual(h.take({ beeps: 5, voice: 6 }), { beeps: 3, voice: 0 })
})

test('spoken: the number, and what it is for when that is known', () => {
  assert.equal(spoken(6), 'Message 6. Charger connected.'); assert.equal(spoken(99), 'Message 99.')
})

test('outputs: the speakers among the devices, the default first, and a plain name when the browser gives none', () => {
  const devices = [{ kind: 'audioinput', deviceId: 'm', label: 'Mic' }, { kind: 'audiooutput', deviceId: 'default', label: 'Default - Desk' },
    { kind: 'audiooutput', deviceId: 'a1', label: 'Desk' }, { kind: 'audiooutput', deviceId: 'b2', label: '' }, { kind: 'audiooutput', deviceId: '', label: '' }]
  assert.deepEqual(outputs(devices), [{ id: '', name: "This computer's usual speaker" }, { id: 'a1', name: 'Desk' }, { id: 'b2', name: 'Speaker 2' }])
  assert.deepEqual(outputs([]), [{ id: '', name: "This computer's usual speaker" }])
})

test('a speaker sends its beeps where it is told, and says so when the browser cannot', async () => {
  const asked = []
  globalThis.AudioContext = class { setSinkId(id) { asked.push(id); return Promise.resolve() } close() {} }
  const s = new Speaker('a1'); await s.routed
  assert.deepEqual(asked, ['a1'])
  assert.equal(await s.route('b2'), true); assert.equal(await s.route(''), true); assert.deepEqual(asked, ['a1', 'b2', ''])
  globalThis.AudioContext = class { close() {} }
  const plain = new Speaker(); assert.equal(await plain.route('a1'), false); assert.equal(await plain.route(''), true)
  globalThis.AudioContext = class { setSinkId() { return Promise.reject(new Error('gone')) } close() {} }
  assert.equal(await new Speaker().route('zz'), false)
  delete globalThis.AudioContext
})
