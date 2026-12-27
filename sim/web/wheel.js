// The wheel as solid parts: our own drawing, made to look like KingSong's S16 Pro from KingSong's public pictures of it, the
// drawings in its manual, and the figures KingSong gives (a 16 x 3.0 tyre, 88 mm of suspension travel, a linkage and a spring
// at the back): docs/simulator.md says which pictures, and what is guessed. Nothing was traced or copied, no model or drawing
// of KingSong's was used, and the sizes are judged by eye against the tyre, not measured on a wheel. KingSong's name and marks are left off.
// This is the source of the model file models/s16-pro.gltf: change it here, then run `node sim/web/models/build.mjs`.
// Axes and groups: see model.js. Heights are written as they are with a rider at rest; `down` takes REST off them.
// Each part is one drawing call, so small things that always go together are merged into one.

import { box, cylinder, ring, limb, prism, arc, coil, taper, merge } from './shapes.js'
import { chain, translate, turnX, turnY, turnZ } from './matrix.js'
import { STAND } from '../engine/wheel.js'
import { part, between, shock, RADIUS, PEDAL, FOOT, DISPLAY, SHOCK, REST } from './model.js'

const TUBE = 0.038                                   // half the width of a 3.0 inch tyre [m]
const PARKED = 0.0824                                // how far up the shell is on the stand, with nobody on it [m]: only the stand's foot is drawn for it

// A place in the shell, given by its height at rest
const down = (x, y, z) => translate(x, y - REST, z)

// The same part on both sides: make(side, z) for 'left' (z = -1) and 'right' (z = 1)
const both = make => [make('left', -1), make('right', 1)]

// The tyre's shoulder blocks, a row on each side, set half a step apart. They stay inside the tyre's radius
function tread(count = 36) {
  const block = box(0.012, 0.018, 0.016), list = []
  for (const z of [-1, 1]) for (let k = 0; k < count; k++)
    list.push([block, chain(turnZ((k + (z > 0 ? 0.5 : 0)) / count * 2 * Math.PI), translate(RADIUS - 0.0075, 0, z * 0.022))])
  return merge(list)
}

// The holes of a speaker's grille: small dark plates, one in the middle and two rings of them
function holes() {
  const hole = box(0.0065, 0.0065, 0.001), list = [[hole, translate(0, 0, 0)]]
  for (const [r, count] of [[0.0145, 6], [0.029, 12]]) for (let k = 0; k < count; k++) list.push([hole, translate(r * Math.cos(k / count * 2 * Math.PI), r * Math.sin(k / count * 2 * Math.PI), 0)])
  return merge(list)
}

// A plate with round ends, standing up and facing forward (a lamp's housing)
function upright(high, wide, deep) {
  const r = wide / 2, h = high / 2 - r, outline = []
  for (const [up, from] of [[h, 0], [-h, Math.PI]]) for (let k = 0; k <= 6; k++) outline.push([r * Math.cos(from + k * Math.PI / 6), up + r * Math.sin(from + k * Math.PI / 6)])
  return prism(outline, deep)
}

// The wheel's parts. The view changes the colours of the strips and lights as it draws
export function wheelParts() {
  // the battery box and its cap from the side: the cap runs on to the back past the box
  const panel = prism([[-0.088, -0.03], [0.115, -0.04], [0.115, 0.232], [-0.09, 0.235]], 0.046)
  const cap = prism([[-0.09, 0.235], [0.115, 0.232], [0.115, 0.335], [-0.172, 0.32], [-0.168, 0.303]], 0.048)
  const cheek = prism([[-0.088, 0.01], [-0.088, 0.22], [-0.15, 0.142], [-0.178, 0.1], [-0.14, 0.052]], 0.04)
  const strip = box(0.284, 0.009, 0.005), leg = box(0.022, 0.385, 0.05), housing = upright(0.115, 0.044, 0.034), lamp = cylinder(0.0155, 0.006, 16)
  const pedal = box(0.24, 0.022, 0.14), hanger = box(0.12, 0.05, 0.028), speaker = cylinder(0.044, 0.02), grille = holes(), slider = limb(0.012, 0.3)
  const rail = box(0.012, 0.25, 0.014), bracket = prism([[0.137, 0.225], [0.2, 0.287], [0.197, 0.309], [0.137, 0.325]], 0.016), link = box(0.02, 1, 0.01)
  // the shock lies along the line between its two ends as that is at rest; the few degrees it turns more are not drawn on its solid parts
  const { slant } = shock(REST), low = chain(translate(SHOCK.x, SHOCK.low, 0), turnZ(-slant)), high = chain(translate(SHOCK.top, SHOCK.high, 0), turnZ(-slant))
  const deck = chain(down(0.12, 0.33, 0), turnZ(0.5)), ahead = turnY(Math.PI / 2), across = turnX(Math.PI / 2)
  // the stand: a foot whose sole is flat on the road when the shell leans back on it, behind the tyre, on an arm each side.
  // stood(behind, above): a place in the shell, given by where it is on the parked wheel, behind the tyre's contact and above the road
  const stood = (behind, above) => [-behind * Math.cos(STAND) - (RADIUS - above) * Math.sin(STAND), behind * Math.sin(STAND) - (RADIUS - above) * Math.cos(STAND) - PARKED]
  const foot = prism([stood(0.112, 0.018), stood(0.166, 0.025), stood(0.182, 0), stood(0.108, 0)], 0.14)
  return [
    // what turns: the tyre with its blocks, the rim and the motor, with spokes so that the turning shows
    part('tyre', 'wheel', ring(RADIUS - TUBE, TUBE), 'tyre'),
    part('tread', 'wheel', tread(), 'tyre'),
    part('rim', 'wheel', cylinder(0.172, 0.05), 'rim'),
    part('motor', 'wheel', cylinder(0.15, 0.066), 'black'),
    ...[0, 1, 2, 3, 4].map(k => part(`spoke ${k + 1}`, 'wheel', box(0.28, 0.02, 0.072), 'rim', turnZ(k * Math.PI / 5))),
    // what stays on the axle: the axle, the slide rails, the arms to the lower end of the shock with its body, and the rear mudguard
    part('axle', 'fork', cylinder(0.022, 0.125), 'steel'),
    ...both((side, z) => part(`${side} slider`, 'fork', slider, 'steel', translate(0, 0, z * 0.054))),
    ...both((side, z) => between(`${side} arm`, 'fork', 'frame', 0.008, [0, 0], [SHOCK.x, SHOCK.low], z * 0.054)),
    part('shock mount', 'fork', limb(0.01, 0.108), 'steel', chain(translate(SHOCK.x, SHOCK.low, -0.054), across)),
    part('shock body', 'fork', limb(0.017, 0.12), 'black', low),
    part('rear mudguard', 'fork', arc(RADIUS + 0.005, RADIUS + 0.012, 1.85, 3.1, 0.084), 'black'),
    // the spring between its two seats, the ring that sets its preload below, and a link each side. The pose stretches them
    // along the shock from its lower end (0) to its upper one (1)
    part('spring', 'spring', coil(0.024, 0.005, 6, 0.56), 'rim', translate(0, 0.32, 0)),
    part('shock seats', 'spring', merge([[cylinder(0.03, 0.035), chain(translate(0, 0.305, 0), across)], [cylinder(0.03, 0.025), chain(translate(0, 0.89, 0), across)]]), 'steel'),
    ...both((side, z) => part(`${side} link`, 'spring', link, 'frame', translate(0, 0.5, z * 0.046))),
    // what rides on the suspension: the battery boxes beside the tyre with their caps and light strips, the speakers behind them
    ...both((side, z) => part(`${side} battery box`, 'shell', panel, 'panel', down(0, 0, z * 0.085))),
    ...both((side, z) => part(`${side} cap`, 'shell', cap, 'cap', down(0, 0, z * 0.085))),
    ...both((side, z) => part(`${side} strip`, 'shell', strip, 'strip', chain(down(-0.0285, 0.322, z * 0.11), turnZ(0.052)), 1)),
    ...both((side, z) => part(`${side} cheek`, 'shell', cheek, 'black', down(0, 0, z * 0.083))),
    ...both((side, z) => part(`${side} speaker`, 'shell', speaker, 'steel', down(-0.132, 0.096, z * 0.104))),
    ...both((side, z) => part(`${side} speaker grille`, 'shell', grille, 'screen', down(-0.132, 0.096, z * 0.1143))),
    // the top, with the display, and the trolley handle folded down at the front with its two rails
    part('top', 'shell', taper([0.318, -0.172, 0.115, 0.106], [0.378, -0.06, 0.082, 0.064]), 'black', down(0, 0, 0)),
    // the display is larger than the real one on purpose, the owner's wish: it covers most of the flat top, to be read while riding
    part('display', 'shell', box(0.12, 0.004, 0.12), 'screen', translate(DISPLAY[0], DISPLAY[1], 0)),
    part('handle', 'shell', box(0.012, 0.014, 0.114), 'black', down(0.128, 0.36, 0)),
    ...both((side, z) => part(`${side} handle rail`, 'shell', rail, 'black', down(0.128, 0.235, z * 0.05))),
    // under the trolley handle: the power button between the two charger sockets
    part('button plate', 'shell', box(0.014, 0.034, 0.086), 'panel', deck),
    part('charger sockets', 'shell', merge([-1, 1].map(z => [cylinder(0.0095, 0.006, 16), chain(translate(0.008, 0, z * 0.028), ahead)])), 'steel', deck),
    part('socket holes', 'shell', merge([-1, 1].map(z => [cylinder(0.0065, 0.001, 12), chain(translate(0.0113, 0, z * 0.028), ahead)])), 'screen', deck),
    part('power button', 'shell', box(0.006, 0.012, 0.024), 'cap', chain(deck, translate(0.008, 0, 0))),
    // the frame: a leg each side at the front with its lamps, the front handle, and a bridge at the back that holds the shock
    ...both((side, z) => part(`${side} leg`, 'shell', leg, 'frame', down(0.126, 0.142, z * 0.085))),
    ...both((side, z) => part(`${side} front bracket`, 'shell', bracket, 'frame', down(0, 0, z * 0.09))),
    part('front bar', 'shell', limb(0.011, 0.18), 'frame', chain(down(0.195, 0.298, -0.09), across)),
    part('rear bridge', 'shell', box(0.05, 0.03, 0.124), 'frame', down(-0.145, 0.308, 0)),
    part('shock pin', 'shell', limb(0.009, 0.108), 'steel', chain(translate(SHOCK.top, SHOCK.high, -0.054), across)),
    part('shock rod', 'shell', limb(0.007, 0.155), 'steel', chain(high, translate(0, -0.155, 0))),
    part('rebound knob', 'shell', cylinder(0.009, 0.012, 12), 'knob', chain(high, translate(-0.02, -0.012, 0), ahead)),
    ...both((side, z) => part(`${side} lamp housing`, 'shell', housing, 'black', chain(down(0.155, 0.14, z * 0.079), ahead))),
    ...both((side, z) => part(`${side} upper headlight`, 'shell', lamp, 'light', chain(down(0.173, 0.161, z * 0.079), ahead), 1)),
    ...both((side, z) => part(`${side} lower headlight`, 'shell', lamp, 'light', chain(down(0.173, 0.119, z * 0.079), ahead), 1)),
    part('tail light', 'shell', box(0.008, 0.016, 0.11), 'tail', down(-0.173, 0.308, 0), 1),
    // the lift switch, at the rear edge of the roof, where a hand lifts the wheel
    part('lift switch', 'shell', box(0.016, 0.009, 0.036), 'steel', chain(down(-0.16, 0.328, 0), turnZ(0.49))),
    // the front mudguard over the tyre, round the axle when the suspension is pushed right in; the pedals and what they hang from; the stand
    part('mudguard', 'shell', arc(RADIUS + 0.016, RADIUS + 0.024, 0.85, 1.95, 0.084), 'black'),
    ...both((side, z) => part(`${side} hanger`, 'shell', hanger, 'black', translate(0.005, PEDAL + 0.002, z * 0.107))),
    ...both((side, z) => part(`${side} pedal`, 'shell', pedal, 'pedal', translate(0.005, PEDAL - 0.011, z * FOOT))),
    ...both((side, z) => between(`${side} stand arm`, 'shell', 'black', 0.009, [-0.05, PEDAL + 0.004], stood(0.14, 0.02), z * 0.075)),
    part('stand', 'shell', foot, 'steel'),
  ]
}
