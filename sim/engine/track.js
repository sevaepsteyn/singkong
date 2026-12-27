// The dirt road beside the paved one: its shape, in numbers only. dirt.js rides it, web/scene.js draws it.
//
// x: metres ahead of the start, along both roads. z: metres to the right of the paved road's middle line.
// On it lies a series of obstacles, each size a bump and then a jump, from the smallest to one size past the first that
// throws the rider off; then the series starts again, for ever, ahead and behind. How the last size was found, and at which
// speed: "The dirt road" in docs/simulator.md, checked by test/dirtride.test.js.
//
//   bump   a rounded hump: size x (1 - cos) / 2, 1 m long and four times its height more
//   jump   a ramp that curves up over its first half and then rises 1 in 3 (18 degrees) to a lip, with a drop behind it:
//          a face of 45 degrees, down to the level road
//
// The shapes are made up. To the right of it, for as far as anyone rides, is the desert (desert.js); to the left of the paved road, grass and hills (hills.js).

import { S16 } from './motor.js'
import { EDGE, SOFT, bed, bog } from './desert.js'
import { hills, held } from './hills.js'

export const PAVED = 3.2                             // the paved road and its edge reach this far to both sides of its middle [m]
export const DIRT = { middle: 8, half: 2, shoulder: 0.4 }                  // the dirt road's middle, half of its width, and the part of that where an obstacle runs out to nothing [m]
export const SIZES = [0.1, 0.22, 0.34, 0.46, 0.58, 0.7]                     // the heights in a series [m]
export const FIRST = 50                             // where the first series starts [m]
const GAP = 20, REST = 60                // from one obstacle's start to the next; and from the last one's to the next series [m]
const RISE = 0.33                                   // how steep a ramp is at its lip

// How long an obstacle is along the road [m]
const long = (kind, size) => kind === 'bump' ? 1 + 4 * size : size / (RISE * 0.75) + size

// The series: { kind, size [m], at: its start from the start of the series [m], long [m] }
export const SERIES = SIZES.flatMap(size => ['bump', 'jump'].map(kind => ({ kind, size, long: long(kind, size) }))).map((o, k) => ({ ...o, at: k * GAP }))
export const PERIOD = (SERIES.length - 1) * GAP + REST                     // metres from one series' start to the next

// An obstacle's height [m] this far [m] after its start
export function shape({ kind, size, long }, d) {
  if (d <= 0 || d >= long) return 0
  if (kind === 'bump') return size * (1 - Math.cos(2 * Math.PI * d / long)) / 2
  const ramp = long - size
  if (d > ramp) return long - d
  return d < ramp / 2 ? RISE * d * d / ramp : RISE * (d - ramp / 4)
}

// The place x counted from the start of its series, from 0 to PERIOD
const within = x => ((x - FIRST) % PERIOD + PERIOD) % PERIOD

// The obstacle at x, or the last one before it within the series, with where it starts now: { kind, size, long, start }
export function obstacle(x) {
  const o = SERIES[Math.min(SERIES.length - 1, Math.floor(within(x) / GAP))]
  return { ...o, start: FIRST + Math.floor((x - FIRST) / PERIOD) * PERIOD + o.at }
}

// The dirt's own height at x, on the flat middle of the track [m]
export function profile(x) { const o = obstacle(x); return shape(o, x - o.start) }

// Where the bottom of a wheel of this radius [m] is as it rolls along `profile`: a round wheel does not reach into a corner, and it
// rolls over an edge. A table every `step` metres over one series; between its points a smooth curve, so that the slope does not jump
function rolled(radius, step = 0.01) {
  const count = Math.round(PERIOD / step), table = new Float64Array(count), reach = Math.floor(radius / step)
  const sink = Array.from({ length: 2 * reach + 1 }, (_, k) => radius - Math.sqrt(radius * radius - ((k - reach) * step) ** 2))
  for (const o of SERIES) for (let i = Math.floor((o.at - radius) / step); i <= (o.at + o.long + radius) / step; i++) {
    let high = 0
    for (let k = -reach; k <= reach; k++) high = Math.max(high, shape(o, (i + k) * step - o.at) - sink[k + reach])
    table[(i + count) % count] = high
  }
  return x => {
    const at = within(x) / step, i = Math.floor(at), t = at - i, p = k => table[(i + k + count) % count]
    const a = p(-1), b = p(0), c = p(1), d = p(2), one = (c - a) / 2, two = a - 2.5 * b + 2 * c - d / 2, three = (d - a) / 2 + 1.5 * (b - c)
    return [b + t * (one + t * (two + t * three)), (one + t * (2 * two + 3 * t * three)) / step]
  }
}

// How much of an obstacle's height there is at z, from 1 on the track's flat middle to 0 at its edge, and how fast that changes
export function across(z) {
  const out = z - DIRT.middle, t = (DIRT.half - Math.abs(out)) / DIRT.shoulder
  if (t >= 1) return [1, 0]
  if (t <= 0) return [0, 0]
  return [t * t * (3 - 2 * t), -Math.sign(out) * 6 * t * (1 - t) / DIRT.shoulder]
}

// The dirt road, the desert to its right and the grass and hills to the left of the paved road, as dirt.js takes them: whether a place across is on any of them; the height [m] of a wheel's lowest point at x, z with
// the ground's slope ahead and to the right; the obstacle at x if the wheel is on it, or null; how much more the ground there holds
// a wheel back, as a part of the weight; and how soft a patch of sand the wheel is in, 0 to 1
export const track = {
  on: z => z > DIRT.middle - DIRT.half || z < -PAVED,
  ground(x, z) {
    if (z >= EDGE) return bed(x, z)
    if (z < -PAVED) return hills(x, z)
    table ??= rolled(S16.radius)
    const [side, turn] = across(z)
    if (!side) return [0, 0, 0]
    const [high, rise] = table(x)
    return [high * side, rise * side, high * turn]
  },
  over(x, z = DIRT.middle) { const o = obstacle(x); return z < EDGE && z > 0 && x < o.start + o.long ? o : null },
  soft: z => z < -PAVED ? held(z) : z < EDGE ? 0 : SOFT,
  bog: (x, z) => z < EDGE ? 0 : bog(x, z)[0],
}
let table = null

// The ground's height under the wheel at x, z [m]: the paved road's own, given as road(x), the dirt's, the desert's, the hills', or flat grass
export const height = (x, z, road) => Math.abs(z) <= PAVED ? road(x) : track.on(z) ? track.ground(x, z)[0] : 0
