// Tests for the sound that can be put on the display chip's microphone input (microphone.js): the test tone and sweep,
// the scaling to the converter's range, the resampling of a computer's microphone, and the queue between the page's clock
// and the chip's. Expected values are worked out by hand from the formulas named in each test. No firmware is needed for
// these; the last tests run KingSong's display program with controller 2.55 and need both sets of files.
// Run: node --test sim/engine/test/microphone.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { FEED, level, tone, sweep, resampler, Heard, Microphone } from '../microphone.js'
import { files as controllers, skip as noControllers, each } from './versions.js'
import { files as displays, skip as noDisplays } from './display-jobs.js'

const near = (a, b, by, what) => assert.ok(Math.abs(a - b) <= by, `${what ?? ''} ${a} is not within ${by} of ${b}`)

test('level: silence is half of the converter range, full sound reaches both ends, and louder is cut off there', () => {
  assert.deepEqual([0, 1, -1, 0.5, 3, -3].map(s => level(s)), [0.5, 1, 0, 0.75, 1, 0])
  assert.deepEqual([0.5, -0.5, 1].map(s => level(s, 2)), [1, 0, 1])       // a gain of 2
  assert.equal(level(NaN), 0.5)
})

test('tone: a sine of the asked pitch and size', () => {
  // 1,000 Hz: a quarter of a period after the start it stands at its top, and half a period later at its bottom
  near(tone(0.00025, 1000, 0.2), 0.2, 1e-12); near(tone(0.00075, 1000, 0.2), -0.2, 1e-12); near(tone(0.001, 1000, 0.2), 0, 1e-12)
  near(tone(1 / 1760, 440, 1), 1, 1e-12)
})

test('sweep: it starts at the low pitch, ends at the high one, and begins again', () => {
  // Count the upward crossings of zero in a stretch: so many periods. From 200 to 4,000 Hz in 4 s, the pitch after t
  // seconds is 200 + 950 t: the first 0.1 s holds 200 x 0.1 + 950 x 0.01 / 2 = 24.75 periods, the last 0.1 s 395.25
  const periods = (from, to) => { let n = 0; for (let t = from; t < to; t += 1e-6) if (sweep(t) <= 0 && sweep(t + 1e-6) > 0) n++; return n }
  near(periods(0, 0.1), 24.75, 1); near(periods(3.9, 4), 395.25, 1); near(periods(4, 4.1), 24.75, 1)
  let top = 0; for (let t = 0; t < 0.5; t += 1e-5) top = Math.max(top, Math.abs(sweep(t)))
  near(top, 0.2, 1e-3, 'size')
})

test('resampler: the same sound at the chip\'s rate, however the input comes in pieces', () => {
  // A steady level stays that level, and one second of input gives one second of output
  const whole = resampler(48000, FEED)(new Float32Array(48000).fill(0.25))
  assert.equal(whole.length, FEED); assert.ok(whole.every(v => Math.abs(v - 0.25) < 1e-6))
  // In pieces of uneven size: the same samples as in one piece
  const sound = Float32Array.from({ length: 44100 }, (_, i) => Math.sin(2 * Math.PI * 1000 * i / 44100)), one = resampler(44100, FEED)(sound)
  const pieces = resampler(44100, FEED), parts = []
  for (let at = 0, k = 0; at < sound.length; k++) { const size = 1 + (k * 131) % 500; parts.push(...pieces(sound.subarray(at, at + size))); at += size }
  assert.equal(parts.length, one.length); assert.equal(one.length, FEED)
  parts.forEach((v, i) => near(v, one[i], 1e-6))
  // A 1 kHz sine comes out as a 1 kHz sine. Each output sample is the mean of the input over its 0.1 ms, which makes a
  // sine smaller by sin(pi f / rate) / (pi f / rate) = 0.9836 at 1 kHz, and moves it late by half a sample
  for (let i = 100; i < 200; i++) near(one[i], 0.9836 * Math.sin(2 * Math.PI * 1000 * (i + 0.5) / FEED - Math.PI * 1000 / 44100), 0.01, `sample ${i}`)
})

test('heard: samples from the page are played at the chip\'s time, in order, each once', () => {
  const heard = new Heard({ rate: 10, limit: 2 })
  assert.equal(heard.at(5), 0)                               // nothing has come: silence
  heard.push(Float32Array.from([0.1, 0.2, 0.3, 0.4]))
  // The first sample is played at the moment the chip next asks, and the rest every tenth of a second after
  const read = [7.0, 7.04, 7.1, 7.2, 7.31].map(t => Math.round(heard.at(t) * 10))
  assert.deepEqual(read, [1, 1, 2, 3, 4])
  assert.equal(heard.at(7.4), 0)                             // run out: silence, and nothing is skipped when more comes
  assert.equal(heard.at(9), 0)
  heard.push(Float32Array.from([0.5, 0.6]))
  assert.deepEqual([9.5, 9.6].map(t => Math.round(heard.at(t) * 10)), [5, 6])
})

test('heard: if the chip falls behind the page, the oldest sound is dropped so that it is never more than the limit late', () => {
  const heard = new Heard({ rate: 10, limit: 2 })
  heard.push(Float32Array.from({ length: 50 }, (_, i) => i / 100))       // 5 s of sound at once
  assert.equal(Math.round(heard.at(0) * 100), 30)            // the last 2 s are kept: it starts at sample 30
  assert.equal(heard.dropped, 30)
  assert.equal(Math.round(heard.at(1.9) * 100), 49)
})

test('microphone: off is the fixed level; a tone, a sweep and the page\'s sound are scaled into the converter range', () => {
  const m = new Microphone()
  assert.equal(m.mode, 'off'); assert.equal(m.level(1.234), 0.5)
  m.set('tone'); near(m.level(0.00025), 0.5 + 0.2 / 2, 1e-9)
  m.set('sweep'); near(m.level(0.3), level(sweep(0.3)), 1e-12)
  m.set('live'); assert.equal(m.level(3), 0.5)
  m.push(Float32Array.from([1, -1])); assert.deepEqual([m.level(4), m.level(4 + 1 / FEED)], [1, 0])
  m.set('off'); m.push(Float32Array.from([1])); assert.equal(m.level(5), 0.5)       // sound that comes while off is not kept
  assert.throws(() => m.set('loud'))
})

const skip = noControllers || noDisplays
let runs
const music = () => runs ??= each(new URL('./display-jobs.js', import.meta.url), 'music', null, [displays.at(-1)]).then(r => r[0])

test('display 1.13 with controller 2.55: silent, it shows its battery picture; with a tone it goes into music mode and says so', { skip }, async () => {
  const r = await music()
  assert.equal(r.options & 2, 2)                             // the controller's message has "music spectrum on" as it comes from the factory
  assert.deepEqual([r.silent.music, r.silent.reply], [0, 0])
  assert.deepEqual([r.tone.music, r.tone.reply], [1, 200])
  assert.notDeepEqual(r.tone.rows, r.silent.rows)
})

test('the bars follow the pitch: 2 kHz stands further along the screen than 1 kHz; a tone of 0.1 % of the range is not heard', { skip }, async () => {
  const r = await music()
  assert.ok(r.high.peak > r.tone.peak + 3, `peaks at columns ${r.tone.peak} and ${r.high.peak}`)
  assert.deepEqual([r.faint.music, r.faint.reply], [0, 0])
})

test('the phone\'s command 7D with 0 takes the music bit out of the controller\'s message, and the tone then changes nothing', { skip }, async () => {
  const r = await music()
  assert.equal(r.off.options & 2, 0)
  assert.deepEqual([r.off.music, r.off.reply], [0, 0])
})
