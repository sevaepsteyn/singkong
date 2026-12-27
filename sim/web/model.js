// What the wheel's drawing and the rider's drawing share: the sizes both stand on, the colours, how a part is written
// down, and where each group of parts is for a given state of the ride. The wheel's parts are in wheel.js, the rider's in
// rider.js; the 3D view and gltf.js take either list or both.
// Axes: x forward, y up, z to the rider's right. Lengths in metres.

import { limb } from './shapes.js'
import { chain, translate, scale, turnX, turnY, turnZ, identity, multiply, apply } from './matrix.js'
import { BODY } from '../engine/rider.js'

export const RADIUS = 0.229                          // the tyre's outside radius: the one KingSong's program works with
// The shell is drawn where it sits with the suspension pushed right in, because that is where `rise` counts from.
// REST: how far the suspension holds it above that with the average male at rest (linkage.js: 88 mm less 24.6 mm of sag with
// the 33 kg wheel). The average female, the page's default, stands 2 mm higher
export const REST = 0.063
export const PEDAL = BODY.pedal - REST               // the top of the pedals: at rest it is at the engine's height above the axle
export const FOOT = 0.195                            // the pedals' middles, out from the middle of the wheel
export const DISPLAY = [0.015, 0.38 - REST, 0.0035] // the display on top of the shell: its middle (x, y) and the distance between dots
// The slanted shock at the back: its lower end is on the fork at (x, low), and its upper end further forward on the shell at
// (top, high). With the two ends so, it shortens by about 6 cm over the 88 mm of travel; KingSong gives 51 mm for the real one
export const SHOCK = { x: -0.285, low: 0.139, top: -0.16, high: 0.285 - REST }
// How long the shock is and how far its top is turned forward [rad] with the shell held up this far [m]
export const shock = rise => { const along = SHOCK.top - SHOCK.x, up = SHOCK.high - SHOCK.low + rise; return { long: Math.hypot(along, up), slant: Math.atan2(along, up) } }
// Where the spring's group is on the fork: from the shock's lower end to its upper one, which the parts in it see as 0 to 1 along y
export const stretched = rise => { const { long, slant } = shock(rise); return chain(translate(SHOCK.x, SHOCK.low, 0), turnZ(-slant), scale(1, long, 1)) }

const COLOURS = {
  tyre: [0.05, 0.05, 0.06], rim: [0.7, 0.71, 0.74], black: [0.06, 0.06, 0.075], panel: [0.11, 0.11, 0.13], cap: [0.58, 0.58, 0.56], frame: [0.95, 0.42, 0.08],
  pedal: [0.1, 0.1, 0.12], steel: [0.45, 0.46, 0.5], strip: [0.25, 0.35, 1], screen: [0.02, 0.02, 0.03],
  light: [1, 0.95, 0.8], tail: [1, 0.15, 0.1], knob: [0.8, 0.08, 0.06], suit: [0.2, 0.42, 0.75], trousers: [0.16, 0.17, 0.25], skin: [0.87, 0.68, 0.55], helmet: [0.96, 0.96, 0.92], shoe: [0.1, 0.1, 0.12], sole: [0.82, 0.82, 0.8],
}

// One part: a name, a shape, a colour, the group it moves with, and where it sits in that group. Groups: 'wheel' turns
// with the tyre; 'fork' tilts with the pitch and stays on the axle; 'shell' also rides up and down on the suspension;
// 'spring' is stretched between the fork and the shell; 'feet' stand on the pedals and move with the shell; 'rider' also leans
export const part = (name, group, shape, colour, place = identity(), glow = 0) => ({ name, group, shape, colour: COLOURS[colour], place, glow })

// A limb from one point to another in the x-y plane, at a distance z from the middle
export function between(name, group, colour, radius, from, to, z) {
  const dx = to[0] - from[0], dy = to[1] - from[1], length = Math.hypot(dx, dy)
  return part(name, group, limb(radius, length), colour, chain(translate(from[0], from[1], z), turnZ(-Math.atan2(dx, dy))))
}

// Where each group is for a state of the ride. state: x, z (place on the ground), heading (turned to the right of +x),
// roll (leaning to the right), pitch (shell tilted forward), lean (the rider ahead of the shell), spin (the tyre's turning),
// all angles in radians; ground (the road's height under the tyre) and rise (how far the suspension holds the shell above
// its lowest place), in metres. Returns { wheel, fork, shell, spring, feet, rider }: one matrix for each group. The spring's
// parts are drawn one unit long, and its matrix stretches them to the shock's length now
export function pose({ x = 0, z = 0, heading = 0, roll = 0, pitch = 0, lean = 0, spin = 0, ground = 0, rise = 0 } = {}) {
  // the tyre touches the ground at (x, 0, z); leaning sideways turns everything about that point
  const axle = chain(translate(x, ground, z), turnY(-heading), turnX(roll), translate(0, RADIUS, 0))
  const fork = chain(axle, turnZ(-pitch)), shell = chain(fork, translate(0, rise, 0))
  const feet = chain(shell, translate(0, PEDAL, 0))
  return { wheel: chain(axle, turnZ(-spin)), fork, shell, feet, rider: chain(feet, turnZ(-lean)),
    spring: chain(fork, stretched(rise)) }
}

// Where the middle of the soft shadow is on the ground, [x, z]: a little off to one side of an upright wheel, under the
// middle of one that leans over or lies down, and further back under a shell that rests on its stand
export function shadow({ x = 0, z = 0, heading = 0, roll = 0, pitch = 0 }) {
  const tall = Math.cos(roll), aside = Math.sin(roll) * 0.35, along = Math.sin(pitch) * 0.2 * tall
  return [x + 0.15 * tall - Math.sin(heading) * aside + Math.cos(heading) * along, z - 0.2 * tall + Math.cos(heading) * aside + Math.sin(heading) * along]
}

const LIE = 1.5                                      // how far over a fallen wheel is drawn [rad]: nearly flat, on the side of its shell
const HINGE = FOOT - 0.07                            // where a pedal folds, out from the middle of the wheel: its inner edge
const fell = state => state.roll < 0 ? -1 : 1        // the side a fallen wheel lies on: 1 its right, also if it went straight over forwards
const lifts = new WeakMap()                          // for each list of parts: how far each way of lying has to be lifted

const folded = new WeakMap()                         // for each list of parts: the same list with pedals folded, once made

// The parts as they are drawn in this state. On its stand the wheel has both pedals folded up against the shell. Fallen, it has the
// one under it folded, as the road would push it: with that pedal out, the wheel would lie on the pedal's tip with its tyre 20 cm
// in the air. Otherwise a wheel keeps its own list
export function toppled(state, list) {
  const sides = state.fallen ? [fell(state)] : state.parked ? [-1, 1] : null
  if (!sides) return list
  if (!folded.has(list)) folded.set(list, new Map())
  const known = folded.get(list), key = sides.join()
  if (!known.has(key)) {
    const y = PEDAL - 0.011, names = sides.map(side => side < 0 ? 'left pedal' : 'right pedal')
    known.set(key, list.map(p => {
      const side = sides[names.indexOf(p.name)]
      return side ? { ...p, place: chain(translate(0, y, side * HINGE), turnX(-side * Math.PI / 2), translate(0, -y, -side * HINGE), p.place) } : p
    }))
  }
  return known.get(key)
}

// How a fallen wheel is drawn: lying on its side on the road, whichever way it fell. It lies to the side it leaned to
// (to the right if it went straight over forwards), not tilted forward, and lifted so that its lowest point is on the
// road: turned about the tyre's contact alone, the shell would be under it. list: the wheel's parts, to find that lowest
// point; it is found once for each side and suspension height. A wheel that has not fallen is given back as it is
export function lying(state, list) {
  if (!state.fallen) return state
  const side = fell(state), rise = state.rise ?? 0, key = `${side} ${Math.round(rise * 1000)}`
  if (!lifts.has(list)) lifts.set(list, new Map())
  const known = lifts.get(list)
  if (!known.has(key)) {
    const groups = pose({ roll: side * LIE, rise }); let lowest = 0
    for (const p of toppled(state, list)) {
      const at = multiply(groups[p.group], p.place), all = p.shape.positions
      for (let i = 0; i < all.length; i += 3) lowest = Math.min(lowest, apply(at, [all[i], all[i + 1], all[i + 2]])[1])
    }
    known.set(key, -lowest)
  }
  return { ...state, roll: side * LIE, pitch: 0, lean: 0, ground: (state.ground ?? 0) + known.get(key) }
}
