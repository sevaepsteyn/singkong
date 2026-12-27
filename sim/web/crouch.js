// Bends the drawn rider's knees as the rider's knees on the dirt road do (engine/knees.js): the hips and all above them go down or up,
// the feet stay on the pedals, and each knee goes where the shin and the thigh, as long as ever, still meet.

import { joints, along } from './rider.js'
import { multiply, translate } from './matrix.js'

const BACK = 0.35                                    // how far the hips go back for each metre down, to keep the weight over the feet: judged by eye

// Where the hip and the knee of the right side are with the hips this much lower [m]: { ankle, knee, hip }, as joints() has them
export function crouched(rider, down) {
  const { ankle, knee, hip } = joints(rider), away = (a, b) => Math.hypot(a[0] - b[0], a[1] - b[1])
  const shin = away(ankle, knee), thigh = away(knee, hip)
  let low = [hip[0] - BACK * Math.max(0, down), hip[1] - down, hip[2]]
  // no further from the ankle than the leg is long
  const far = away(ankle, low), most = (shin + thigh) * 0.9999
  if (far > most) low = [ankle[0] + (low[0] - ankle[0]) * most / far, ankle[1] + (low[1] - ankle[1]) * most / far, hip[2]]
  // two circles about the ankle and the hip, seen from the side: the knee is where they meet ahead of the leg
  const line = away(ankle, low), x = (low[0] - ankle[0]) / line, y = (low[1] - ankle[1]) / line
  const up = (line * line + shin * shin - thigh * thigh) / (2 * line), out = Math.sqrt(Math.max(0, shin * shin - up * up))
  return { ankle, knee: [ankle[0] + x * up + y * out, ankle[1] + y * up - x * out, knee[2]], hip: low }
}

// Put the rider's parts of this list where they belong with the hips this much lower [m]. The parts' first places are kept, so that it can be called
// for every picture; with 0 everything is back where it was drawn
export function crouch(parts, rider, down) {
  const legs = down ? crouched(rider, down) : null, { hip } = joints(rider)
  for (const part of parts) {
    if (part.group !== 'rider') continue
    part.first ??= part.place
    if (!legs) { part.place = part.first; continue }
    const side = part.name.startsWith('left') ? -1 : 1, here = ([x, y, z]) => [x, y, z * side]
    part.place = part.name.endsWith('shin') ? along(here(legs.ankle), here(legs.knee)) : part.name.endsWith('thigh') ? along(here(legs.knee), here(legs.hip))
      : multiply(translate(legs.hip[0] - hip[0], legs.hip[1] - hip[1], 0), part.first)
  }
}
