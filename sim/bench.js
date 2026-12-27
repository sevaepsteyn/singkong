// Measures how fast the simulator runs a ride, with the same set-up as the browser's worker (sim/web/worker.js): the chip,
// the display, a pack on each battery line, the motor, the wheel, a rider and the suspension. It runs as it is in Node
// (sim/bench.mjs) and in a browser's worker (sim/web/bench.html). The ride is always the same, so the state at its end
// must not change when the simulator is made faster.
import { Board, factory } from './engine/board.js'
import { Motor, S16 } from './engine/motor.js'
import { Drive } from './engine/drive.js'
import { Wheel, RIDDEN } from './engine/wheel.js'
import { Display, connect as show } from './engine/display.js'
import { Pack, connect as plug } from './engine/pack.js'
import { Suspension, SPRUNG, ROADS } from './engine/suspension.js'
import { Rig } from './engine/rig.js'
import { attach } from './engine/displaychip.js'
import { realPack, join, pair, BEAT } from './engine/realpack.js'
import { Supply, halves } from './engine/supply.js'

// Seconds on the wall clock
const wall = () => performance.now() / 1000

// Make a new chip from a controller file, switch it on and ride for this many seconds. Returns the times and the end state.
// now: gives the time in seconds; the wall clock unless another is given, such as the processor time this program used.
// shows: a display file. With it KingSong's display program runs too, on its own chip in a rig, in place of our display model.
// packs: { image, below, beat }, a battery file and the bootloader. With them KingSong's battery program runs in both packs, each on its own chip,
// in place of our small packs; they have been on for 15 s when the wheel is switched on, and the motor's current comes from them.
// beat: how long the chips run before they hand over what they sent each other [s]
// options: for the display chip, as displaychip.js takes them: { quick: false } gives its strip timers an event for each period
export function bench(image, seconds = 20, now = wall, shows = null, options = undefined, packs = null) {
  // Time one call
  const timed = run => { const began = now(); run(); return now() - began }

  // A new chip, as the worker makes it: calibrate, switch off, switch on, take a serial number
  let made
  const making = timed(() => { made = factory(image) })

  // Power-on with the display, the packs, the motor, the wheel and the suspension
  const board = new Board(made.flash), wheel = new Wheel(RIDDEN), suspension = new Suspension(SPRUNG), road = ROADS.smooth
  const rig = shows || packs ? new Rig(packs ? { quantum: packs.beat ?? BEAT } : {}) : null
  if (rig) rig.add(board.machine)
  const real = shows && attach(rig, board, shows, options)
  if (!real) show(board, new Display({}))
  const run = time => { if (rig) rig.run(time); else board.run(time) }
  const batteries = []
  for (const line of [3, 4]) {
    if (!packs) { plug(board, line, new Pack({})); continue }
    const pack = realPack(packs.image, { below: packs.below }); pack.machine.run(15 * pack.machine.hz / pack.machine.cycles)
    join(rig, board, line, pack); batteries.push(pack)
  }
  if (packs) pair(rig, ...batteries)
  new Drive(board, { motor: new Motor(S16.motor), battery: new Supply(packs ? batteries : halves(), rig), load: wheel })
  suspension.settle()
  wheel.held = true; board.button(true); run(1.5); board.button(false); run(2.5); wheel.held = false

  // The ride, 20 ms at a time as in the worker: lean 3 degrees forward, then 3 back, a quarter of the time each, and again
  const core = board.machine.core, from = core.steps, turns = Math.round(seconds * 50)
  let worst = 0
  const riding = timed(() => {
    for (let i = 0; i < turns; i++) {
      wheel.lean = (Math.floor(i / (turns / 4)) % 2 ? -3 : 3) * Math.PI / 180
      const before = wheel.place[0]
      const took = timed(() => {
        run(0.02)
        for (let k = 1; k <= 20; k++) suspension.step(0.001, road(before + (wheel.place[0] - before) * k / 20))
      })
      if (took > worst) worst = took
    }
  })
  const packed = batteries.map(({ machine }) => [machine.core.steps, machine.slept])
  const steps = core.steps - from, picture = real?.picture()
  return { seconds, making, riding, worst, steps, speed: seconds / riding, rate: steps / riding,
    end: { kmh: wheel.velocity * 3.6, metres: wheel.place[0], pitch: wheel.pitch, fallen: wheel.fallen },
    // with the real display: its own instructions, how many dots are lit, how many frames each strip has taken
    display: real && { steps: real.machine.core.steps, lit: picture.rows.reduce((n, row) => n + row.toString(2).replace(/0/g, '').length, 0), frames: real.machine.strips.map(s => s.frames), supply: picture.supply },
    // with the real packs: the instructions each ran since its power-on, and how many of them were passed over in the idle loop
    packs: packs && packed }
}

// The result in words, one line each
export function report(r) {
  return [
    `a new chip made in ${r.making.toFixed(1)} s`,
    `ride of ${r.seconds} s took ${r.riding.toFixed(2)} s: ${r.speed.toFixed(2)} x real time, ${(r.rate / 1e6).toFixed(1)} million instructions a second`,
    `20 ms of the ride took ${(r.riding / r.seconds * 20).toFixed(1)} ms on average, ${(r.worst * 1000).toFixed(1)} ms at worst`,
    `at the end: ${r.end.kmh.toFixed(6)} km/h, ${r.end.metres.toFixed(6)} m, pitch ${r.end.pitch.toFixed(9)}, ${r.steps} instructions${r.end.fallen ? ', fallen' : ''}`,
    ...(r.display ? [`with KingSong's display program on a second chip: ${r.display.steps} instructions since power-on, supply ${r.display.supply ? 'on' : 'off'}, ${r.display.lit} dots lit, strip frames ${r.display.frames.join(' ')}`] : []),
    ...(r.packs ? [`with KingSong's battery program in both packs: ${r.packs.map(([steps, slept]) => `${steps} instructions since power-on, ${(100 * slept / steps).toFixed(1)}% of them idle`).join('; ')}`] : []),
  ]
}
