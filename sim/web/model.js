// The wheel and its rider as solid parts, and where each part is for a given state of the ride. Our own drawing of an
// electric unicycle of the S16 Pro's size, made of simple shapes; it is not a copy of KingSong's design.
// Used by the 3D view, and by gltf.js to save the same model as a file for other programs.
// Axes: x forward, y up, z to the rider's right. Lengths in metres.

import { box, cylinder, ring, limb, ball } from './shapes.js'
import { chain, translate, turnX, turnY, turnZ, scale, identity } from './matrix.js'

export const RADIUS = 0.229                          // the tyre's outside radius: the one KingSong's program works with
const PEDAL = -0.085, FOOT = 0.165                   // pedals: below the axle, and out from the middle
export const DISPLAY = [0.112, 0.382, 0.0035]        // the display on top of the shell: its middle (x, y) and the distance between dots
const HIP = 0.86, SHOULDER = 1.42                    // the rider's joints, above the pedal

const COLOURS = {
  tyre: [0.07, 0.07, 0.09], rim: [0.55, 0.57, 0.62], shell: [0.13, 0.14, 0.2], trim: [0.98, 0.45, 0.2], pedal: [0.3, 0.31, 0.36],
  strip: [0.25, 0.35, 1], screen: [0.02, 0.02, 0.03],
  light: [1, 0.95, 0.8], tail: [1, 0.15, 0.1], suit: [0.2, 0.42, 0.75], trousers: [0.16, 0.17, 0.25], skin: [0.87, 0.68, 0.55], helmet: [0.96, 0.96, 0.92], shoe: [0.1, 0.1, 0.12],
}

// One part: a name, a shape, a colour, the group it moves with, and where it sits in that group
const part = (name, group, shape, colour, place = identity(), glow = 0) => ({ name, group, shape, colour: COLOURS[colour], place, glow })

// A limb from one point to another in the x-y plane, at a distance z from the middle
function between(name, group, colour, radius, from, to, z) {
  const dx = to[0] - from[0], dy = to[1] - from[1], length = Math.hypot(dx, dy)
  return part(name, group, limb(radius, length), colour, chain(translate(from[0], from[1], z), turnZ(-Math.atan2(dx, dy))))
}

// The parts. Groups: 'wheel' turns with the tyre; 'fork' tilts with the pitch and stays on the axle; 'shell' also rides
// up and down on the suspension; 'rider' also leans. The view changes the colours of the strips and lights as it draws
export function parts() {
  const list = [
    part('tyre', 'wheel', ring(RADIUS - 0.042, 0.042), 'tyre'),
    part('rim', 'wheel', cylinder(0.155, 0.075), 'rim'),
    ...[0, 1, 2, 3, 4].map(k => part(`spoke ${k + 1}`, 'wheel', box(0.3, 0.035, 0.085), 'trim', turnZ(k * Math.PI / 5))),
    part('body', 'shell', box(0.4, 0.3, 0.19), 'shell', translate(0, 0.17, 0)),
    part('top', 'shell', box(0.3, 0.06, 0.15), 'shell', translate(0, 0.35, 0)),
    part('handle', 'shell', box(0.2, 0.025, 0.05), 'trim', translate(0, 0.4, 0)),
    part('left side', 'shell', box(0.34, 0.26, 0.02), 'shell', translate(0, 0.02, -0.105)),
    part('right side', 'shell', box(0.34, 0.26, 0.02), 'shell', translate(0, 0.02, 0.105)),
    part('headlight', 'shell', box(0.02, 0.05, 0.12), 'light', translate(0.205, 0.22, 0), 1),
    part('tail light', 'shell', box(0.02, 0.04, 0.12), 'tail', translate(-0.205, 0.22, 0), 1),
    part('left strip', 'shell', box(0.36, 0.014, 0.01), 'strip', translate(0, 0.27, -0.101), 1),
    part('right strip', 'shell', box(0.36, 0.014, 0.01), 'strip', translate(0, 0.27, 0.101), 1),
    part('display', 'shell', box(0.064, 0.004, 0.064), 'screen', translate(DISPLAY[0], DISPLAY[1], 0)),
    part('left slider', 'fork', limb(0.014, 0.3), 'rim', translate(0, 0, -0.127)),
    part('right slider', 'fork', limb(0.014, 0.3), 'rim', translate(0, 0, 0.127)),
    part('left pedal', 'shell', box(0.25, 0.02, 0.13), 'pedal', translate(0, PEDAL, -FOOT)),
    part('right pedal', 'shell', box(0.25, 0.02, 0.13), 'pedal', translate(0, PEDAL, FOOT)),
  ]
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

// Where each group is for a state of the ride. state: x, z (place on the ground), heading (turned to the right of +x),
// roll (leaning to the right), pitch (shell tilted forward), lean (the rider ahead of the shell), spin (the tyre's turning),
// all angles in radians; ground (the road's height under the tyre) and rise (how far the suspension holds the shell above
// its lowest place), in metres. Returns { wheel, fork, shell, rider }: one matrix for each group
export function pose({ x = 0, z = 0, heading = 0, roll = 0, pitch = 0, lean = 0, spin = 0, ground = 0, rise = 0 } = {}) {
  // the tyre touches the ground at (x, 0, z); leaning sideways turns everything about that point
  const axle = chain(translate(x, ground, z), turnY(-heading), turnX(roll), translate(0, RADIUS, 0))
  const fork = chain(axle, turnZ(-pitch)), shell = chain(fork, translate(0, rise, 0))
  return { wheel: chain(axle, turnZ(-spin)), fork, shell, rider: chain(shell, translate(0, PEDAL + 0.01, 0), turnZ(-lean)) }
}
