// The App settings panel's pure part: the commands it sends and how it reads the wheel's answers. The expected bytes were
// written down from KingSong's app 1.3.9 (ConstantBle builds the commands, BleDataParse reads the answers), not from settings.js.
import test from 'node:test'
import assert from 'node:assert/strict'
import { SETTINGS, ACTIONS, GROUPS, setting, action, opening, take, same } from '../settings.js'

const hex = bytes => bytes.map(b => b.toString(16).padStart(2, '0')).join(' ')
const answer = (number, data, tail = [0, 0]) => [0xAA, 0x55, ...[...data, ...Array(14).fill(0)].slice(0, 12), ...tail, number, 0x14, 0x5A, 0x5A]
const write = (id, value, known = {}) => setting(id).write(value, known).map(hex)

test('the pedal angle front to back is sent in tenths of a degree, low byte first', () => {
  assert.deepEqual(write('pitch', 2.5), ['aa 55 01 00 19 00 00 00 00 00 00 00 00 00 00 00 8a 14 5a 5a'])
  assert.deepEqual(write('pitch', -3), ['aa 55 01 00 e2 ff 00 00 00 00 00 00 00 00 00 00 8a 14 5a 5a'])
  assert.deepEqual(write('roll', 45), ['aa 55 03 00 c2 01 00 00 00 00 00 00 00 00 00 00 8a 14 5a 5a'])
})

test('the four side-light colours go in one command', () => {
  assert.deepEqual(write('colours', ['#ff0000', '#00ff00', '#0000ff', '#a020f0']), ['aa 55 ff 00 00 00 ff 00 00 00 ff a0 20 f0 00 00 59 14 5a 5a'])
})

test('an alarm is sent with the other three speeds and the speed password the wheel gave', () => {
  const known = { alarm1: 18, alarm2: 19, alarm3: 20, limit: 20, speedPassword: '123456' }
  assert.deepEqual(write('limit', 40, known), ['aa 55 12 00 13 00 14 00 28 00 31 32 33 34 35 36 85 14 5a 5a'])
  assert.deepEqual(write('limit', 40, {}), [])                      // not before the wheel has said what the others are
})

test('the headlight and the voice share a command, so each carries the other along', () => {
  assert.deepEqual(write('headlight', 0x12, { voice: 1 }), ['aa 55 12 01 00 00 00 00 00 00 00 00 00 00 00 00 73 14 5a 5a'])
  assert.deepEqual(write('voice', 0, { headlight: 0x14 }), ['aa 55 14 00 00 00 00 00 00 00 00 00 00 00 00 00 73 14 5a 5a'])
  assert.deepEqual(write('voice', 0, {}), [])
})

test('ride mode, idle time, lift switch and the actions, as the app sends them', () => {
  assert.deepEqual(write('mode', 2), ['aa 55 02 e0 00 00 00 00 00 00 00 00 00 00 00 00 87 14 5a 5a'])
  assert.deepEqual(write('idle', 30), ['aa 55 01 00 08 07 00 00 00 00 00 00 00 00 00 00 3f 14 5a 5a'])   // 1,800 s
  assert.deepEqual(write('lift', 0), ['aa 55 00 00 00 00 00 00 00 00 00 00 00 00 00 00 7e 14 5a 5a'])
  assert.equal(hex(action('calibrate').bytes), 'aa 55 00 00 00 00 00 00 00 00 00 00 00 00 00 00 89 14 5a 5a')
  assert.equal(hex(action('off').bytes), 'aa 55 00 00 00 00 00 00 00 00 00 00 00 00 00 00 40 14 5a 5a')
  assert.equal(hex(action('next').bytes), 'aa 55 00 00 ff 00 00 00 00 00 00 00 00 00 00 00 95 14 5a 5a')
})

test('the answers are read as the app reads them', () => {
  assert.deepEqual(take(answer(0x8A, [0, 0, 0xE2, 0xFF])), { pitch: -3 })
  assert.deepEqual(take(answer(0x8A, [2, 0, 0xF4, 0x01])), { roll: 50 })
  assert.deepEqual(take(answer(0xB5, [0, 0, 18, 0, 19, 0, 20, 0, 22, 0])), { alarm1: 18, alarm2: 19, alarm3: 20, limit: 22 })
  assert.deepEqual(take(answer(0xA4, [1, 0, 18, 0, 19, 0, 20, 0, 22, 0])), { alarm1: 18, alarm2: 19, alarm3: 20, limit: 22 })
  assert.deepEqual(take(answer(0xE7, [0x31, 0x32, 0x33, 0x34, 0x35, 0x36])), { speedPassword: '123456' })
  assert.deepEqual(take(answer(0x5C, [255, 0, 0, 0, 255, 0, 0, 0, 255, 160, 32, 240])), { colours: ['#ff0000', '#00ff00', '#0000ff', '#a020f0'] })
  assert.deepEqual(take(answer(0x3F, [0, 0, 0x58, 0x02])), { idle: 10 })
  assert.deepEqual(take(answer(0xA9, [], [1, 0xE0])), { mode: 1 })
  assert.deepEqual(take(answer(0xA9, [], [1, 0])), {})
  assert.deepEqual(take(answer(0xB9, [0, 0, 0, 0, 0, 0, 0, 0, 0x14, 1])), { headlight: 0x14, voice: 1 })
  assert.deepEqual(take(answer(0x6E, [1])), { ring: 1 })
})

test('what is not a 20-byte answer from the wheel says nothing', () => {
  assert.deepEqual(take([]), {}); assert.deepEqual(take([0xBC, 1, 0, 0, 0x13, 0]), {}); assert.deepEqual(take(answer(0x99, [1])), {})
  assert.deepEqual(take([...answer(0x8A, [0, 0, 5, 0]), 0]), {})
})

test('opening the panel asks for every setting, and first makes the wheel talk', () => {
  const sent = opening().map(hex)
  assert.equal(sent[0], 'aa 55 00 00 00 00 00 00 00 00 00 00 00 00 00 00 9b 14 5a 5a')
  assert.equal(new Set(sent).size, sent.length)
  for (const s of SETTINGS) assert.ok(!s.read || sent.includes(hex(s.read)), s.id)
})

test('every setting has a known group, a kind the page can draw, and says so if the program only stores it', () => {
  for (const s of [...SETTINGS, ...ACTIONS]) { assert.ok(GROUPS.includes(s.group), s.id); assert.ok(s.name) }
  for (const s of SETTINGS) assert.ok(['choice', 'range', 'colours'].includes(s.kind), s.id)
  assert.equal(new Set([...SETTINGS, ...ACTIONS].map(s => s.id)).size, SETTINGS.length + ACTIONS.length)
  // never offered: the update command, which the simulated chip cannot carry out
  for (const a of ACTIONS) assert.notEqual(a.bytes[16], 0x70)
})

test('two values are compared by what they hold', () => {
  assert.ok(same(['#ff0000'], ['#ff0000'])); assert.ok(!same(['#ff0000'], ['#ff0001'])); assert.ok(same(2.5, 2.5)); assert.ok(!same(1, undefined))
})

test('the side lights are asked for with 0 in byte 17: with the 14 that the app sends, the wheel does not answer (08010350)', () => {
  assert.equal(hex(setting('ring').read), 'aa 55 00 00 00 00 00 00 00 00 00 00 00 00 00 00 6d 00 5a 5a')
  assert.equal(hex(setting('ring').write(1, {})[0]), 'aa 55 01 00 00 00 00 00 00 00 00 00 00 00 00 00 6c 14 5a 5a')
})
