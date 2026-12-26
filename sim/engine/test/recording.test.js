// A recording of a ride: rows of numbers over time, small enough to keep in a file and to play back in the browser.
import test from 'node:test'
import assert from 'node:assert/strict'
import { Recording } from '../recording.js'

const ride = () => {
  const r = new Recording(['kmh', 'pitch', 'fallen'], { version: 255, what: 'a test' })
  r.add(0, { kmh: 0, pitch: 1, fallen: false }); r.add(0.5, { kmh: 10, pitch: 2, fallen: false }); r.add(1.5, { kmh: 20, pitch: -2, fallen: true })
  return r
}

test('it keeps what it is given, in order, and knows how long it lasts', () => {
  const r = ride()
  assert.equal(r.length, 3); assert.equal(r.duration, 1.5)
  assert.deepEqual(r.row(1), { time: 0.5, kmh: 10, pitch: 2, fallen: false })
})

test('between two rows, numbers go in a straight line and other values keep the earlier row\'s', () => {
  const r = ride()
  assert.deepEqual(r.at(0.25), { time: 0.25, kmh: 5, pitch: 1.5, fallen: false })
  assert.deepEqual(r.at(1), { time: 1, kmh: 15, pitch: 0, fallen: false })
  assert.deepEqual(r.at(1.5), { time: 1.5, kmh: 20, pitch: -2, fallen: true })
})

test('exactly at a row\'s time it gives that row, also for values that are not numbers', () => {
  const r = new Recording(['kmh', 'state']); r.add(0, { kmh: 0, state: 'a' }); r.add(1, { kmh: 1, state: 'b' }); r.add(2, { kmh: 2, state: 'c' })
  assert.deepEqual(r.at(1), { time: 1, kmh: 1, state: 'b' })
})

test('before the start and after the end it gives the first and the last row', () => {
  const r = ride()
  assert.deepEqual(r.at(-1), { time: 0, kmh: 0, pitch: 1, fallen: false })
  assert.deepEqual(r.at(9), { time: 1.5, kmh: 20, pitch: -2, fallen: true })
})

test('time must not go backwards, and every field must be given', () => {
  const r = ride()
  assert.throws(() => r.add(1, { kmh: 0, pitch: 0, fallen: false }), /backwards/)
  assert.throws(() => r.add(2, { kmh: 0, pitch: 0 }), /fallen/)
})

test('it goes to text and back unchanged, with numbers cut to five decimals', () => {
  const r = ride(); r.add(2, { kmh: 1 / 3, pitch: 1e-9, fallen: true })
  const text = JSON.stringify(r), back = Recording.from(JSON.parse(text))
  assert.deepEqual(back.about, { version: 255, what: 'a test' })
  assert.equal(back.length, 4); assert.deepEqual(back.row(3), { time: 2, kmh: 0.33333, pitch: 0, fallen: true })
  assert.equal(JSON.stringify(back), text)
  assert.ok(!text.includes('0.3333333'))
})

test('the highest and lowest of a field can be asked for, for drawing', () => {
  assert.deepEqual(ride().range('pitch'), [-2, 2])
})
