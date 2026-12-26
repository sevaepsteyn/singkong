// Simple solid shapes as triangles, for the wheel and the rider. Each is { positions, normals, indices }: three numbers a
// corner for the first two, three corners a triangle for the last. Axes: x forward, y up, z to the right.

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

// A rod with round ends, standing along the y axis from y = 0 to y = length (a limb)
export function limb(radius, length, around = 12, cap = 4) {
  const outline = []
  for (let k = 0; k <= cap; k++) { const a = -Math.PI / 2 + k / cap * Math.PI / 2; outline.push([radius * Math.cos(a), radius * Math.sin(a), Math.cos(a), Math.sin(a)]) }
  for (let k = 0; k <= cap; k++) { const a = k / cap * Math.PI / 2; outline.push([radius * Math.cos(a), length + radius * Math.sin(a), Math.cos(a), Math.sin(a)]) }
  return turned(outline, 'y', around)
}

// A ball about the origin
export function ball(radius, around = 16, across = 8) {
  const outline = []
  for (let k = 0; k <= across; k++) { const a = -Math.PI / 2 + k / across * Math.PI; outline.push([radius * Math.cos(a), radius * Math.sin(a), Math.cos(a), Math.sin(a)]) }
  return turned(outline, 'y', around)
}
