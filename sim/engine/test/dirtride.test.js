// 2.55 carries the average female along the dirt road, over one whole series and into the next, at a steady 15 km/h: this is the run that the
// series' sizes come from. "Too big" is the first size at which the suspension, on KingSong's published figures, runs into its
// bottom stop. The series must end one size past the first that does it. Takes about a minute; run it through verify.py.
// Run: .venv/bin/python tools/verify.py dirtride
import test from 'node:test'
import assert from 'node:assert/strict'
import { files, image } from './versions.js'
import { Board, factory } from '../board.js'
import { Motor, Battery, S16 } from '../motor.js'
import { Drive } from '../drive.js'
import { Wheel } from '../wheel.js'
import { Dirt } from '../dirt.js'
import { track, SERIES, SIZES, DIRT } from '../track.js'
import { suspended } from '../linkage.js'
import { ridden, RIDERS } from '../rider.js'
import { Display, connect as show } from '../display.js'
import { Pack, connect as plug } from '../pack.js'

const file = files.findLast(f => f.includes('_v255')), KMH = 15

test('one series at 15 km/h: the wheel leaves the ground at each, stays up, and first reaches the stop one size before the last', { skip: !file && 'needs the controller file of 2.55' }, t => {
  const board = new Board(factory(image(file)).flash), rider = ridden(RIDERS[0]), wheel = new Wheel(rider.wheel), suspension = suspended(rider.carried)
  show(board, new Display({})); for (const line of [3, 4]) plug(board, line, new Pack({}))
  new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel })
  suspension.settle(); wheel.place = [0, DIRT.middle]; const dirt = wheel.terrain = new Dirt(suspension, track)
  wheel.held = true; board.button(true); board.run(1.5); board.button(false); board.run(2.5); wheel.held = false
  // a simple rider: leans towards 15 km/h, 7 degrees at most
  const met = []; let trim = 0, tilted = 0
  for (let k = 0; k < 90 * 50 && met.length < SERIES.length + 1; k++) {
    const short = KMH / 3.6 - wheel.velocity
    trim = Math.max(-0.1, Math.min(0.1, trim + short * 0.0002)); wheel.lean = Math.max(-0.12, Math.min(0.12, short * 0.05 + trim))
    board.run(0.02); assert.ok(!wheel.fallen, `down at ${wheel.place[0].toFixed(1)} m`)
    tilted = Math.max(tilted, Math.abs(wheel.pitch))
    if (dirt.last && dirt.last !== met.at(-1)) met.push(dirt.last)
  }
  for (const o of met) t.diagnostic(`${o.kind} ${(o.size * 100).toFixed(0)} cm at ${o.kmh.toFixed(1)} km/h: ${o.air.toFixed(2)} s and ${o.far.toFixed(2)} m in the air, down at ${o.down.toFixed(2)} m/s, ${(o.used * 1000).toFixed(0)} mm used, ${o.hits} hits`)
  assert.deepEqual(met.map(o => [o.kind, o.size]), [...SERIES, SERIES[0]].map(o => [o.kind, o.size]))          // and then from the smallest again
  assert.ok(met.every(o => Math.abs(o.kmh - KMH) < 2.1) && tilted < 0.3, `tilted ${tilted}`)
  const series = met.slice(0, SERIES.length), hard = SIZES.filter(size => series.some(o => o.size === size && o.hits))
  assert.deepEqual(hard, SIZES.slice(-2))                                                                       // too big, and one size past it
  assert.ok(series.every(o => o.air > 0.1 && o.air < 0.4)); assert.ok(series.at(-1).used === 0.088 && series.at(-1).hits === 1)
})
