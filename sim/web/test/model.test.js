// The 3D model's shapes, its poses and its glTF file, checked without a browser.
// Run: node --test sim/web/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { box, cylinder, ring, limb, ball } from '../shapes.js'
import { apply, chain, translate, turnX, turnY, turnZ, multiply, identity, lookAt, perspective } from '../matrix.js'
import { pose, RADIUS } from '../model.js'
import { wheelParts } from '../wheel.js'
import { riderParts, crown } from '../rider.js'
import { RIDERS } from '../../engine/rider.js'
import { gltf } from '../gltf.js'

const parts = () => [...wheelParts(), ...riderParts()]
const near = (a, b, by = 1e-6) => assert.ok(Math.abs(a - b) <= by, `${a}, expected ${b}`)
const nearAll = (a, b, by = 1e-6) => a.forEach((x, i) => near(x, b[i], by))
const bounds = shape => { const low = [1e9, 1e9, 1e9], high = [-1e9, -1e9, -1e9]; shape.positions.forEach((x, i) => { low[i % 3] = Math.min(low[i % 3], x); high[i % 3] = Math.max(high[i % 3], x) }); return [low, high] }

test('matrices: a quarter turn about each axis takes the axes round in order, and moves add up', () => {
  nearAll(apply(turnZ(Math.PI / 2), [1, 0, 0]), [0, 1, 0]); nearAll(apply(turnX(Math.PI / 2), [0, 1, 0]), [0, 0, 1]); nearAll(apply(turnY(Math.PI / 2), [0, 0, 1]), [1, 0, 0])
  nearAll(apply(chain(translate(1, 2, 3), turnZ(Math.PI / 2)), [1, 0, 0]), [1, 3, 3])
  nearAll(multiply(identity(), translate(4, 5, 6)), translate(4, 5, 6))
})

test('the camera looks down its own -z axis at the target, and the lens keeps the middle in the middle', () => {
  const view = lookAt([0, 2, 10], [0, 2, 0]); nearAll(apply(view, [0, 2, 0]), [0, 0, -10]); nearAll(apply(view, [1, 3, 0]), [1, 1, -10])
  const lens = perspective(Math.PI / 2, 2, 0.1, 100); near(lens[0], 0.5); near(lens[5], 1); assert.equal(lens[11], -1)
})

test('every shape has sound triangles: corners that exist, outward directions of length 1, and faces that look outward', () => {
  for (const [name, shape, inside] of [['box', box(1, 2, 3), [0, 0, 0]], ['cylinder', cylinder(1, 2), [0, 0, 0]], ['limb', limb(0.1, 1), [0, 0.5, 0]], ['ball', ball(1), [0, 0, 0]], ['ring', ring(1, 0.2), null]]) {
    const { positions: p, normals: n, indices: i } = shape
    assert.equal(p.length, n.length, name); assert.equal(i.length % 3, 0, name)
    assert.ok(i.every(k => k < p.length / 3), name)
    for (let k = 0; k < n.length; k += 3) near(Math.hypot(n[k], n[k + 1], n[k + 2]), 1, 1e-5)
    let wrong = 0
    for (let t = 0; t < i.length; t += 3) {
      const [a, b, c] = [0, 1, 2].map(k => [0, 1, 2].map(d => p[i[t + k] * 3 + d]))
      const u = b.map((x, d) => x - a[d]), v = c.map((x, d) => x - a[d])
      const face = [u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]]
      if (Math.hypot(...face) < 1e-12) continue                          // a triangle squeezed to a line at a pole
      // the face must look the way its corners' directions do, and away from a point inside
      const normal = [0, 1, 2].map(d => n[i[t] * 3 + d] + n[i[t + 1] * 3 + d] + n[i[t + 2] * 3 + d])
      if (face[0] * normal[0] + face[1] * normal[1] + face[2] * normal[2] <= 0) wrong++
      if (inside && face[0] * (a[0] - inside[0]) + face[1] * (a[1] - inside[1]) + face[2] * (a[2] - inside[2]) < -1e-9) wrong++
    }
    assert.equal(wrong, 0, `${name}: faces looking inward`)
  }
})

test('the shapes have the sizes asked for', () => {
  assert.deepEqual(bounds(box(1, 2, 3)), [[-0.5, -1, -1.5], [0.5, 1, 1.5]])
  const [low, high] = bounds(ring(1, 0.2)); nearAll(low, [-1.2, -1.2, -0.2], 1e-3); nearAll(high, [1.2, 1.2, 0.2], 1e-3)
  const [from, to] = bounds(limb(0.1, 1)); nearAll(from, [-0.1, -0.1, -0.1], 1e-3); nearAll(to, [0.1, 1.1, 0.1], 1e-3)
})

test('the model is a tyre of the program\'s radius, a shell and a rider, each part with a group and a colour', () => {
  const list = parts(), names = list.map(p => p.name)
  assert.equal(new Set(names).size, names.length)
  assert.deepEqual([...new Set(list.map(p => p.group))].sort(), ['fork', 'rider', 'shell', 'wheel'])
  const tyre = list.find(p => p.name === 'tyre'), [, high] = bounds(tyre.shape); near(high[0], RADIUS, 1e-3); near(RADIUS, 0.229, 1e-3)
  for (const p of list) { assert.equal(p.colour.length, 3, p.name); assert.equal(p.place.length, 16, p.name) }
})

test('the wheel and the rider are two lists: no part of one is in the other, and both can be saved alone', () => {
  const wheel = wheelParts(), rider = riderParts()
  assert.deepEqual([...new Set(wheel.map(p => p.group))].sort(), ['fork', 'shell', 'wheel'])
  assert.deepEqual([...new Set(rider.map(p => p.group))], ['rider'])
  for (const name of ['tyre', 'left pedal', 'display', 'headlight']) assert.ok(wheel.some(p => p.name === name) && !rider.some(p => p.name === name), name)
  for (const name of ['helmet', 'left shoe', 'chest']) assert.ok(rider.some(p => p.name === name) && !wheel.some(p => p.name === name), name)
  for (const list of [wheel, rider]) { const file = gltf({}, list); assert.equal(file.nodes.length, list.length); assert.deepEqual(file.nodes.map(n => n.name), list.map(p => p.name)) }
  assert.equal(gltf().nodes.length, 0)
})

test('standing still and upright the tyre touches the ground, and the rider stands on the pedals, head in the middle', () => {
  const at = pose(), list = parts()
  nearAll(apply(at.wheel, [0, -RADIUS, 0]), [0, 0, 0])
  const head = list.find(p => p.name === 'head'), middle = apply(multiply(at.rider, head.place), [0, 0, 0]); near(middle[2], 0)
  // the rider's group starts on top of the pedals, and the shoes are over the pedals' middles
  const pedal = wheelParts().find(p => p.name === 'right pedal'), [, top] = bounds(pedal.shape)
  near(apply(multiply(at.shell, pedal.place), [0, top[1], 0])[1], apply(at.rider, [0, 0, 0])[1], 1e-9)
  const shoe = list.find(p => p.name === 'right shoe'); near(apply(shoe.place, [0, 0, 0])[2], apply(pedal.place, [0, 0, 0])[2], 0.011)
})

test('a rider is as tall as asked: the top of the head is the height above the pedals, for 1.758 m and for 1.854 m', () => {
  for (const rider of RIDERS) {
    const head = riderParts(rider).find(p => p.name === 'head'), [, high] = bounds(head.shape)
    near(apply(head.place, [0, high[1], 0])[1], rider.height, 1e-6); near(crown(rider), rider.height, 1e-9)
    const shoe = riderParts(rider).find(p => p.name === 'left shoe'), [low] = bounds(shoe.shape)
    assert.ok(apply(shoe.place, [0, low[1], 0])[1] >= 0 && apply(shoe.place, [0, low[1], 0])[1] < 0.02, 'soles on the pedal')
  }
  assert.deepEqual(riderParts().map(p => p.name), riderParts(RIDERS[1]).map(p => p.name))
})

test('thickness goes with the square root of the weight for each metre of height: 4 times the weight, twice as thick, no taller', () => {
  const chest = rider => bounds(riderParts(rider).find(p => p.name === 'chest').shape), thin = { height: 1.8, mass: 45 }, thick = { height: 1.8, mass: 180 }
  near(chest(thick)[1][0] / chest(thin)[1][0], 2, 1e-5); near(chest(thick)[1][1] - chest(thin)[1][1], 0.125 * (Math.sqrt(100 / (80 / 1.75)) - Math.sqrt(25 / (80 / 1.75))), 1e-5)
  near(crown(thick), crown(thin), 1e-12)
  // the first figure drawn is the one for 1.72 m and 80 kg at 1.75 m: its chest is 0.125 m in radius
  near(chest({ height: 1.75, mass: 80 })[1][0], 0.125, 1e-6)
})

test('a pose moves the right things: the place moves all, the spin only the wheel, the pitch the shell and rider, the lean only the rider', () => {
  const still = pose(), point = [0, 1, 0]
  nearAll(apply(pose({ x: 5, z: -2 }).shell, point), apply(still.shell, point).map((v, i) => v + [5, 0, -2][i]))
  const spun = pose({ spin: 1 }); nearAll(spun.shell, still.shell); assert.ok(apply(spun.wheel, [0, RADIUS, 0])[0] > 0.1)        // the top of a tyre rolling forward moves forward
  const pitched = pose({ pitch: 0.2 }); nearAll(pitched.wheel, still.wheel); near(apply(pitched.shell, point)[0], Math.sin(0.2))
  const leaning = pose({ lean: 0.2 }); nearAll(leaning.shell, still.shell); assert.ok(apply(leaning.rider, point)[0] > 0.15)
})

test('leaning to the right turns about the point where the tyre touches the ground, and a heading turns to the right of forward', () => {
  const rolled = pose({ roll: 0.3 })
  nearAll(apply(rolled.wheel, [0, -RADIUS, 0]), [0, 0, 0])
  assert.ok(apply(rolled.shell, [0, 1, 0])[2] > 0.2)
  nearAll(apply(pose({ heading: Math.PI / 2 }).shell, [1, 0, 0]), [0, RADIUS, 1])
})

test('the glTF file is whole: version 2.0, one node for each part, and every list of numbers inside the buffer', () => {
  const file = JSON.parse(JSON.stringify(gltf({ pitch: 0.1 }, parts()))), list = parts()
  assert.equal(file.asset.version, '2.0'); assert.equal(file.nodes.length, list.length); assert.equal(file.scenes[0].nodes.length, list.length)
  const bytes = Buffer.from(file.buffers[0].uri.split(',')[1], 'base64')
  assert.equal(bytes.length, file.buffers[0].byteLength)
  const sizes = { 5126: 4, 5123: 2 }, widths = { VEC3: 3, SCALAR: 1 }
  for (const a of file.accessors) {
    const view = file.bufferViews[a.bufferView]
    assert.equal(view.byteLength, a.count * sizes[a.componentType] * widths[a.type]); assert.equal(view.byteOffset % 4, 0)
    assert.ok(view.byteOffset + view.byteLength <= bytes.length)
  }
  file.meshes.forEach((m, k) => {
    const p = m.primitives[0], position = file.accessors[p.attributes.POSITION]
    assert.equal(position.min.length, 3); assert.equal(file.accessors[p.attributes.NORMAL].count, position.count)
    assert.equal(file.accessors[p.indices].count, list[k].shape.indices.length); assert.equal(file.nodes[k].matrix.length, 16)
  })
  // a part keeps its own place inside its group: the handle is 0.4 m above the axle
  const handle = file.nodes.find(n => n.name === 'handle'); near(handle.matrix[13], RADIUS + 0.4 * Math.cos(0.1), 1e-6); near(handle.matrix[12], 0.4 * Math.sin(0.1), 1e-6)
  // the first corner of the tyre, read back from the buffer
  const tyre = file.accessors[file.meshes[0].primitives[0].attributes.POSITION], at = file.bufferViews[tyre.bufferView].byteOffset
  near(bytes.readFloatLE(at), list[0].shape.positions[0])
})
