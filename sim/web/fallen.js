// Draws a crash (engine/crash.js, engine/faller.js): where the tumbling wheel's parts and the falling rider's go, and what the camera
// looks at. What moves how comes from the engine; here it is only put on the figure that is drawn, with its own lengths of arms and legs.
// `crash` is what the worker sends in its state while the wheel is down.

import { joints, along } from './rider.js'
import { PEDAL, FOOT, SHOCK } from './model.js'
import { multiply, chain, translate, scale, turnX, turnY, turnZ, apply, identity } from './matrix.js'

const CENTRE = 0.56                                  // the weight's centre above the soles, as a part of the height (engine/rider.js)
const HINGE = FOOT - 0.07                            // where a pedal folds, out from the middle of the wheel
const HEAD = 0.13                                    // about half a helmet [m]

// The wheel's groups (model.js, pose) for a shell that may be turned any way, and the rider's one
export function groups({ crash, rise = 0 }, who) {
  const { axle, axes: [ahead, up, right], spin, rider } = crash, at = [...ahead, 0, ...up, 0, ...right, 0, ...axle, 1], shell = multiply(at, translate(0, rise, 0))
  const body = rider && who ? standing(rider, who) : identity()
  return { wheel: multiply(at, turnZ(-spin)), fork: at, shell, spring: chain(at, translate(SHOCK.x, SHOCK.low, 0), scale(1, SHOCK.high - SHOCK.low + rise, 1)), feet: body, rider: body }
}

// The right or left limbs' joints of this rider, bent so, with the origin between the soles and the body upright: [x, y, z] of each,
// and how far the shin is turned. side: -1 left, 1 right
export function limbs(who, bends, side) {
  const j = joints(who), k = (side + 1) / 2, long = (a, b) => Math.hypot(...a.map((v, i) => v - b[i])), here = ([x, y, z]) => [x, y, side * z]
  const from = (a, length, turn, out = 0) => [a[0] + length * Math.sin(turn) * Math.cos(out), a[1] - length * Math.cos(turn) * Math.cos(out), a[2] + side * length * Math.sin(out)]
  const thigh = bends.hip[k], shin = thigh - bends.knee[k], arm = bends.shoulder[k], fore = arm + bends.elbow[k], out = bends.out[k]
  const hip = here(j.hip), knee = from(hip, long(j.hip, j.knee), thigh, 0.12), ankle = from(knee, long(j.knee, j.ankle), shin, 0.02)
  const shoulder = here(j.shoulder), elbow = from(shoulder, long(j.shoulder, j.elbow), arm, out), wrist = from(elbow, long(j.elbow, j.wrist), fore, out / 2), hand = from(wrist, 0.17 * j.tall, fore, out / 2)
  return { hip, knee, ankle, shoulder, elbow, wrist, hand, shin }
}

// How far a lying body's toes point away: not at all under a standing one
const pointed = rider => 0.7 * Math.min(1, Math.abs(Math.sin(rider.tilt)))

// Where a fallen rider's body is: tipped over towards where it falls, turned about its own long axis, and just as high that its lowest
// point is where the engine has it
function standing(rider, who) {
  const [x, , z] = rider.place, high = CENTRE * who.height
  const turn = chain(turnY(-rider.toward), turnZ(-rider.tilt), turnY(rider.toward), turnY(-rider.heading - rider.roll), translate(0, -high, 0))
  let low = 0
  const reach = (point, thick) => { low = Math.min(low, apply(turn, point)[1] - thick) }
  const { thick, girth, broad, tall } = joints(who), h = who.height
  for (const side of [-1, 1]) {
    const l = limbs(who, rider.bends, side), sole = l.shin - pointed(rider), toe = [l.ankle[0] + 0.14 * Math.cos(sole) + 0.08 * Math.sin(sole), l.ankle[1] + 0.14 * Math.sin(sole) - 0.08 * Math.cos(sole), l.ankle[2]]
    reach(toe, 0); reach([l.ankle[0] - 0.09 * Math.cos(sole) + 0.08 * Math.sin(sole), l.ankle[1] - 0.09 * Math.sin(sole) - 0.08 * Math.cos(sole), l.ankle[2]], 0)
    reach(l.knee, thick.knee); reach(l.elbow, thick.elbow); reach(l.hand, 0.015)
    reach([0, 0.52 * h, side * 0.07 * broad], 0.11 * girth); reach([0, 0.75 * h, side * 0.07 * broad], 0.115 * girth)
  }
  reach([0.015 * tall, h - 0.115, 0], HEAD)
  return multiply(translate(x, rider.ground + rider.low - low, z), turn)
}

// Put the parts of this list where the crash has them: the limbs bent, the pedals folded. Their first places are kept, as crouch.js does
export function arrange(parts, crash, who) {
  const { rider, folds } = crash, both = rider && who ? [limbs(who, rider.bends, -1), limbs(who, rider.bends, 1)] : null
  for (const part of parts) {
    const side = part.name.startsWith('left') ? -1 : part.name.startsWith('right') ? 1 : 0, k = (side + 1) / 2
    if (!side) continue
    part.first ??= part.place
    if (part.group === 'shell' && part.name.endsWith('pedal')) {
      const y = PEDAL - 0.011
      part.place = chain(translate(0, y, side * HINGE), turnX(-side * folds[k]), translate(0, -y, -side * HINGE), part.first); continue
    }
    if (!both || (part.group !== 'rider' && part.group !== 'feet')) continue
    const l = both[k], what = part.name.slice(part.name.indexOf(' ') + 1), { ankle } = joints(who)
    if (part.group === 'feet') part.place = chain(translate(...l.ankle), turnZ(l.shin - pointed(rider)), translate(-ankle[0], -ankle[1], -side * ankle[2]), part.first)
    else if (what === 'shin') part.place = along(l.ankle, l.knee)
    else if (what === 'thigh') part.place = along(l.knee, l.hip)
    else if (what === 'upper arm') part.place = along(l.shoulder, l.elbow)
    else if (what === 'forearm') part.place = along(l.elbow, l.wrist)
    else if (what === 'hand') part.place = along(l.wrist, l.hand)
    else if (what === 'thumb') part.place = chain(along(l.wrist, l.hand), translate(0.026, 0.03, 0), turnZ(-0.45))
  }
}

// Put every part back where it was drawn, once the wheel is up again
export function restored(parts) { for (const part of parts) if (part.first) part.place = part.first }

// What the camera looks at: between the wheel and the rider, further off as they part, and the wheel alone when it goes on far without the rider; from the side it had when the fall began; a little lower
// as they go down. alone: the wheel only
export function watched({ crash }, alone = false) {
  const { axle, rider, heading } = crash, there = rider && !alone ? rider.place : axle, apart = Math.hypot(there[0] - axle[0], there[2] - axle[2])
  const far = Math.min(1, Math.max(0, (apart - 6) / 8)), part = (1 - far * far * (3 - 2 * far)) / 2          // the rider's part of it: half up to 6 m, none from 14 m on
  return { x: axle[0] + (there[0] - axle[0]) * part, z: axle[2] + (there[2] - axle[2]) * part, heading, further: 1.8 * part * Math.min(apart, 8), lower: alone ? 0 : 0.4 * Math.min(1, crash.time) }
}

// Where the soft shadows are, [x, z] each: under the wheel, and under the rider
export const shadows = ({ crash: { axle, rider } }) => [[axle[0], axle[2]], rider ? [rider.place[0], rider.place[2]] : null]

