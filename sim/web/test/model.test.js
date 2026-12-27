// The 3D model's shapes, its poses and its glTF file, checked without a browser.
// Run: node --test sim/web/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { box, cylinder, ring, limb, ball, prism, arc, coil, loft, taper, merge } from '../shapes.js'
import { apply, chain, translate, turnX, turnY, turnZ, multiply, identity, lookAt, perspective } from '../matrix.js'
import { pose, lying, toppled, shadow, shock, RADIUS, PEDAL, SHOCK, REST, DISPLAY } from '../model.js'
import { STAND } from '../../engine/wheel.js'
import { BODY } from '../../engine/rider.js'
import { wheelParts } from '../wheel.js'
import { riderParts, crown, aboard, joints } from '../rider.js'
import { RIDERS, ridden } from '../../engine/rider.js'
import { suspended } from '../../engine/linkage.js'
import { gltf, read } from '../gltf.js'
import { readFileSync } from 'node:fs'

const [WOMAN, MAN, , NOBODY] = RIDERS
// Riders of both builds at the ends of what may be entered (custom.js), and the two averages
const MANY = [WOMAN, MAN, ...['female', 'male'].flatMap(build => [[1.4, 40], [1.4, 150], [2.1, 40], [2.1, 150], [1.854, 88.5]].map(([height, mass]) => ({ build, height, mass })))]
const told = r => `${r.build}, ${r.height} m, ${r.mass} kg`
// The volume inside a closed surface: a sixth of the sum of a . (b x c) over its triangles
const volume = ({ positions: p, indices: i }) => { let sum = 0
  for (let t = 0; t < i.length; t += 3) { const [a, b, c] = [0, 1, 2].map(k => [0, 1, 2].map(d => p[i[t + k] * 3 + d]))
    sum += a[0] * (b[1] * c[2] - b[2] * c[1]) + a[1] * (b[2] * c[0] - b[0] * c[2]) + a[2] * (b[0] * c[1] - b[1] * c[0]) }
  return sum / 6 }
// Every corner of a part, where it sits in its group
const corners = part => Array.from({ length: part.shape.positions.length / 3 }, (_, k) => apply(part.place, [...part.shape.positions.slice(3 * k, 3 * k + 3)]))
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
  for (const [name, shape, inside] of [['box', box(1, 2, 3), [0, 0, 0]], ['cylinder', cylinder(1, 2), [0, 0, 0]], ['limb', limb(0.1, 1), [0, 0.5, 0]], ['ball', ball(1), [0, 0, 0]], ['ring', ring(1, 0.2), null],
    ['prism', prism([[0, 0], [2, 0], [2, 1], [1, 2], [0, 1]], 3), [1, 0.5, 0]], ['arc', arc(1, 1.2, 0.3, 2.5, 0.4), null], ['coil', coil(0.5, 0.05, 6, 2), null],
    ['taper', taper([0, -1, 2, 1], [1, 0, 1, 0.5]), [0.5, 0.5, 0]], ['merged', merge([[box(1, 1, 1), turnZ(0.4)], [cylinder(1, 1), translate(5, 0, 0)]]), null],
    ['tapered limb', limb(0.1, 1, 12, 4, 0.05), [0, 0.5, 0]], ['loft', loft([[0, 1, 2], [1, 1.5, 1, 0.2], [3, 0.5, 0.5, 0.1]]), [0.1, 1, 0]]]) {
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

test('a prism\'s volume is its outline\'s area times its width, and an arc\'s is its part of the ring: summed from the triangles', () => {
  near(volume(prism([[0, 0], [2, 0], [2, 1], [1, 2], [0, 1]], 3)), (2 + 1) * 3, 1e-5)          // a 2 x 1 block and a triangle of area 1 on top
  near(volume(box(1, 2, 3)), 6, 1e-6)
  // a loft of one oval is a cylinder: pi x 0.5 x 0.3 x 2 = 0.94248; moving its top along x changes nothing
  near(volume(loft([[0, 0.5, 0.3], [2, 0.5, 0.3]], 200)), Math.PI * 0.3, 1e-3); near(volume(loft([[0, 0.5, 0.3], [2, 0.5, 0.3, 1]], 200)), Math.PI * 0.3, 1e-3)
  // a limb that thins from 0.2 to 0.1 over 1 m: half a ball of each radius and the cone's part between, 2/3 pi (0.008 + 0.001) + pi / 3 (0.04 + 0.02 + 0.01)
  near(volume(limb(0.2, 1, 100, 40, 0.1)), 2 / 3 * Math.PI * 0.009 + Math.PI / 3 * 0.07, 2e-4)
  // a pyramid with its top cut off: height 3, bottom 4 x 4 and top 2 x 2: 3 / 3 x (16 + 4 + 8) = 28
  near(volume(taper([0, -2, 2, 2], [3, -1, 1, 1])), 28, 1e-5)
  // two boxes as one shape keep their volume, 6 + 1, wherever they are put
  near(volume(merge([[box(1, 2, 3), turnX(0.7)], [box(1, 1, 1), translate(9, 2, 1)]])), 7, 1e-4)
  // a quarter of a ring between radii 1 and 2, 0.5 wide: (pi / 4) x (4 - 1) x 0.5 = 1.1781, a little less in 64 straight steps
  near(volume(arc(1, 2, 0, Math.PI / 2, 0.5, 64)), Math.PI / 4 * 3 * 0.5, 1e-3)
})

test('the shapes have the sizes asked for', () => {
  assert.deepEqual(bounds(box(1, 2, 3)), [[-0.5, -1, -1.5], [0.5, 1, 1.5]])
  const [low, high] = bounds(ring(1, 0.2)); nearAll(low, [-1.2, -1.2, -0.2], 1e-3); nearAll(high, [1.2, 1.2, 0.2], 1e-3)
  const [from, to] = bounds(limb(0.1, 1)); nearAll(from, [-0.1, -0.1, -0.1], 1e-3); nearAll(to, [0.1, 1.1, 0.1], 1e-3)
  assert.deepEqual(bounds(prism([[0, 0], [2, 0], [2, 1], [0, 1]], 3)), [[0, 0, -1.5], [2, 1, 1.5]])
  // a half ring from 0 to 180 degrees: all above y = 0, as wide as the outer radius both ways
  const [under, over] = bounds(arc(1, 1.25, 0, Math.PI, 0.5)); nearAll(under, [-1.25, 0, -0.25], 1e-6); nearAll(over, [1.25, 1.25, 0.25], 1e-6)
  const [foot, head] = bounds(coil(0.5, 0.05, 6, 2)); nearAll(foot, [-0.55, 0, -0.55], 8e-3); nearAll(head, [0.55, 2, 0.55], 8e-3)          // the wire is six-sided
})

test('the model is a tyre of the program\'s radius, a shell and a rider, each part with a group and a colour', () => {
  const list = parts(), names = list.map(p => p.name)
  assert.equal(new Set(names).size, names.length)
  assert.deepEqual([...new Set(list.map(p => p.group))].sort(), ['feet', 'fork', 'rider', 'shell', 'spring', 'wheel'])
  const tyre = list.find(p => p.name === 'tyre'), [, high] = bounds(tyre.shape); near(high[0], RADIUS, 1e-3); near(RADIUS, 0.229, 1e-3)
  for (const p of list) { assert.equal(p.colour.length, 3, p.name); assert.equal(p.place.length, 16, p.name) }
})

test('the wheel and the rider are two lists: no part of one is in the other, and both can be saved alone', () => {
  const wheel = wheelParts(), rider = riderParts()
  assert.deepEqual([...new Set(wheel.map(p => p.group))].sort(), ['fork', 'shell', 'spring', 'wheel'])
  assert.deepEqual([...new Set(rider.map(p => p.group))].sort(), ['feet', 'rider'])
  for (const name of ['tyre', 'left pedal', 'display', 'left upper headlight']) assert.ok(wheel.some(p => p.name === name) && !rider.some(p => p.name === name), name)
  for (const name of ['helmet', 'left shoe', 'chest']) assert.ok(rider.some(p => p.name === name) && !wheel.some(p => p.name === name), name)
  for (const list of [wheel, rider]) assert.deepEqual(read(gltf({}, list)).map(p => p.name).sort(), list.map(p => p.name).sort())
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

test('a rider is as tall as asked: the top of the head is the height above the pedals, whatever the build and the weight', () => {
  for (const rider of MANY) {
    const head = riderParts(rider).find(p => p.name === 'head'), [, high] = bounds(head.shape)
    near(apply(head.place, [0, high[1], 0])[1], rider.height, 1e-6); near(crown(rider), rider.height, 1e-9)
    const shoe = riderParts(rider).find(p => p.name === 'left sole'), [low] = bounds(shoe.shape)
    near(apply(shoe.place, [0, low[1], 0])[1], 0, 1e-9)                      // the soles on the pedals
  }
  assert.deepEqual(riderParts().map(p => p.name), riderParts(MAN).map(p => p.name))
})

test('no rider is no figure: the list of parts is empty', () => {
  assert.deepEqual(riderParts(NOBODY), []); assert.deepEqual(riderParts({ mass: 0, height: 0 }), [])
})

test('whose figure is drawn: the rider while the wheel is up, nobody after a fall, the rider again when it is stood up; with no rider, nobody', () => {
  const man = MAN, none = NOBODY, up = { fallen: false }, down = { fallen: true }
  assert.deepEqual([up, down, up].map(state => aboard(state, man)), [man, null, man])
  assert.deepEqual([up, down, up].map(state => aboard(state, none)), [null, null, null])
})

test('a wheel on its stand is drawn as it is: 64 degrees back, on its tyre and the stand\'s foot, nothing under the road, the pedals folded, nobody on it', () => {
  const state = { parked: true, aboard: false, pitch: -STAND, roll: 0, rise: 0.0824, ground: 0.02 }, list = wheelParts()
  assert.equal(aboard(state, RIDERS[0]), null); assert.equal(aboard({ aboard: true }, RIDERS[0]), RIDERS[0])
  assert.equal(lying(state, list), state)
  const shown = toppled(state, list); assert.equal(toppled({ ...state }, list), shown)                 // made once, not for every picture
  assert.deepEqual(shown.filter((p, k) => p !== list[k]).map(p => p.name), ['left pedal', 'right pedal'])
  // folded, each pedal stands up beside the shell, no more than its own thickness and the hinge out: 125 mm and the 22 mm it is thick
  for (const p of shown.filter(p => p.name.endsWith('pedal'))) for (const c of corners(p)) assert.ok(Math.abs(c[2]) < 0.148 && Math.abs(c[2]) > 0.11, `${p.name} at ${c[2]}`)
  assert.equal(toppled({ ...state, parked: false }, list), list)
  const groups = pose(state), heights = {}
  for (const p of shown) { const at = multiply(groups[p.group], p.place); let y = 1e9; for (let i = 0; i < p.shape.positions.length; i += 3) y = Math.min(y, apply(at, [...p.shape.positions.slice(i, i + 3)])[1] - 0.02); heights[p.name] = y }
  assert.ok(Math.abs(heights.tyre) < 0.003, `the tyre is ${heights.tyre} m above the road`)
  assert.ok(Math.min(...Object.values(heights)) > -0.003, 'nothing under the road')
  // the stand's sole is flat on the road, behind the tyre, and nothing else but the tyre comes near
  assert.ok(Math.abs(heights.stand) < 0.002, `the stand is ${heights.stand} m above the road`)
  const sole = corners(list.find(p => p.name === 'stand')).map(c => apply(groups.shell, c)).filter(c => c[1] < 0.022), back = sole.map(c => -c[0])
  assert.ok(Math.min(...back) > 0.1 && Math.max(...back) - Math.min(...back) > 0.05, `the sole is ${back} m behind`)
  for (const [name, y] of Object.entries(heights)) if (!['tyre', 'tread', 'stand'].includes(name)) assert.ok(y > 0.008, `${name}: ${y} m`)
  // the display, on the top of the shell, is behind the axle, and lower than it stands: 0.399 m along the shell, less 64 degrees
  const top = apply(groups.shell, [DISPLAY[0], DISPLAY[1], 0]), along = DISPLAY[1] + state.rise
  const s = 0.898794, c = 0.438371               // sine and cosine of 64 degrees
  near(top[0], DISPLAY[0] * c - along * s, 1e-6); near(top[1], 0.02 + RADIUS + along * c + DISPLAY[0] * s, 1e-6)
})

test('the shadow is beside an upright wheel, goes back with a shell that leans back, and to the side with one that lies down', () => {
  nearAll(shadow({ x: 1, z: 2 }), [1.15, 1.8])
  nearAll(shadow({ pitch: -Math.PI / 4 }), [0.15 - 0.2 * Math.SQRT1_2, -0.2])
  // turned to the right by a quarter turn, back is towards -z
  nearAll(shadow({ pitch: -Math.PI / 4, heading: Math.PI / 2 }), [0.15, -0.2 - 0.2 * Math.SQRT1_2])
  nearAll(shadow({ roll: Math.PI / 2 }), [0, 0.35])
})

test('a fallen wheel is drawn lying on its side on the road: flat, not tilted forward, nothing under the road, something on it', () => {
  const ride = { x: 3, z: 1, heading: 0.4, roll: 0.1, pitch: 0.7, lean: 0.2, spin: 2, ground: 0.02, rise: 0.05, fallen: false }
  const list = wheelParts()
  assert.equal(lying(ride, list), ride)                                     // still up: drawn as it is
  for (const [roll, side] of [[0.1, 1], [1.4, 1], [-1.4, -1], [-0.3, -1], [0, 1]]) {
    const down = lying({ ...ride, roll, fallen: true }, list)
    assert.deepEqual([down.pitch, down.lean, down.x, down.z, down.heading, down.spin, down.rise], [0, 0, 3, 1, 0.4, 2, 0.05])
    assert.equal(Math.sign(down.roll), side); assert.ok(Math.abs(down.roll) > 1.3 && Math.abs(down.roll) <= Math.PI / 2, `rolled ${down.roll}`)
    // every corner of every part of the wheel, where the pose puts it: its height above the road
    const groups = pose(down); let lowest = 1e9
    for (const p of toppled(down, list)) { const at = multiply(groups[p.group], p.place); for (let i = 0; i < p.shape.positions.length; i += 3) lowest = Math.min(lowest, apply(at, [...p.shape.positions.slice(i, i + 3)])[1] - 0.02) }
    assert.ok(lowest > -0.002 && lowest < 0.02, `the lowest point is ${lowest} m above the road`)
  }
})

test('the pedal under a fallen wheel is folded up against the shell, so that the tyre is near the road; the other parts stay', () => {
  const list = wheelParts(), low = (p, groups) => { const at = multiply(groups[p.group], p.place); let y = 1e9; for (let i = 0; i < p.shape.positions.length; i += 3) y = Math.min(y, apply(at, [...p.shape.positions.slice(i, i + 3)])[1]); return y }
  assert.equal(toppled({ fallen: false, roll: 0.3 }, list), list)
  for (const [roll, under] of [[1.4, 'right pedal'], [-1.4, 'left pedal']]) {
    const state = { fallen: true, roll, rise: REST }, shown = toppled(state, list)
    assert.deepEqual(shown.filter((p, k) => p !== list[k]).map(p => p.name), [under])
    // folded, the 14 cm that stuck out sideways stand up from the hinge, 125 mm from the middle
    const flat = list.find(p => p.name === under), folded = shown.find(p => p.name === under), z = Math.sign(roll)
    const tip = p => apply(p.place, [0, 0, z * 0.07])
    near(tip(flat)[2], z * 0.265, 1e-6); near(tip(folded)[2], z * 0.125, 1e-6); near(tip(folded)[1] - tip(flat)[1], 0.14, 1e-6)
    assert.ok(low(shown.find(p => p.name === 'tyre'), pose(lying(state, list))) < 0.12)
  }
})

test('the limbs of every rider hold together: each joint is inside both parts that meet there, on both sides alike', () => {
  for (const rider of MANY) {
    const list = riderParts(rider), j = joints(rider), find = name => list.find(p => p.name === name)
    for (const [side, z] of [['left', -1], ['right', 1]]) {
      const there = ([x, y, out]) => [x, y, z * out]
      for (const [name, from, to] of [['shin', 'ankle', 'knee'], ['thigh', 'knee', 'hip'], ['upper arm', 'shoulder', 'elbow'], ['forearm', 'elbow', 'wrist']]) {
        // a limb is drawn along its own y axis, with a round end past each joint
        const { place, shape } = find(`${side} ${name}`), long = Math.hypot(...j[to].map((v, d) => v - j[from][d])), [low, high] = bounds(shape)
        nearAll(apply(place, [0, 0, 0]), there(j[from]), 1e-6); nearAll(apply(place, [0, long, 0]), there(j[to]), 1e-6); assert.ok(low[1] < -0.01 && high[1] > long + 0.01, name)
      }
      // the ankle is inside the shoe, the hand starts at the wrist
      const [low, high] = [0, 1].map(k => [0, 1, 2].map(d => Math[k ? 'max' : 'min'](...corners(find(`${side} shoe`)).map(c => c[d])))), ankle = there(j.ankle)
      assert.ok(ankle.every((v, d) => v > low[d] && v < high[d]), told(rider)); nearAll(apply(find(`${side} hand`).place, [0, 0, 0]), there(j.wrist), 1e-6)
    }
    // the shoulder's round end reaches into the shirt, and the hip joint is inside the trousers
    const wide = (name, y) => Math.max(...corners(find(name)).filter(c => Math.abs(c[1] - y * rider.height) < 0.02 * rider.height).map(c => c[2]))
    assert.ok(j.shoulder[2] - j.thick.arm < wide('chest', 0.79) - 0.01, `${told(rider)}: the arm at ${j.shoulder[2]}, the shirt ${wide('chest', 0.79)}`)
    assert.ok(j.hip[2] < wide('hips', 0.51), told(rider))
    // the neck goes from inside the shirt to inside the head
    const neck = corners(find('neck')).map(c => c[1]), chest = Math.max(...corners(find('chest')).map(c => c[1])), chin = Math.min(...corners(find('head')).map(c => c[1]))
    assert.ok(Math.min(...neck) < chest && Math.max(...neck) > chin, told(rider))
  }
})

test('nothing of a rider goes through the wheel or the pedals: the legs are beside the shell, the hands clear of the hips', () => {
  for (const rider of MANY) {
    const list = riderParts(rider), find = name => list.find(p => p.name === name)
    for (const p of list) for (const [x, y, z] of corners(p)) {
      assert.ok(y >= -1e-9, `${told(rider)}: ${p.name} is ${y} m under the top of the pedals`)
      // the shell with its caps: 0.13 m to each side with the strips, up to 0.475 m above the pedals. 1 cm of a trouser leg may press against it
      if (y < 0.475 && x > -0.14 && x < 0.14) assert.ok(Math.abs(z) > 0.12, `${told(rider)}: ${p.name} is inside the wheel at ${[x, y, z].map(v => v.toFixed(3))}`)
    }
    // the knees are bent a little: 10 to 40 degrees between the shin and the thigh
    const j = joints(rider), shin = Math.atan2(j.knee[0] - j.ankle[0], j.knee[1] - j.ankle[1]), thigh = Math.atan2(j.knee[0] - j.hip[0], j.hip[1] - j.knee[1]), bend = (shin + thigh) * 180 / Math.PI
    assert.ok(bend > 10 && bend < 40, `${told(rider)}: ${bend} degrees`)
    const hand = Math.min(...corners(find('right hand')).map(c => c[2])), hips = Math.max(...corners(find('hips')).map(c => c[2]))
    assert.ok(hand > hips - 0.005, `${told(rider)}: the hand from ${hand}, the hips to ${hips}`)
  }
})

test('a rider who leans keeps the feet flat on the pedals, and the ankles stay inside the shoes', () => {
  for (const rider of [WOMAN, MAN]) for (const lean of [-0.35, 0, 0.35]) {                       // 20 degrees each way
    const at = pose({ lean }), list = riderParts(rider), shoe = list.find(p => p.name === 'right shoe')
    nearAll(at.feet, pose().feet); const top = apply(at.feet, [0, 0, 0])[1]
    for (const p of list.filter(p => p.group === 'feet')) for (const c of corners(p)) assert.ok(apply(at.feet, c)[1] >= top - 1e-9)
    const ankle = apply(at.rider, joints(rider).ankle), all = corners(shoe).map(c => apply(at.feet, c))
    for (const d of [0, 2]) assert.ok(ankle[d] > Math.min(...all.map(c => c[d])) && ankle[d] < Math.max(...all.map(c => c[d])), `${lean}`)
  }
})

test('the two builds differ where they should, at the same height and weight: the shoulders wider on the man, the hips on the woman, a narrower waist on her', () => {
  const size = { height: 1.7, mass: 75 }, woman = joints({ ...size, build: 'female' }), man = joints({ ...size, build: 'male' })
  assert.ok(man.shoulder[2] > 1.1 * woman.shoulder[2]); assert.ok(woman.hip[2] > man.hip[2]); assert.ok(man.thick.arm > woman.thick.arm)
  const wide = (build, name) => Math.max(...corners(riderParts({ ...size, build }).find(p => p.name === name)).map(c => c[2]))
  assert.ok(wide('male', 'chest') > 1.1 * wide('female', 'chest')); assert.ok(wide('female', 'hips') > 1.1 * wide('male', 'hips'))
  assert.deepEqual(riderParts({ ...size, build: 'female' }).map(p => p.name), riderParts({ ...size, build: 'male' }).map(p => p.name))
})

test('a figure takes about the room its weight does: a body weighs about 1 kg a litre, the parts overlap at the joints, and clothes and a helmet are on it', () => {
  for (const rider of MANY) {
    const litres = riderParts(rider).reduce((sum, p) => sum + volume(p.shape), 0) * 1000
    // within an eighth for the averages; at the ends of the limits looser: a head and shoes do not get as thin as 40 kg on 2.1 m asks
    const by = rider === WOMAN || rider === MAN ? [0.88, 1.12] : [0.7, 1.4]
    assert.ok(litres / rider.mass > by[0] && litres / rider.mass < by[1], `${told(rider)}: ${litres.toFixed(0)} litres`)
  }
})

test('thickness goes with the square root of the weight for each metre of height: 4 times the weight, twice as thick, no taller', () => {
  const chest = rider => bounds(riderParts(rider).find(p => p.name === 'chest').shape), thin = { height: 1.8, mass: 45 }, thick = { height: 1.8, mass: 180 }
  const [a, b] = [thin, thick].map(rider => joints(rider)); near(b.thick.knee / a.thick.knee, 2, 1e-9); near(b.thick.arm / a.thick.arm, 2, 1e-9)
  // the shoulders are further apart by the square root of that, and the shirt's highest ring stays where it was
  near(b.shoulder[2] / a.shoulder[2], Math.SQRT2, 1e-9); near(chest(thick)[1][1], chest(thin)[1][1], 1e-6)
  near(crown(thick), crown(thin), 1e-12)
  // the figure as it is written down is the one of 1.75 m and 80 kg: thighs of 8 cm radius on the man
  near(joints({ build: 'male', height: 1.75, mass: 80 }).thick.thigh, 0.08, 1e-9)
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

test('the glTF file is whole: version 2.0, one node for each group and each part, and every list of numbers inside the buffer', () => {
  const file = JSON.parse(JSON.stringify(gltf({ pitch: 0.1 }, parts()))), list = parts(), groups = ['wheel', 'fork', 'spring', 'shell', 'feet', 'rider']
  assert.equal(file.asset.version, '2.0'); assert.equal(file.nodes.length, list.length + groups.length)
  assert.deepEqual(file.scenes[0].nodes.map(k => file.nodes[k].name), groups)
  assert.equal(file.scenes[0].nodes.reduce((sum, k) => sum + file.nodes[k].children.length, 0), list.length)
  const bytes = Buffer.from(file.buffers[0].uri.split(',')[1], 'base64')
  assert.equal(bytes.length, file.buffers[0].byteLength)
  const sizes = { 5126: 4, 5123: 2 }, widths = { VEC3: 3, SCALAR: 1 }
  for (const a of file.accessors) {
    const view = file.bufferViews[a.bufferView]
    assert.equal(view.byteLength, a.count * sizes[a.componentType] * widths[a.type]); assert.equal(view.byteOffset % 4, 0)
    assert.ok(view.byteOffset + view.byteLength <= bytes.length)
  }
  assert.equal(file.meshes.length, list.length)
  file.meshes.forEach((m, k) => {
    const p = m.primitives[0], position = file.accessors[p.attributes.POSITION]
    assert.equal(position.min.length, 3); assert.equal(file.accessors[p.attributes.NORMAL].count, position.count)
    assert.equal(file.accessors[p.indices].count, list[k].shape.indices.length); assert.equal(m.name, list[k].name)
  })
  // a shape used on both sides is stored once: the two battery boxes share their lists, and each has its own colour entry
  const [left, right] = ['left battery box', 'right battery box'].map(name => file.meshes.find(m => m.name === name).primitives[0])
  assert.deepEqual(left.attributes, right.attributes); assert.notEqual(left.material, right.material)
  // a part keeps its own place inside its group, and the group holds the pose: the tail light is 0.173 m behind the axle
  // and 0.308 m above it at rest, in a shell pitched 0.1 rad forward
  const tail = file.nodes.find(n => n.name === 'tail light'), shell = file.nodes.find(n => n.name === 'shell'), at = apply(multiply(shell.matrix, tail.matrix), [0, 0, 0])
  assert.ok(shell.children.includes(file.nodes.indexOf(tail)))
  near(at[0], -0.173 * Math.cos(0.1) + (0.308 - REST) * Math.sin(0.1), 1e-6); near(at[1], RADIUS + (0.308 - REST) * Math.cos(0.1) + 0.173 * Math.sin(0.1), 1e-6)
  // the first corner of the tyre, read back from the buffer
  const tyre = file.accessors[file.meshes[0].primitives[0].attributes.POSITION], from = file.bufferViews[tyre.bufferView].byteOffset
  near(bytes.readFloatLE(from), list[0].shape.positions[0])
})

test('reading a glTF file back gives the parts that were written: names, groups, shapes, colours, places and glow', () => {
  const list = parts(), back = read(JSON.parse(JSON.stringify(gltf({ pitch: 0.3, rise: 0.02 }, list))))
  assert.equal(back.length, list.length)
  // gltf() puts the groups together, so the order is by group; inside a group it is kept
  for (const p of list) {
    const b = back.find(q => q.name === p.name)
    assert.deepEqual([b.group, b.glow, [...b.shape.indices]], [p.group, p.glow, [...p.shape.indices]], p.name); nearAll(b.place, p.place, 0)      // not deepEqual: a -0 is written as 0
    assert.deepEqual(b.shape.positions, p.shape.positions, p.name); assert.deepEqual(b.shape.normals, p.shape.normals, p.name); assert.deepEqual(b.colour, p.colour, p.name)
  }
  assert.throws(() => read({ asset: { version: '1.0' } }), /glTF 2.0/); assert.throws(() => read({ asset: { version: '2.0' }, buffers: [{ uri: 'numbers.bin' }] }), /inside/)
})

test('the model file the page loads is the drawing in wheel.js: rebuilt, it gives the same parts', () => {
  const file = JSON.parse(readFileSync(new URL('../models/s16-pro.gltf', import.meta.url), 'utf8')), stored = read(file), list = wheelParts()
  assert.deepEqual(stored.map(p => [p.name, p.group, p.glow]), list.map(p => [p.name, p.group, p.glow]), 'run node sim/web/models/build.mjs')
  stored.forEach((p, k) => {
    for (const name of ['positions', 'normals']) { assert.equal(p.shape[name].length, list[k].shape[name].length, p.name); nearAll([...p.shape[name]], [...list[k].shape[name]], 1e-6) }
    assert.deepEqual(p.shape.indices, list[k].shape.indices, p.name); nearAll(p.place, list[k].place, 1e-9); nearAll(p.colour, list[k].colour, 1e-9)
  })
  // the file holds the shell at its resting height, for other programs
  near(file.nodes.find(n => n.name === 'shell').matrix[13], RADIUS + REST, 1e-9)
})

test('the wheel is drawn to the figures it stands for: a 3 inch tyre, the engine\'s pedal height at rest, the display on the top', () => {
  const list = wheelParts(), find = name => list.find(p => p.name === name), top = (name, group) => apply(multiply(pose({ rise: REST })[group], find(name).place), [0, bounds(find(name).shape)[1][1], 0])[1]
  near(bounds(find('tyre').shape)[1][2] * 2, 3 * 0.0254, 1e-3)
  near(top('left pedal', 'shell') - RADIUS, BODY.pedal, 1e-9); near(PEDAL, BODY.pedal - REST, 1e-12)
  near(top('display', 'shell'), top('top', 'shell') + 0.004, 1e-6); near(DISPLAY[1] + REST, 0.38, 1e-12)
  // the display lies inside the flat part of the roof and covers most of it, and all 16 x 16 dots lie inside the display
  const plate = corners(find('display')), roof = corners(find('top')).filter(c => c[1] > 0.377 - REST), span = (list, d) => [Math.min(...list.map(c => c[d])), Math.max(...list.map(c => c[d]))]
  const [x, z, X, Z] = [span(plate, 0), span(plate, 2), span(roof, 0), span(roof, 2)], dots = 8 * DISPLAY[2]
  assert.ok(x[0] > X[0] && x[1] < X[1] && z[0] > Z[0] && z[1] < Z[1]); assert.ok((x[1] - x[0]) * (z[1] - z[0]) > 0.75 * (X[1] - X[0]) * (Z[1] - Z[0]))
  assert.ok(DISPLAY[0] - dots > x[0] && DISPLAY[0] + dots < x[1] && dots < z[1])
  // the drawing's resting height is the average male's: 88 mm less the sag of 110.5 kg on KingSong's spring, 1084.0 N / 44.115 N/mm = 24.6 mm, to the millimetre
  near(REST, 0.063, 1e-12); near(REST, 0.088 - 1084.005 / 44115.3, 5e-4); near(REST, 0.088 - suspended(ridden(MAN).carried).sag, 5e-4)
  // pushed right in, the mudguard still clears the tyre, and every part of the shell is above the road
  assert.ok(Math.hypot(...find('mudguard').shape.positions.slice(0, 2)) > RADIUS + 0.01)
  for (const p of list) { const [low] = bounds(p.shape), at = pose()
    for (const corner of [[low[0], low[1], low[2]], [-low[0], low[1], low[2]]]) assert.ok(apply(multiply(at[p.group], p.place), corner)[1] > 0.05 || p.group === 'wheel', p.name) }
})

test('the spring lies along the shock: from its lower end on the fork to its upper end on the shell, whatever the rise', () => {
  const list = wheelParts(), find = name => list.find(p => p.name === name)
  // the spring and its seats stay between the two ends, which its group sees as 0 and 1
  for (const p of list.filter(p => p.group === 'spring')) for (const [, y] of corners(p)) assert.ok(y > -1e-6 && y < 1 + 1e-6, p.name)
  for (const rise of [0, 0.03, 0.088]) {
    const at = pose({ rise }), foot = apply(at.spring, [0, 0, 0]), head = apply(at.spring, [0, 1, 0])
    nearAll(foot, apply(at.fork, [SHOCK.x, SHOCK.low, 0])); nearAll(head, apply(at.shell, [SHOCK.top, SHOCK.high, 0]))
    near(shock(rise).long, Math.hypot(...head.map((v, d) => v - foot[d])), 1e-9)
    // the spring clears the tyre, also with the suspension pushed right in
    for (const c of corners(find('spring'))) assert.ok(Math.hypot(...apply(at.spring, c).slice(0, 2).map((v, d) => v - [0, RADIUS][d])) > RADIUS + 0.005, `${rise}`)
  }
  // tilted, it stays between its two ends
  const tilted = pose({ rise: 0.05, pitch: 0.4, roll: 0.2 }); nearAll(apply(tilted.spring, [0, 1, 0]), apply(tilted.shell, [SHOCK.top, SHOCK.high, 0]))
  // the rod from the shell still reaches into the shock's body on the fork with the suspension fully out: their ends pass each other
  const out = pose({ rise: 0.088 }), rod = apply(multiply(out.shell, find('shock rod').place), [0, 0, 0]), body = apply(multiply(out.fork, find('shock body').place), [0, 0.12, 0])
  assert.ok(rod[1] < body[1]); // and the rod's end is inside the body, 17 mm thick, not beside it
  const foot = apply(multiply(out.fork, find('shock body').place), [0, 0, 0]), u = [0, 1].map(d => (body[d] - foot[d]) / 0.12)
  assert.ok(Math.abs((rod[0] - foot[0]) * u[1] - (rod[1] - foot[1]) * u[0]) < 0.017)
})
