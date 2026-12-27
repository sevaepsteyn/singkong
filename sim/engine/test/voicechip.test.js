// The voice chip's stand-in (voicechip.js): it reads a message's number off two pins of the display's chip. First with pulses made here by
// hand, from the pulse train the display program 1.13 makes (read, 08006f24): enable high, then three times number x 2 ms high and as long low,
// then enable low. Then on KingSong's own programs: what the chip hears is what the controller put into its message.
// The second part needs the controller and display files. Run: node --test sim/engine/test/voicechip.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { VoiceChip } from '../voicechip.js'
import { skip as noControllers, each } from './versions.js'
import { files as displays, chosen, skip as noDisplays } from './display-jobs.js'

const JOBS = new URL('./display-jobs.js', import.meta.url), skip = noControllers || noDisplays

// A chip and a hand on its two pins: play([[high ms, low ms], ...]) with the enable pin held high around the pulses
function bench() {
  let now = 0
  const heard = [], chip = new VoiceChip(() => now, number => heard.push(number))
  const wait = ms => { now += ms / 1000 }
  return { chip, heard, wait, play(pulses, { enabled = true } = {}) { if (enabled) chip.enable(1); for (const [high, low] of pulses) { chip.data(1); wait(high); chip.data(0); wait(low) } if (enabled) chip.enable(0); wait(20) } }
}
const train = number => [0, 1, 2].map(() => [number * 2, number * 2])

test('a train of three equal pulses is the number of 2 ms steps in one, and is counted when the enable pin falls', () => {
  const { chip, heard, play } = bench()
  assert.deepEqual([chip.number, chip.count, chip.unclear], [0, 0, 0])
  for (const number of [1, 6, 11, 24, 42]) play(train(number))
  assert.deepEqual(heard, [1, 6, 11, 24, 42]); assert.deepEqual([chip.number, chip.count, chip.unclear], [42, 5, 0])
  play(train(11)); play(train(11)); assert.deepEqual([chip.number, chip.count], [11, 7], 'the same number again is a message again')
})

test('what is not three equal pulses of whole steps is no message: it is counted as unclear, and the last number stays', () => {
  const { chip, heard, play } = bench(); play(train(8))
  play([[16, 16], [16, 16]]); play([[16, 16], [16, 16], [12, 12]]); play([...train(8), [16, 16]]); play([]); play([[17, 17], [17, 17], [17, 17]])
  assert.deepEqual(heard, [8]); assert.deepEqual([chip.number, chip.count, chip.unclear], [8, 1, 5])
  play([[16.3, 16], [15.8, 16], [16, 16]]); assert.equal(chip.count, 2, 'half a millisecond of room')
})

test('without the enable pin the pulses are nobody\'s', () => {
  const { chip, play } = bench(); play(train(8), { enabled: false }); assert.deepEqual([chip.count, chip.unclear], [0, 0])
})

test('controller 2.55 and the display program: the numbers read off the pins are the numbers in the controller\'s messages, and none is missed', { skip }, async () => {
  for (const r of await each(JOBS, 'spoken', {}, chosen)) {
    assert.deepEqual(r.heard, r.sent, `${r.version}`); assert.equal(r.unclear, 0)
    // switched on (1), then three short presses of the power button: light on, half, off (docs/controller/reference.md, "The headlight")
    assert.deepEqual(r.heard, [1, 23, 23, 24], `${r.version}`)
    // the pulses follow the message within one wait of the display's voice task and its passes: well under a tenth of a second and the train itself
    assert.ok(r.late.every(ms => ms > 0 && ms < 100), `${r.late}`)
  }
})

test('every display version sends its numbers the same way', { skip: noDisplays }, async () => {
  for (const r of await each(JOBS, 'pulsed', { numbers: [6, 11, 24] }, displays)) assert.deepEqual([r.heard, r.unclear], [[6, 11, 24], 0], `${r.version}`)
})
