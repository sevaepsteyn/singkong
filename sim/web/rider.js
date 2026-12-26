// The rider as solid parts: a figure standing on the pedals. Axes and groups: see model.js.

import { box, limb, ball } from './shapes.js'
import { chain, translate, scale } from './matrix.js'
import { part, between, FOOT } from './model.js'

const HIP = 0.86, SHOULDER = 1.42                    // the rider's joints, above the pedal

// The rider's parts, all in the group 'rider'
export function riderParts() {
  const list = []
  // the rider stands on the pedals with knees a little bent; the origin of the group is the middle of the pedal line
  for (const [side, z] of [['left', -FOOT], ['right', FOOT]]) {
    list.push(part(`${side} shoe`, 'rider', box(0.27, 0.07, 0.1), 'shoe', translate(0.02, 0.045, z)))
    list.push(between(`${side} shin`, 'rider', 'trousers', 0.05, [-0.02, 0.09], [0.05, 0.47], z * 0.95))
    list.push(between(`${side} thigh`, 'rider', 'trousers', 0.065, [0.05, 0.47], [-0.02, HIP], z * 0.75))
    list.push(between(`${side} upper arm`, 'rider', 'suit', 0.042, [0, SHOULDER - 0.03], [0.03, SHOULDER - 0.31], z * 1.45))
    list.push(between(`${side} forearm`, 'rider', 'suit', 0.036, [0.03, SHOULDER - 0.31], [0.13, SHOULDER - 0.55], z * 1.5))
  }
  list.push(part('hips', 'rider', box(0.17, 0.16, 0.3), 'trousers', translate(-0.02, HIP + 0.04, 0)))
  list.push(part('chest', 'rider', limb(0.125, SHOULDER - HIP - 0.2), 'suit', chain(translate(-0.02, HIP + 0.14, 0), scale(0.85, 1, 1.35))))
  list.push(part('neck', 'rider', limb(0.045, 0.08), 'skin', translate(0, SHOULDER + 0.03, 0)))
  list.push(part('head', 'rider', ball(0.1), 'skin', translate(0.01, SHOULDER + 0.2, 0)))
  list.push(part('helmet', 'rider', ball(0.118), 'helmet', chain(translate(0, SHOULDER + 0.235, 0), scale(1.08, 0.82, 1))))
  return list
}
