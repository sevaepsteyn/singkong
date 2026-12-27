// The land beside the roads as it is drawn: the desert in the very heights that are ridden, and what grows or lies about.
// Run: node --test sim/web/test/land.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { sand, hills as slopes, grass, stones, bushes, middle, GRID } from '../land.js'
import { track, PAVED, DIRT, height } from '../../engine/track.js'
import { EDGE, FIRM, CELL, desert, bog, patch } from '../../engine/desert.js'
import { START, hills } from '../../engine/hills.js'
import { RIDERS } from '../../engine/rider.js'
import { ride, more, DEGREES } from './riding.js'

const corners = s => Array.from({ length: s.positions.length / 3 }, (_, k) => [...s.positions.slice(3 * k, 3 * k + 3)])

test('the sand is drawn at the heights the wheel rides on (in a soft patch it sinks in below them): at every corner, and within 1 cm between them near the wheel', () => {
  for (const at of [[0, 12], [437, 60], [-123, 25], [90, 0]]) {
    const from = middle(...at), s = sand(...from), all = corners(s)
    for (const [k, [x, y, z]] of all.entries()) {
      const [high, ahead, right] = desert(x, z); assert.ok(z >= EDGE && Math.abs(y - high) < 1e-4, `${x} ${z}: ${y} ${high}`)
      const n = s.normals.slice(3 * k, 3 * k + 3); assert.ok(Math.abs(n[0] + ahead * n[1]) < 1e-4 && Math.abs(n[2] + right * n[1]) < 1e-4 && Math.abs(Math.hypot(...n) - 1) < 1e-5)
    }
    // the middles of the triangles round the wheel, against the ground there
    let looked = 0
    for (let k = 0; k < s.indices.length; k += 3) {
      const [a, b, c] = [0, 1, 2].map(i => all[s.indices[k + i]]), [x, y, z] = [0, 1, 2].map(d => (a[d] + b[d] + c[d]) / 3)
      if (Math.abs(x - at[0]) > 4 || Math.abs(z - at[1]) > 4) continue
      looked++; assert.ok(Math.abs(y - desert(x, z)[0]) < 0.01, `${x} ${z}: ${y} ${desert(x, z)[0]}`)
    }
    if (at[1] > 12) assert.ok(looked > 400, `${looked}`)
  }
})

test('the hills are drawn at the heights the wheel rides on, moguls and all: at every corner, and within 3 cm between them near the wheel', () => {
  for (const at of [[0, -14], [437, -60], [-123, -90]]) {
    const s = slopes(...middle(...at)), all = corners(s); let looked = 0
    for (const [k, [x, y, z]] of all.entries()) {
      const [high, ahead, right] = track.ground(x, z), n = s.normals.slice(3 * k, 3 * k + 3); assert.ok(z <= START && Math.abs(y - high) < 1e-4, `${x} ${z}: ${y} ${high}`)
      assert.ok(Math.abs(n[0] + ahead * n[1]) < 1e-4 && Math.abs(n[2] + right * n[1]) < 1e-4)
    }
    for (let k = 0; k < s.indices.length; k += 3) {
      const [a, b, c] = [0, 1, 2].map(i => all[s.indices[k + i]]), [x, y, z] = [0, 1, 2].map(d => (a[d] + b[d] + c[d]) / 3)
      assert.ok((b[2] - a[2]) * (c[0] - a[0]) - (b[0] - a[0]) * (c[2] - a[2]) > 0, 'face up')
      if (Math.abs(x - at[0]) < 4 && Math.abs(z - at[1]) < 4) { looked++; assert.ok(Math.abs(y - hills(x, z)[0]) < 0.03, `${x} ${z}`) }
    }
    if (at[1] < -30) assert.ok(looked > 400); assert.ok(all.length < 65536)
  }
  assert.equal(slopes(...middle(0, 300)), null)
})

test('one sheet without holes, small enough for the graphics card\'s 16-bit counting, and none when the desert is far away', () => {
  const s = sand(...middle(50, 60)), n = s.positions.length / 3; assert.ok(n < 12000 && Math.max(...s.indices) === n - 1, `${n}`)
  // seen from above the triangles cover all of it exactly once: their areas add up to the whole
  const all = corners(s), xs = all.map(p => p[0]), zs = all.map(p => p[2]), least = v => v.reduce((a, b) => Math.min(a, b)), most = v => v.reduce((a, b) => Math.max(a, b)); let area = 0
  for (let k = 0; k < s.indices.length; k += 3) { const [a, b, c] = [0, 1, 2].map(i => all[s.indices[k + i]]), one = ((b[2] - a[2]) * (c[0] - a[0]) - (b[0] - a[0]) * (c[2] - a[2])) / 2; assert.ok(one > 0); area += one }
  assert.ok(Math.abs(area - (most(xs) - least(xs)) * (most(zs) - least(zs))) < 1); assert.equal(least(zs), EDGE); assert.ok(most(xs) - 50 > 120)
  assert.equal(sand(...middle(0, -300)), null)
})

test('it stays put while the wheel rolls: the same for every place in one square, and nothing has moved in the next', () => {
  assert.deepEqual(middle(1, 41), middle(3, 43)); assert.notDeepEqual(middle(1, 41), middle(1 + GRID, 41))
  for (const make of [grass, stones, bushes]) {
    const key = p => p.map(v => v.toFixed(3)).join(), here = corners(make(...middle(40, 20))), there = new Set(corners(make(...middle(40 + GRID, 20))).map(key))
    const both = here.filter(([x]) => Math.abs(x - 44) < 12); assert.ok(both.length > 0, make.name); assert.ok(both.every(p => there.has(key(p))), make.name)
  }
})

test('grass grows on the grass, and stones and bushes lie on the sand, on the ground and off the roads', () => {
  const blades = corners(grass(...middle(60, 0))); assert.ok(blades.some(p => p[2] < -15) && blades.some(p => p[2] > PAVED))
  assert.ok(blades.every(([x, y, z]) => y >= height(x, z, () => 0) - 0.1 && y < height(x, z, () => 0) + 0.3 && (z < -PAVED - 0.3 || z > PAVED + 0.3 && z < DIRT.middle - DIRT.half - 0.3)))
  for (const make of [stones, bushes]) { const all = corners(make(...middle(60, 30))); assert.ok(all.length > 50 && all.every(([x, y, z]) => z > EDGE + 0.6 && y > height(x, z, () => 0) - 0.25 && y < height(x, z, () => 0) + 1)) }
})

test('in the page\'s worker: from the paved road over grass and dirt onto the sand, on for 60 m and back, and the rider stays on', more, () => ride(RIDERS[0], async ({ send, until, last, states }) => {
  const go = async (side, met) => { const end = last().time + 60; while (!met(last())) { const s = last(), t = s.time; assert.ok(t < end && !s.fallen, JSON.stringify(s))
    const want = Math.max(-0.5, Math.min(0.5, (side - s.z) * 0.2)); send({ lean: (15 - s.kmh) / 3.6 * 0.04 + 0.02, tip: Math.max(-0.25, Math.min(0.25, (want - s.heading) * 0.5)) }); await until(s => s.time > t + 0.09) } }
  // a line without a soft patch on it: the steering wanders by less than 1.5 m
  let line = 27; const free = z => { for (let x = 0; x < 260; x += 0.4) for (const off of [-1.5, 0, 1.5]) if (bog(x, z + off)[0]) return false; return true }; while (!free(line)) line += 0.5
  assert.ok(line < 60, `${line}`)
  await go(line, s => s.z > line - 1); const from = last().x
  await go(line, s => s.x > from + 60)
  const on = states.filter(s => s.z > 18), used = on.map(s => s.used * 1000), pedals = on.map(s => s.pitch * DEGREES)
  assert.ok(on.every(s => Math.abs(s.ground - track.ground(s.x, s.z)[0]) < 1e-9 || s.air > 0)); assert.ok(Math.max(...used) - Math.min(...used) > 8); assert.ok(Math.max(...pedals) - Math.min(...pedals) > 1)
  assert.equal(last().obstacle, null)
  await go(0, s => Math.abs(s.z) < 2); assert.equal(last().ground, 0)
}))

test('a fall on the sand: wheel and rider come to rest on the ground that is there', more, () => ride(RIDERS[0], async ({ send, until, last }) => {
  // steered onto the sand as above, then a turn far beyond what the wheel can lean
  const end = last().time + 60; while (last().z < 22) { const s = last(), t = s.time; assert.ok(t < end && !s.fallen); const want = Math.max(-0.5, Math.min(0.5, (30 - s.z) * 0.2)); send({ lean: (15 - s.kmh) / 3.6 * 0.04 + 0.02, tip: Math.max(-0.25, Math.min(0.25, (want - s.heading) * 0.5)) }); await until(s => s.time > t + 0.09) }
  send({ lean: 0, tip: 1.2 }); await until(s => s.fallen, 10); send({ tip: 0 }); await until(s => s.crash?.done ?? s.crash?.settled ?? s.time > end, 40)
  const { axle, rider } = last().crash, high = ([x, , z]) => track.ground(x, z)[0]
  assert.ok(axle[2] > 12 && axle[1] - high(axle) > 0.02 && axle[1] - high(axle) < 0.4, `${axle} over ${high(axle)}`); if (rider) assert.ok(rider.place[1] - high(rider.place) > 0 && rider.place[1] - high(rider.place) < 1.2)
}))

test('a rider who comes fast into deep sand goes on without the wheel; Reset stands both up there, and a strong lean gets out', more, () => ride(RIDERS[0], async ({ send, until, last, says }) => {
  // the first deep, wide patch ahead that is far enough from the start
  let goal = null; for (let i = 5; i < 30 && !goal; i++) for (let j = 0; j < 2 && !goal; j++) { const p = patch(i * CELL + 8, FIRM + j * CELL + 8); if (p?.deep > 0.85 && p.radius > 1.7) goal = p }
  const end = last().time + 90
  while (!last().fallen) { const s = last(), t = s.time; assert.ok(t < end, JSON.stringify(s)); const from = goal.x - s.x, side = from > 40 ? 24 : goal.z
    const want = Math.max(-0.5, Math.min(0.5, (goal.z - s.z) * (from > 40 ? 0.1 : 0.2))); send({ lean: (17 - s.kmh) / 3.6 * 0.04 + 0.02, tip: Math.max(-0.25, Math.min(0.25, (want - s.heading) * 0.5)) }); await until(s => s.time > t + 0.09); if (last().x > goal.x + 4) break }
  assert.ok(last().fallen, 'it went into the patch'); assert.ok(Math.hypot(last().x - goal.x, last().z - goal.z) < goal.radius + 1)
  await until(s => s.crash.done, 30); assert.ok(last().crash.rider); await until(() => says.some(say => /Soft sand stopped the wheel/.test(say)))
  send({ lean: 0, tip: 0, stand: true }); await until(s => !s.fallen && s.driven && s.aboard, 20); const here = last()
  send({ lean: 8 / DEGREES }); await until(s => Math.hypot(s.x - here.x, s.z - here.z) > 3 && !s.fallen, 20)
}))

test('in the page\'s worker: from the paved road over the strip of grass up into the hills and back, and the rider stays on', more, () => ride(RIDERS[0], async ({ send, until, last, states }) => {
  const go = async (side, met) => { const end = last().time + 70; while (!met(last())) { const s = last(), t = s.time; assert.ok(t < end && !s.fallen, JSON.stringify(s))
    const want = Math.max(-0.5, Math.min(0.5, (side - s.z) * 0.1)); send({ lean: Math.max(-0.17, Math.min(0.17, (12 - s.kmh) / 3.6 * 0.08 + 0.04)), pushing: true, tip: Math.max(-0.25, Math.min(0.25, (want - s.heading) * 0.5)) }); await until(s => s.time > t + 0.09) } }
  await go(-70, s => s.z < -60); const high = Math.max(...states.map(s => s.ground)); assert.ok(high > 2, `${high}`)
  assert.ok(states.filter(s => s.z < -5).every(s => Math.abs(s.ground - track.ground(s.x, s.z)[0]) < 1e-9 || s.air > 0)); assert.equal(last().obstacle, null)
  await go(0, s => Math.abs(s.z) < 2); assert.equal(last().ground, 0)
}))
