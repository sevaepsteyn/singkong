// The land beside the roads, as shapes for the scene: the desert and the hills in the very heights the wheel rides on (engine/desert.js, engine/hills.js), and what lies or grows
// about: stones and bushes on the sand, tufts on the grass. They are for the eye only: the wheel rides through them.
//
// Everything is made for a square round the wheel and made anew when the wheel comes into the next one. Where things are depends on the place alone, so
// nothing moves then. The sand is one sheet, and so are the hills: corners every half metre near the wheel, further and further apart away from it.

import { EDGE, LEVEL, desert } from '../engine/desert.js'
import { START, hills as hilly } from '../engine/hills.js'
import { PAVED, DIRT } from '../engine/track.js'

export const GRID = 8                                // the size of those squares, and the widest step between corners [m]

// The middle of the square that x, z is in
export const middle = (x, z) => [x, z].map(v => Math.floor(v / GRID) * GRID + GRID / 2)

// How far from the middle the sheet's lines are: each [until, step] in metres. Every line lies on a multiple of its step, so it does not wander
// (the hills finer: a mogul is a few metres long)
const spread = steps => { const away = [0]; for (const [until, step] of steps) while (away.at(-1) < until) away.push(away.at(-1) + step); return at => [...away.slice(1).map(d => at - d).reverse(), ...away.map(d => at + d)] }
const lines = spread([[12, 0.5], [20, 1], [36, 2], [68, 4], [132, 8]]), finer = spread([[12, 0.5], [44, 1], [68, 2], [100, 4], [132, 8]])

// The sheet of sand round this middle: { positions, normals, indices }, or null if none of it is near
export function sand(x, z) {
  return sheet(lines(x), [EDGE, ...lines(z).filter(v => v > EDGE)], desert)
}

// The same of the hills on the left
export function hills(x, z) { return sheet(finer(x), [...finer(z).filter(v => v < START), START], hilly) }

// A sheet with corners where these lines along and across the road cross, as high as `ground` says; null if it has no width
function sheet(along, across, ground) {
  if (across.length < 2) return null
  const count = along.length * across.length, positions = new Float32Array(count * 3), normals = new Float32Array(count * 3), indices = new Uint16Array((along.length - 1) * (across.length - 1) * 6)
  let p = 0, i = 0
  for (const a of along) for (const c of across) {
    const [high, ahead, right] = ground(a, c), size = Math.hypot(ahead, 1, right)
    positions[p] = a; positions[p + 1] = high; positions[p + 2] = c
    normals[p] = -ahead / size; normals[p + 1] = 1 / size; normals[p + 2] = -right / size; p += 3
  }
  for (let r = 0; r < along.length - 1; r++) for (let k = 0; k < across.length - 1; k++) {
    const a = r * across.length + k, b = a + across.length
    indices[i] = a; indices[i + 1] = a + 1; indices[i + 2] = b; indices[i + 3] = b; indices[i + 4] = a + 1; indices[i + 5] = b + 1; i += 6
  }
  return { positions, normals, indices }
}

// A number from 0 to 1 that belongs to a cell of the ground and to `which`: always the same, and like chance
function chance(i, j, which) {
  let h = Math.imul(i, 374761393) ^ Math.imul(j, 668265263) ^ Math.imul(which + 1, 1274126177)
  h = Math.imul(h ^ h >>> 13, 1274126177); return ((h ^ h >>> 16) >>> 0) / 4294967296
}

// Things strewn about: one in some cells of this size within `reach` of the middle, each made by add(x, z, dice), where dice(k) is its own chance
function strewn(at, cell, reach, part, allowed, add) {
  const [i0, j0] = at.map(v => Math.floor((v - reach) / cell)), n = Math.ceil(2 * reach / cell), p = [], q = [], t = []
  for (let i = i0; i <= i0 + n; i++) for (let j = j0; j <= j0 + n; j++) {
    const dice = k => chance(i, j, k); if (dice(0) > part) continue
    const x = (i + dice(1)) * cell, z = (j + dice(2)) * cell; if (!allowed(z)) continue
    const first = p.length / 3, made = add(x, z, dice)
    for (const [place, out] of made.corners) { p.push(...place); q.push(...out) }
    for (const k of made.triangles) t.push(first + k)
  }
  return { positions: new Float32Array(p), normals: new Float32Array(q), indices: new Uint16Array(t) }
}

// Tufts of three blades on both sides of the paved road and on the hills. They are lit like the ground they stand on, so their directions are the ground's
const green = z => z < -PAVED - 0.6 || z > PAVED + 0.6 && z < DIRT.middle - DIRT.half - 0.6
export const grass = (x, z) => strewn([x, z], 0.9, 26, 0.75, green, (x, z, dice) => {
  const corners = [], triangles = [], [y, ahead, right] = hilly(x, z), size = Math.hypot(ahead, 1, right), up = [-ahead / size, 1 / size, -right / size]
  for (let k = 0; k < 3; k++) {
    const way = (dice(3) + k / 3) * 2 * Math.PI, high = 0.08 + 0.12 * dice(4 + k), c = Math.cos(way), s = Math.sin(way), n = corners.length
    corners.push([[x - 0.025 * s, y - 0.02, z + 0.025 * c], up], [[x + 0.025 * s, y - 0.02, z - 0.025 * c], up], [[x + 0.08 * c, y + high, z + 0.08 * s], up]); triangles.push(n, n + 1, n + 2)
  }
  return { corners, triangles }
})

// A lump: a ring of six corners in the sand and a top, for a stone; bent out and higher, for a bush
const sandy = z => z > LEVEL + 1
const lump = (x, z, wide, high, dice) => {
  const ground = desert(x, z)[0], corners = [], triangles = []
  for (let k = 0; k < 6; k++) { const a = k / 6 * 2 * Math.PI + dice(4), r = wide * (0.75 + 0.5 * dice(5 + k)), c = Math.cos(a), s = Math.sin(a); corners.push([[x + r * c, ground - 0.03, z + r * s], [0.8 * c, 0.6, 0.8 * s]], [[x + 0.7 * r * c, ground + high * (0.6 + 0.3 * dice(11 + k)), z + 0.7 * r * s], [0.5 * c, 0.86, 0.5 * s]]) }
  corners.push([[x, ground + high, z], [0, 1, 0]])
  for (let k = 0; k < 6; k++) { const a = 2 * k, b = 2 * ((k + 1) % 6); triangles.push(a, a + 1, b, b, a + 1, b + 1, a + 1, 12, b + 1) }
  return { corners, triangles }
}
export const stones = (x, z) => strewn([x, z], 3, 40, 0.22, sandy, (x, z, dice) => lump(x, z, 0.05 + 0.14 * dice(3) ** 3, 0.04 + 0.1 * dice(3) ** 3, dice))
// A bush: thin twigs out of one spot, dry
export const bushes = (x, z) => strewn([x, z], 9, 80, 0.3, sandy, (x, z, dice) => {
  const ground = desert(x, z)[0], corners = [], triangles = [], size = 0.35 + 0.35 * dice(3)
  for (let k = 0; k < 14; k++) {
    const way = (k + dice(4 + k)) / 14 * 2 * Math.PI, up = 0.35 + 0.65 * dice(20 + k), c = Math.cos(way), s = Math.sin(way), out = size * 0.8 * (1.1 - up), n = corners.length
    corners.push([[x - 0.02 * s, ground - 0.02, z + 0.02 * c], [0, 1, 0]], [[x + 0.02 * s, ground - 0.02, z - 0.02 * c], [0, 1, 0]], [[x + out * c - 0.05 * s, ground + size * up, z + out * s + 0.05 * c], [0, 1, 0]], [[x + out * c + 0.05 * s, ground + size * up * 0.9, z + out * s - 0.05 * c], [0, 1, 0]])
    triangles.push(n, n + 1, n + 2, n + 1, n + 3, n + 2)
  }
  return { corners, triangles }
})
