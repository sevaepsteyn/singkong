// The rider as solid parts: a figure standing on the pedals, made for a height and a weight. Axes and groups: see model.js.
// The scaling is simple and made up: every length along the body goes with the height, and every thickness with the
// square root of the weight for each metre of height. The stance is fixed: knees a little bent, arms down.

import { box, limb, ball } from './shapes.js'
import { chain, translate, scale } from './matrix.js'
import { part, between, FOOT } from './model.js'
import { RIDERS } from '../engine/rider.js'

const TALL = 1.72, HIP = 0.86, SHOULDER = 1.42       // the figure as first drawn: the top of its head and its joints, above the pedal [m]
const HEAD = 0.1                                     // the head's radius in that figure
const GIRTH = 80 / 1.75                              // the weight for each metre of height that the first figure's thickness stands for [kg/m]

// How high the top of the bare head is above the pedals for this rider [m]: the rider's height
export const crown = rider => (SHOULDER + 0.2 + HEAD) * rider.height / TALL

// Whose figure is drawn in this state: the rider on the wheel, or null for nobody. After a fall the rider is off the wheel,
// until it is stood up again, and off it while it rests on its stand (`aboard` false: worker.js); a rider with no mass is no rider
export const aboard = (state, rider) => state.fallen || state.aboard === false || !rider.mass ? null : rider

// The rider's parts, all in the group 'rider', whose origin is the middle of the pedal line. rider: { height [m], mass [kg] }.
// A rider with no mass is no rider: no parts
export function riderParts(rider = RIDERS[0]) {
  if (!rider.mass) return []
  const s = rider.height / TALL, g = Math.sqrt(rider.mass / rider.height / GIRTH)
  const at = (x, y) => [x * s, y * s], list = []
  for (const [side, z] of [['left', -FOOT], ['right', FOOT]]) {
    const arm = Math.sign(z) * 0.24 * g
    list.push(part(`${side} shoe`, 'rider', box(0.27 * s, 0.07 * s, 0.1 * g), 'shoe', translate(0.02 * s, 0.045 * s, z)))
    list.push(between(`${side} shin`, 'rider', 'trousers', 0.05 * g, at(-0.02, 0.09), at(0.05, 0.47), z * 0.95))
    list.push(between(`${side} thigh`, 'rider', 'trousers', 0.065 * g, at(0.05, 0.47), at(-0.02, HIP), z * 0.75))
    list.push(between(`${side} upper arm`, 'rider', 'suit', 0.042 * g, at(0, SHOULDER - 0.03), at(0.03, SHOULDER - 0.31), arm))
    list.push(between(`${side} forearm`, 'rider', 'suit', 0.036 * g, at(0.03, SHOULDER - 0.31), at(0.13, SHOULDER - 0.55), arm * 1.035))
  }
  list.push(part('hips', 'rider', box(0.17 * g, 0.16 * s, 0.3 * g), 'trousers', translate(-0.02 * s, (HIP + 0.04) * s, 0)))
  list.push(part('chest', 'rider', limb(0.125 * g, (SHOULDER - HIP - 0.2) * s), 'suit', chain(translate(-0.02 * s, (HIP + 0.14) * s, 0), scale(0.85, 1, 1.35))))
  list.push(part('neck', 'rider', limb(0.045 * g, 0.08 * s), 'skin', translate(0, (SHOULDER + 0.03) * s, 0)))
  list.push(part('head', 'rider', ball(HEAD * s), 'skin', translate(0.01 * s, (SHOULDER + 0.2) * s, 0)))
  list.push(part('helmet', 'rider', ball(0.118 * s), 'helmet', chain(translate(0, (SHOULDER + 0.235) * s, 0), scale(1.08, 0.82, 1))))
  return list
}
