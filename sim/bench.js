// Measures how fast the simulator runs a ride, with the same set-up as the browser's worker (sim/web/worker.js): the chip,
// the display, a pack on each battery line, the motor, the wheel, a rider and the suspension. It runs as it is in Node
// (sim/bench.mjs) and in a browser's worker (sim/web/bench.html). The ride is always the same, so the state at its end
// must not change when the simulator is made faster.
import { Board, factory } from './engine/board.js'
import { Motor, Battery, S16 } from './engine/motor.js'
import { Drive } from './engine/drive.js'
import { Wheel, RIDDEN } from './engine/wheel.js'
import { Display, connect as show } from './engine/display.js'
import { Pack, connect as plug } from './engine/pack.js'
import { Suspension, SPRUNG, ROADS } from './engine/suspension.js'

// Seconds on the wall clock
const wall = () => performance.now() / 1000

// Make a new chip from a controller file, switch it on and ride for this many seconds. Returns the times and the end state.
// now: gives the time in seconds; the wall clock unless another is given, such as the processor time this program used
export function bench(image, seconds = 20, now = wall) {
  // Time one call
  const timed = run => { const began = now(); run(); return now() - began }

  // A new chip, as the worker makes it: calibrate, switch off, switch on, take a serial number
  let made
  const making = timed(() => { made = factory(image) })

  // Power-on with the display, the packs, the motor, the wheel and the suspension
  const board = new Board(made.flash), wheel = new Wheel(RIDDEN), suspension = new Suspension(SPRUNG), road = ROADS.smooth
  show(board, new Display({}))
  for (const line of [3, 4]) plug(board, line, new Pack({}))
  new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel })
  suspension.settle()
  wheel.held = true; board.button(true); board.run(1.5); board.button(false); board.run(2.5); wheel.held = false

  // The ride, 20 ms at a time as in the worker: lean 3 degrees forward, then 3 back, a quarter of the time each, and again
  const core = board.machine.core, from = core.steps, turns = Math.round(seconds * 50)
  let worst = 0
  const riding = timed(() => {
    for (let i = 0; i < turns; i++) {
      wheel.lean = (Math.floor(i / (turns / 4)) % 2 ? -3 : 3) * Math.PI / 180
      const before = wheel.place[0]
      const took = timed(() => {
        board.run(0.02)
        for (let k = 1; k <= 20; k++) suspension.step(0.001, road(before + (wheel.place[0] - before) * k / 20))
      })
      if (took > worst) worst = took
    }
  })
  const steps = core.steps - from
  return { seconds, making, riding, worst, steps, speed: seconds / riding, rate: steps / riding,
    end: { kmh: wheel.velocity * 3.6, metres: wheel.place[0], pitch: wheel.pitch, fallen: wheel.fallen } }
}

// The result in words, one line each
export function report(r) {
  return [
    `a new chip made in ${r.making.toFixed(1)} s`,
    `ride of ${r.seconds} s took ${r.riding.toFixed(2)} s: ${r.speed.toFixed(2)} x real time, ${(r.rate / 1e6).toFixed(1)} million instructions a second`,
    `20 ms of the ride took ${(r.riding / r.seconds * 20).toFixed(1)} ms on average, ${(r.worst * 1000).toFixed(1)} ms at worst`,
    `at the end: ${r.end.kmh.toFixed(6)} km/h, ${r.end.metres.toFixed(6)} m, pitch ${r.end.pitch.toFixed(9)}, ${r.steps} instructions${r.end.fallen ? ', fallen' : ''}`,
  ]
}
