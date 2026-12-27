// Simple solid shapes as triangles, for the wheel and the rider. Each is { positions, normals, indices }: three numbers a
// corner for the first two, three corners a triangle for the last. Axes: x forward, y up, z to the right.

import { apply } from './matrix.js'

const shape = (positions, normals, indices) => ({ positions: new Float32Array(positions), normals: new Float32Array(normals), indices: new Uint16Array(indices) })

// A box with its centre at the origin
export function box(long, high, wide) {
  const p = [], n = [], i = [], h = [long / 2, high / 2, wide / 2]
  for (let axis = 0; axis < 3; axis++) for (const side of [-1, 1]) {
    const a = (axis + 1) % 3, b = (axis + 2) % 3, first = p.length / 3
    for (const [u, v] of [[-1, -1], [1, -1], [1, 1], [-1, 1]]) {
      const corner = [0, 0, 0]; corner[axis] = side * h[axis]; corner[a] = u * h[a]; corner[b] = v * h[b]; p.push(...corner)
      const out = [0, 0, 0]; out[axis] = side; n.push(...out)
    }
    i.push(...(side > 0 ? [0, 1, 2, 0, 2, 3] : [0, 2, 1, 0, 3, 2]).map(k => first + k))
  }
  return shape(p, n, i)
}

// A surface made by turning an outline about an axis. outline: points [distance from the axis, place along it, and the
// outward direction there as two numbers]. axis: 'y' or 'z'. around: steps around the turn
function turned(outline, axis, around) {
  const p = [], n = [], i = [], rows = outline.length
  const place = (r, along, angle) => axis === 'y' ? [r * Math.cos(angle), along, r * Math.sin(angle)] : [r * Math.cos(angle), r * Math.sin(angle), along]
  for (let s = 0; s <= around; s++) {
    const angle = s / around * 2 * Math.PI
    for (const [r, along, nr, na] of outline) { p.push(...place(r, along, angle)); n.push(...place(nr, na, angle)) }
  }
  for (let s = 0; s < around; s++) for (let k = 0; k < rows - 1; k++) {
    const a = s * rows + k, b = a + rows
    // the winding that faces outward depends on which way the axis points
    i.push(...(axis === 'y' ? [a, a + 1, b, b, a + 1, b + 1] : [a, b, a + 1, b, b + 1, a + 1]))
  }
  return shape(p, n, i)
}

// A cylinder with closed ends along the z axis (an axle or a rim), centred at the origin
export function cylinder(radius, length, around = 24) {
  const h = length / 2
  return turned([[0, -h, 0, -1], [radius, -h, 0, -1], [radius, -h, 1, 0], [radius, h, 1, 0], [radius, h, 0, 1], [0, h, 0, 1]], 'z', around)
}

// A ring about the z axis (a tyre): `radius` to the middle of the tube, `tube` the tube's own radius
export function ring(radius, tube, around = 36, across = 12) {
  const outline = []
  for (let k = 0; k <= across; k++) { const a = k / across * 2 * Math.PI, c = Math.cos(a), s = Math.sin(a); outline.push([radius + tube * c, tube * s, c, s]) }
  return turned(outline, 'z', around)
}

// A rod with round ends, standing along the y axis from y = 0 to y = length (a limb). `end`: its radius at the top, if
// it gets thinner or thicker on the way
export function limb(radius, length, around = 12, cap = 4, end = radius) {
  const outline = []
  for (let k = 0; k <= cap; k++) { const a = -Math.PI / 2 + k / cap * Math.PI / 2; outline.push([radius * Math.cos(a), radius * Math.sin(a), Math.cos(a), Math.sin(a)]) }
  for (let k = 0; k <= cap; k++) { const a = k / cap * Math.PI / 2; outline.push([end * Math.cos(a), length + end * Math.sin(a), Math.cos(a), Math.sin(a)]) }
  return turned(outline, 'y', around)
}

// A skin over ovals laid one above another (a chest, a head, a shoe), closed flat at both ends. rings: from the bottom up,
// [height, half its size along x, half its size along z, how far its middle is moved along x]
export function loft(rings, around = 20) {
  const p = [], n = [], i = [], count = rings.length
  rings.forEach(([y, deep, wide, x = 0], k) => {
    // how the oval changes with the height here, from the rings on either side
    const [y0, d0, w0, x0 = 0] = rings[Math.max(0, k - 1)], [y1, d1, w1, x1 = 0] = rings[Math.min(count - 1, k + 1)], up = y1 - y0
    for (let s = 0; s <= around; s++) {
      const a = s / around * 2 * Math.PI, c = Math.cos(a), t = Math.sin(a)
      p.push(x + deep * c, y, wide * t)
      // outward: across the way around the oval and the way up the skin
      const out = [up * wide * c, -(wide * c * (x1 - x0 + (d1 - d0) * c) + deep * t * (w1 - w0) * t), up * deep * t], size = Math.hypot(...out)
      n.push(...out.map(v => v / size))
    }
  })
  for (let k = 0; k < count - 1; k++) for (let s = 0; s < around; s++) { const a = k * (around + 1) + s, b = a + around + 1; i.push(a, b, a + 1, b, b + 1, a + 1) }
  for (const [ring, side] of [[rings[0], -1], [rings[count - 1], 1]]) {
    const [y, deep, wide, x = 0] = ring, first = p.length / 3
    for (let s = 0; s < around; s++) { const a = s / around * 2 * Math.PI; p.push(x + deep * Math.cos(a), y, wide * Math.sin(a)); n.push(0, side, 0) }
    for (let s = 1; s < around - 1; s++) i.push(first, first + (side > 0 ? s + 1 : s), first + (side > 0 ? s : s + 1))
  }
  return shape(p, n, i)
}

// A ball about the origin
export function ball(radius, around = 16, across = 8) {
  const outline = []
  for (let k = 0; k <= across; k++) { const a = -Math.PI / 2 + k / across * Math.PI; outline.push([radius * Math.cos(a), radius * Math.sin(a), Math.cos(a), Math.sin(a)]) }
  return turned(outline, 'y', around)
}

// A flat outline pushed out sideways into a solid (a side panel): `outline` is points [x, y] going anticlockwise as seen
// from +z, with no dents; `wide` is its size along z, centred on z = 0
export function prism(outline, wide) {
  const p = [], n = [], i = [], h = wide / 2, count = outline.length
  for (const side of [1, -1]) {
    const first = p.length / 3
    for (const [x, y] of outline) { p.push(x, y, side * h); n.push(0, 0, side) }
    for (let k = 1; k < count - 1; k++) i.push(first, first + (side > 0 ? k : k + 1), first + (side > 0 ? k + 1 : k))
  }
  for (let k = 0; k < count; k++) {
    const [ax, ay] = outline[k], [bx, by] = outline[(k + 1) % count], length = Math.hypot(bx - ax, by - ay), first = p.length / 3
    p.push(ax, ay, -h, bx, by, -h, bx, by, h, ax, ay, h)
    for (let c = 0; c < 4; c++) n.push((by - ay) / length, (ax - bx) / length, 0)
    i.push(first, first + 1, first + 2, first, first + 2, first + 3)
  }
  return shape(p, n, i)
}

// A part of a flat ring about the z axis (a mudguard): between the radii `inner` and `outer`, from the angle `from` to
// the angle `to` [rad, anticlockwise from +x], `wide` along z
export function arc(inner, outer, from, to, wide, steps = 24) {
  const p = [], n = [], i = [], h = wide / 2
  // four corners with one direction, as two triangles; `flip` turns the face over
  const face = (corners, normal, flip = false) => {
    const first = p.length / 3
    for (const c of corners) { p.push(...c); n.push(...normal) }
    i.push(...(flip ? [0, 2, 1, 0, 3, 2] : [0, 1, 2, 0, 2, 3]).map(k => first + k))
  }
  const at = (r, a, z) => [r * Math.cos(a), r * Math.sin(a), z]
  for (let k = 0; k < steps; k++) {
    const a = from + (to - from) * k / steps, b = from + (to - from) * (k + 1) / steps, m = (a + b) / 2, out = [Math.cos(m), Math.sin(m), 0]
    face([at(outer, a, -h), at(outer, b, -h), at(outer, b, h), at(outer, a, h)], out)
    face([at(inner, a, -h), at(inner, b, -h), at(inner, b, h), at(inner, a, h)], out.map(v => -v || 0), true)
    face([at(inner, a, h), at(outer, a, h), at(outer, b, h), at(inner, b, h)], [0, 0, 1])
    face([at(inner, a, -h), at(outer, a, -h), at(outer, b, -h), at(inner, b, -h)], [0, 0, -1], true)
  }
  face([at(inner, from, -h), at(outer, from, -h), at(outer, from, h), at(inner, from, h)], [Math.sin(from), -Math.cos(from), 0])
  face([at(inner, to, -h), at(outer, to, -h), at(outer, to, h), at(inner, to, h)], [-Math.sin(to), Math.cos(to), 0], true)
  return shape(p, n, i)
}

// A coil spring standing along the y axis from y = 0 to y = length: `radius` to the middle of the wire, `wire` the wire's
// own radius, `turns` times round. The ends are left open
export function coil(radius, wire, turns, length, around = 16, across = 6) {
  const p = [], n = [], i = [], steps = Math.round(turns * around), rows = across + 1
  for (let s = 0; s <= steps; s++) {
    const t = s / around * 2 * Math.PI, c = Math.cos(t), z = Math.sin(t), y = wire + (length - 2 * wire) * s / steps
    for (let k = 0; k <= across; k++) {
      const f = k / across * 2 * Math.PI, out = Math.cos(f), up = Math.sin(f)
      p.push((radius + wire * out) * c, y + wire * up, (radius + wire * out) * z); n.push(out * c, up, out * z)
    }
  }
  for (let s = 0; s < steps; s++) for (let k = 0; k < across; k++) {
    const a = s * rows + k, b = a + 1, d = a + rows
    i.push(a, b, d + 1, a, d + 1, d)
  }
  return shape(p, n, i)
}

// A block whose top is smaller than its bottom (a roof), with flat sides. Each end is [height, from x, to x, half its size along z]
export function taper([y0, a0, b0, w0], [y1, a1, b1, w1]) {
  const p = [], n = [], i = [], low = [[a0, y0, w0], [b0, y0, w0], [b0, y0, -w0], [a0, y0, -w0]], high = [[a1, y1, w1], [b1, y1, w1], [b1, y1, -w1], [a1, y1, -w1]]
  const face = (...c) => {
    const [u, v] = [1, 3].map(k => c[k].map((x, d) => x - c[0][d])), out = [u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]], size = Math.hypot(...out), first = p.length / 3
    for (const corner of c) { p.push(...corner); n.push(...out.map(x => x / size)) }
    i.push(first, first + 1, first + 2, first, first + 2, first + 3)
  }
  for (let k = 0; k < 4; k++) face(low[k], low[(k + 1) % 4], high[(k + 1) % 4], high[k])
  face(...high); face(...[...low].reverse())
  return shape(p, n, i)
}

// Several shapes as one, each moved by its matrix (moves and turns only): drawn in one call. list: [shape, matrix] pairs
export function merge(list) {
  const p = [], n = [], i = []
  for (const [{ positions, normals, indices }, at] of list) {
    const first = p.length / 3, still = [...at.slice(0, 12), 0, 0, 0, 1]
    for (let k = 0; k < positions.length; k += 3) { p.push(...apply(at, positions.subarray(k, k + 3))); n.push(...apply(still, normals.subarray(k, k + 3))) }
    for (const k of indices) i.push(first + k)
  }
  return shape(p, n, i)
}
