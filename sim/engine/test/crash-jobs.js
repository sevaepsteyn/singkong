// A ride that ends in a crash, with KingSong's program on its chip: what the wheel does (crash.js) and what the program makes of it.
// Not a test itself: crashride.test.js uses it. Apart from jobs.js, so that a change to the crash calls only for its own tests.
import { Board } from '../board.js'
import { Motor, Battery, S16 } from '../motor.js'
import { Drive } from '../drive.js'
import { Wheel } from '../wheel.js'
import { Crash } from '../crash.js'
import { ridden, RIDERS, POISE } from '../rider.js'
import { prepared } from './made.js'
import { names, value, version } from './versions.js'

const DEGREES = 180 / Math.PI

// Ride up to this speed [km/h], then lean this far ahead of the vertical, or to the side [rad], until the wheel goes over, and on until it lies still,
// `after` seconds more. off: the rider is thrown off at that speed instead, and the wheel is upright. Returns a line of the true state and the program's own every 20 ms from the fall on: { time, driven, state, pitch and roll
// true and as the program has them [degrees; to the right positive], kmh over the ground, spin: the tyre's own speed [km/h], its: the program's, lying }
export function crashed(file, { kmh, lean = 0, tip = 0, off = false, after = 3 }) {
  const named = names(file), board = new Board(prepared(file).flash), v = name => value(board.machine, named, name), timer = board.machine.parts.timer1
  const wheel = new Wheel(ridden(RIDERS[0]).wheel); wheel.poise = POISE; wheel.crash = new Crash(); wheel.crash.who = RIDERS[0]
  new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel })
  wheel.held = true; board.button(true); board.run(1.5); board.button(false); board.run(2.5); wheel.held = false
  wheel.asked = 0.06; while (wheel.velocity * 3.6 < kmh && board.time < 60) board.run(0.02)
  if (off) { wheel.fallen = true; wheel.crash.begin(wheel, true) }
  wheel.asked = lean; wheel.tip = tip; for (let k = 0; k < 500 && !wheel.fallen; k++) board.run(0.02)
  const began = board.time, lines = []; let still = 0
  while (wheel.fallen && board.time < began + 40 && still < after) {
    lines.push({ time: board.time - began, driven: timer.drives(1) && timer.drives(2) && timer.drives(3), state: v('motionstep'), pitch: wheel.pitch * DEGREES, itsPitch: v('pintch') / 4096, roll: wheel.roll * DEGREES, itsRoll: -v('fus_roll') / 4096,
      kmh: wheel.velocity * 3.6, spin: wheel.speed * wheel.radius * 3.6, its: v('VehicleSpeed') / 1000, lying: wheel.crash.settled })
    if (wheel.crash.done) still += 0.02
    board.run(0.02)
  }
  return { version: version(file), fallen: wheel.fallen, story: wheel.fallen ? wheel.crash.story() : null, lines, halves: wheel.crash.halves, slid: wheel.crash.slid }
}
