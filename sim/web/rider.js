// The rider as solid parts: a figure standing on the pedals, made for a height, a weight and a build. Axes and groups: see
// model.js. All of it is made up and judged by eye: the proportions, the stance (knees a little bent, arms hanging loose)
// and the scaling, which is
//   heights and lengths  with the rider's height;
//   thicknesses          with the square root of the weight for each metre of height, so that the figure holds about as much as it weighs;
//   widths               halfway between the two, since bones do not grow with weight; a waist grows faster than a chest.
// The feet are a group of their own: they stay flat on the pedals while the rest leans about them.

import { box, limb, loft, arc } from './shapes.js'
import { chain, translate, turnX, turnZ } from './matrix.js'
import { part, FOOT } from './model.js'
import { RIDERS } from '../engine/rider.js'

const DRAWN = 1.75, GIRTH = 80 / 1.75                // the rider whose sizes are written below: a height [m], and a weight for each metre of it [kg/m]
const SHELL = 0.13                                   // half the wheel's width between the legs, with its light strips [m]

// The two builds. Heights are parts of the rider's height; other sizes are in metres for the rider above.
// shoulder and hip: how far out those joints are. The rings of the shirt and the trousers: [height, half depth, half width]
const BUILDS = {
  male: {
    shoulder: 0.196, hip: 0.088, arm: 0.049, thigh: 0.08, neck: 0.056,
    trousers: [[0.455, 0.085, 0.13], [0.48, 0.112, 0.16], [0.52, 0.12, 0.166], [0.56, 0.114, 0.16], [0.6, 0.106, 0.15]],
    shirt: [[0.565, 0.119, 0.166], [0.61, 0.112, 0.156], [0.66, 0.114, 0.16], [0.71, 0.122, 0.175], [0.76, 0.124, 0.188], [0.79, 0.112, 0.19], [0.815, 0.09, 0.168], [0.833, 0.067, 0.11], [0.845, 0.052, 0.062]],
  },
  female: {
    shoulder: 0.166, hip: 0.094, arm: 0.041, thigh: 0.087, neck: 0.046,
    trousers: [[0.45, 0.09, 0.145], [0.475, 0.12, 0.182], [0.51, 0.13, 0.194], [0.55, 0.12, 0.178], [0.59, 0.104, 0.148], [0.62, 0.096, 0.134]],
    shirt: [[0.59, 0.109, 0.156], [0.62, 0.1, 0.139], [0.65, 0.099, 0.137], [0.69, 0.113, 0.147], [0.725, 0.13, 0.157], [0.755, 0.122, 0.159], [0.785, 0.1, 0.155], [0.81, 0.08, 0.135], [0.83, 0.057, 0.088], [0.843, 0.044, 0.052]],
  },
}
// The head from the chin up, the helmet on it, and a shoe from the sole up: [height, half depth, half width, how far forward], in metres
const HEAD = [[0, 0.03, 0.026, 0.028], [0.015, 0.056, 0.044, 0.02], [0.05, 0.078, 0.061, 0.01], [0.1, 0.092, 0.073, 0], [0.145, 0.097, 0.077, -0.004], [0.185, 0.085, 0.067, -0.004], [0.21, 0.058, 0.046, -0.004], [0.223, 0.028, 0.022, -0.004], [0.226, 0.005, 0.004, -0.004]]
const HELMET = [[0.128, 0.114, 0.091, -0.008], [0.15, 0.117, 0.094, -0.008], [0.19, 0.107, 0.086, -0.01], [0.222, 0.082, 0.066, -0.01], [0.243, 0.048, 0.039, -0.01], [0.251, 0.012, 0.01, -0.01]]
const SHOE = [[0.012, 0.136, 0.047, 0.01], [0.03, 0.135, 0.049, 0.01], [0.048, 0.122, 0.047, 0.002], [0.068, 0.092, 0.044, -0.02], [0.09, 0.06, 0.043, -0.045], [0.112, 0.053, 0.042, -0.05]]
const SOLE = [[0, 0.138, 0.048, 0.01], [0.004, 0.143, 0.052, 0.01], [0.018, 0.143, 0.052, 0.01], [0.022, 0.138, 0.049, 0.01]]
const HAND = [[0, 0.02, 0.015], [0.03, 0.034, 0.017], [0.075, 0.041, 0.016], [0.12, 0.034, 0.013], [0.155, 0.024, 0.01, 0.003], [0.17, 0.01, 0.006, 0.004]]
const CROWN = HEAD.at(-1)[0]

// How high the top of the bare head is above the pedals for this rider [m]: the rider's height. The knees take a little
// off it and the soles add about as much
export const crown = rider => rider.height

// Whose figure is drawn in this state: the rider on the wheel, or null for nobody. After a fall the rider is off the wheel,
// until it is stood up again, and off it while it rests on its stand (`aboard` false: worker.js); a rider with no mass is no rider
export const aboard = (state, rider) => state.fallen || state.aboard === false || !rider.mass ? null : rider

// The turn that lays the y axis along the way from one point to another, starting at the first
function along(from, to) {
  const [x, y, z] = to.map((v, k) => v - from[k])
  return chain(translate(...from), turnZ(-Math.atan2(x, y)), turnX(Math.asin(z / Math.hypot(x, y, z))))
}
// A limb between two joints, with its thickness at each
const bone = (name, colour, from, to, start, end = start) => part(name, 'rider', limb(start, Math.hypot(...to.map((v, k) => v - from[k])), 14, 4, end), colour, along(from, to))

// Where the joints of the right side are for this rider, [x, y, z] above the middle of the pedal line, and how thick the
// limbs are there: { ankle, knee, hip, shoulder, elbow, wrist, thick }. The left side is the same with z turned over
export function joints(rider) {
  const build = BUILDS[rider.build] ?? BUILDS.male, tall = rider.height / DRAWN, girth = Math.sqrt(rider.mass / rider.height / GIRTH), broad = Math.sqrt(tall * girth)
  const thick = { ankle: 0.036 * girth, knee: 0.054 * girth, thigh: build.thigh * girth, arm: build.arm * girth, elbow: 0.86 * build.arm * girth, wrist: 0.62 * build.arm * girth }
  const at = (x, y, z) => [x * tall, y * rider.height, z]
  const hip = at(-0.05, 0.505, build.hip * broad), shoulder = at(-0.018, 0.795, build.shoulder * broad)
  // the legs go down outside the wheel: the knees as far out as the feet, or further if the thighs need the room
  const above = Math.max(0, (0.475 - 0.28 * rider.height) / ((0.505 - 0.28) * rider.height))      // how far up the thigh the wheel's top is, 0.475 m above the pedals
  const knee = at(0.05, 0.28, Math.max(FOOT, SHELL + thick.knee, (SHELL + thick.knee + (thick.thigh - thick.knee) * above - hip[2] * above) / (1 - above) - 0.01))
  // the arms hang clear of the hips
  const side = Math.max(...build.trousers.map(ring => ring[2])) * broad
  const elbow = at(-0.035, 0.625, Math.max(shoulder[2] + 0.025 * tall, side + thick.elbow)), wrist = at(0.055, 0.49, Math.max(elbow[2], side + thick.wrist + 0.012))
  return { ankle: at(-0.05, 0.05, FOOT), knee, hip, shoulder, elbow, wrist, thick, tall, girth, broad, build }
}

// The rider's parts: the shoes in the group 'feet', the rest in 'rider'. Both have their origin in the middle of the pedal
// line. rider: { height [m], mass [kg], build: 'female' or 'male' }. A rider with no mass is no rider: no parts
export function riderParts(rider = RIDERS[0]) {
  if (!rider.mass) return []
  const { ankle, knee, hip, shoulder, elbow, wrist, thick, tall, girth, broad, build } = joints(rider), list = []
  const small = 0.5 + 0.5 * tall                                       // heads, hands and feet differ less from one rider to another than heights do
  const grown = (rings, long, deep, wide) => rings.map(([y, d, w, x = 0]) => [y * long, d * deep, w * wide, x * deep])
  // a waist grows faster than a chest: up to a third more of the growth, most at 0.62 of the height
  const clothed = rings => rings.map(([y, d, w]) => { const waist = 1 + 0.35 * Math.max(0, 1 - Math.abs(y - 0.62) / 0.1); return [y * rider.height, d * girth ** waist, w * broad ** waist, (-0.05 + 0.032 * (y - 0.505) / 0.29) * tall] })
  const shoe = loft(grown(SHOE, small, small, small)), sole = loft(grown(SOLE, small, small, small)), hand = loft(grown(HAND, small, small, small * Math.sqrt(girth)), 12), thumb = limb(0.011 * small, 0.055 * small, 8, 3, 0.009 * small)
  for (const [side, z] of [['left', -1], ['right', 1]]) {
    const here = ([x, y, out]) => [x, y, z * out]
    list.push(part(`${side} shoe`, 'feet', shoe, 'shoe', translate(0, 0, z * FOOT)), part(`${side} sole`, 'feet', sole, 'sole', translate(0, 0, z * FOOT)))
    list.push(bone(`${side} shin`, 'trousers', here(ankle), here(knee), thick.ankle, thick.knee))
    list.push(bone(`${side} thigh`, 'trousers', here(knee), here(hip), thick.knee, thick.thigh))
    list.push(bone(`${side} upper arm`, 'suit', here(shoulder), here(elbow), thick.arm, thick.elbow))
    list.push(bone(`${side} forearm`, 'skin', here(elbow), here(wrist), 0.92 * thick.elbow, thick.wrist))
    // the hand goes on from the forearm, hanging a little straighter, the thumb forward
    const hold = along(here(wrist), here([wrist[0] + 0.03 * tall, wrist[1] - 0.17 * tall, wrist[2]]))
    list.push(part(`${side} hand`, 'rider', hand, 'skin', hold))
    list.push(part(`${side} thumb`, 'rider', thumb, 'skin', chain(hold, translate(0.026 * small, 0.03 * small, 0), turnZ(-0.45))))
  }
  list.push(part('hips', 'rider', loft(clothed(build.trousers)), 'trousers'), part('chest', 'rider', loft(clothed(build.shirt)), 'suit'))
  // the head, its top at the rider's height, a little ahead of the shoulders
  const chin = translate(0.012 * tall, rider.height - CROWN * small, 0), [, base] = clothed(build.shirt).at(-1), neck = build.neck * Math.sqrt(girth)
  list.push(bone('neck', 'skin', [-0.014 * tall, 0.83 * rider.height, 0], [0.004 * tall, rider.height - (CROWN - 0.05) * small, 0], Math.min(neck, base * 1.1), neck * 0.92))
  list.push(part('head', 'rider', loft(grown(HEAD, small, small, small)), 'skin', chin))
  list.push(part('glasses', 'rider', arc(0.082 * small, 0.098 * small, -0.85, 0.85, 0.028 * small, 12), 'black', chain(chin, translate(0.001, 0.103 * small, 0), turnX(-Math.PI / 2))))
  list.push(part('helmet', 'rider', loft(grown(HELMET, small, small, small)), 'helmet', chin))
  list.push(part('helmet peak', 'rider', box(0.05 * small, 0.009 * small, 0.11 * small), 'black', chain(chin, translate(0.115 * small, 0.136 * small, 0), turnZ(-0.15))))
  // the strap: from the helmet past the cheeks to under the chin
  for (const [side, z] of [['left', -1], ['right', 1]]) list.push(part(`${side} strap`, 'rider', limb(0.005 * small, 0.15 * small, 6, 2), 'black', chain(chin, along([0.026 * small, -0.004 * small, z * 0.02 * small], [0.004 * small, 0.13 * small, z * 0.08 * small]))))
  return list
}
