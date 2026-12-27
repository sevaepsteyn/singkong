// A finding from docs/controller/reference.md, "How fast the tilt-back goes away": at a standstill KingSong's program takes
// slow turning for the gyroscope's drift, so pedals that come level slowly leave it with a wrong angle.
// Needs the controller file 2.55. Run: node --test sim/engine/test/drift.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { files, version, without } from './versions.js'
import { prepared } from './made.js'
import { Board } from '../board.js'

// What the program has learnt as drift for pitch, in degrees a second (65.5 = 1), after `seconds` of turning forward at `rate`.
// The accelerometer shows 20 degrees throughout, so that the motor does not start. 20007828 holds the drift times 5,000
function learnt(rate, seconds) {
  const board = new Board(prepared(files.find(f => version(f) === 255)).flash)
  board.sensor.accel = [Math.sin(Math.PI / 9), 0, Math.cos(Math.PI / 9)]
  board.button(true); board.run(1.5); board.button(false); board.run(1.5)
  board.sensor.gyro = [0, -rate, 0]; board.run(seconds)
  return Math.abs(board.machine.core.read32(0x20007828) | 0) / 5000 / 65.5
}

test('at a standstill slow turning is learnt as drift, over about 50 s; faster than 7.6 degrees a second is not', { skip: without(255, files) }, () => {
  const expected = 0.5 * (1 - Math.exp(-10 / 50)), slow = learnt(0.5, 10)
  assert.ok(Math.abs(slow - expected) < 0.02, `${slow} degrees a second, not ${expected}`)
  assert.ok(learnt(9, 5) < 0.02)
})
