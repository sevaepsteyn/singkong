// The wheel as solid parts: our own drawing, made to look like KingSong's S16 Pro from KingSong's public pictures of it
// and the figures KingSong gives (a 16 x 3.0 tyre, 88 mm of suspension travel, a linkage and a spring at the back):
// docs/simulator.md says which pictures. Nothing was traced or copied, no model or drawing of KingSong's was used, and
// the sizes are judged by eye against the tyre, not measured. KingSong's name and marks are left off.
// This is the source of the model file models/s16-pro.gltf: change it here, then run `node sim/web/models/build.mjs`.
// Axes and groups: see model.js. Heights are written as they are with a rider at rest; `down` takes REST off them.

import { box, cylinder, ring, limb, prism, arc, coil } from './shapes.js'
import { chain, translate, turnX, turnZ } from './matrix.js'
import { part, between, RADIUS, PEDAL, FOOT, DISPLAY, SHOCK, REST } from './model.js'

const TUBE = 0.038                                   // half the width of a 3.0 inch tyre [m]

// A place in the shell, given by its height at rest
const down = (x, y, z) => translate(x, y - REST, z)

// The same part on both sides: make(side, z) for 'left' (z = -1) and 'right' (z = 1)
const both = make => [make('left', -1), make('right', 1)]

// The wheel's parts. The view changes the colours of the strips and lights as it draws
export function wheelParts() {
  const panel = prism([[-0.13, -0.06], [0.13, -0.06], [0.135, 0.33], [-0.13, 0.33]], 0.055)
  const cap = prism([[-0.13, 0.33], [0.135, 0.33], [0.105, 0.4], [-0.13, 0.4]], 0.06)
  const strip = box(0.262, 0.01, 0.006), leg = box(0.035, 0.44, 0.05), post = box(0.03, 0.4, 0.04), lamp = box(0.012, 0.034, 0.03)
  const housing = box(0.03, 0.12, 0.046), pedal = box(0.24, 0.022, 0.14), speaker = cylinder(0.038, 0.014), slider = limb(0.012, 0.3)
  const rail = box(0.14, 0.012, 0.012)
  return [
    // what turns: the tyre, the rim and the motor, with spokes so that the turning shows
    part('tyre', 'wheel', ring(RADIUS - TUBE, TUBE), 'tyre'),
    part('rim', 'wheel', cylinder(0.172, 0.05), 'rim'),
    part('motor', 'wheel', cylinder(0.15, 0.066), 'black'),
    ...[0, 1, 2, 3, 4].map(k => part(`spoke ${k + 1}`, 'wheel', box(0.28, 0.02, 0.072), 'rim', turnZ(k * Math.PI / 5))),
    // what stays on the axle: the axle, the slide rails, and the arms to the lower end of the shock
    part('axle', 'fork', cylinder(0.022, 0.125), 'steel'),
    ...both((side, z) => part(`${side} slider`, 'fork', slider, 'steel', translate(0, 0, z * 0.054))),
    ...both((side, z) => between(`${side} arm`, 'fork', 'frame', 0.008, [0, 0], [SHOCK.x, SHOCK.low], z * 0.054)),
    part('shock mount', 'fork', limb(0.01, 0.108), 'steel', chain(translate(SHOCK.x, SHOCK.low, -0.054), turnX(Math.PI / 2))),
    part('shock body', 'fork', limb(0.018, 0.09), 'black', translate(SHOCK.x, SHOCK.low, 0)),
    // the spring, drawn one unit long: the pose stretches it between the fork and the shell
    part('spring', 'spring', coil(0.03, 0.008, 6, 1), 'rim'),
    // what rides on the suspension: the battery boxes beside the tyre with their caps and light strips
    ...both((side, z) => part(`${side} battery box`, 'shell', panel, 'panel', down(0, 0, z * 0.095))),
    ...both((side, z) => part(`${side} cap`, 'shell', cap, 'cap', down(0, 0, z * 0.095))),
    ...both((side, z) => part(`${side} strip`, 'shell', strip, 'strip', down(0.0025, 0.33, z * 0.127), 1)),
    ...both((side, z) => part(`${side} speaker`, 'shell', speaker, 'steel', down(-0.075, 0.05, z * 0.1245))),
    // the top, with the display and the handle
    part('top', 'shell', prism([[-0.14, 0.4], [0.105, 0.4], [0.085, 0.425], [-0.13, 0.425]], 0.245), 'black', down(0, 0, 0)),
    part('display', 'shell', box(0.064, 0.004, 0.064), 'screen', translate(DISPLAY[0], DISPLAY[1], 0)),
    part('handle', 'shell', box(0.012, 0.012, 0.132), 'black', down(0.056, 0.437, 0)),
    ...both((side, z) => part(`${side} handle rail`, 'shell', rail, 'black', down(-0.02, 0.437, z * 0.06))),
    // the frame: a leg each side at the front with two lamps on it, a bar across the top, a post each side at the back
    ...both((side, z) => part(`${side} leg`, 'shell', leg, 'frame', down(0.145, 0.15, z * 0.085))),
    ...both((side, z) => part(`${side} post`, 'shell', post, 'frame', down(-0.143, 0.17, z * 0.085))),
    part('front bar', 'shell', limb(0.015, 0.19), 'frame', chain(down(0.163, 0.392, -0.095), turnX(Math.PI / 2))),
    part('rear bridge', 'shell', box(0.14, 0.025, 0.17), 'frame', down(-0.2, 0.385, 0)),
    part('shock rod', 'shell', limb(0.008, 0.16), 'steel', translate(SHOCK.x, SHOCK.high - 0.16, 0)),
    ...both((side, z) => part(`${side} lamp housing`, 'shell', housing, 'black', down(0.17, 0.2, z * 0.085))),
    ...both((side, z) => part(`${side} upper headlight`, 'shell', lamp, 'light', down(0.188, 0.222, z * 0.085), 1)),
    ...both((side, z) => part(`${side} lower headlight`, 'shell', lamp, 'light', down(0.188, 0.178, z * 0.085), 1)),
    part('tail light', 'shell', box(0.012, 0.03, 0.13), 'tail', down(-0.274, 0.385, 0), 1),
    // the mudguard over the tyre, round the axle when the suspension is pushed right in, and the pedals
    part('mudguard', 'shell', arc(RADIUS + 0.016, RADIUS + 0.029, 0.2, 3.75, 0.084), 'black'),
    ...both((side, z) => part(`${side} pedal`, 'shell', pedal, 'pedal', translate(0.005, PEDAL - 0.011, z * FOOT))),
  ]
}
