// The dirt road: its shape, and what the wheel does on slopes, off the ground, in the air and on landing, against sums worked by hand.
// Run: node --test sim/engine/test/dirt.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Wheel } from '../wheel.js'
import { Dirt } from '../dirt.js'
import { suspended, PUBLISHED, Linkage } from '../linkage.js'
import { Knees } from '../knees.js'
import { ridden, RIDERS, POISE } from '../rider.js'
import { track, profile, obstacle, height, SERIES, SIZES, PERIOD, DIRT, PAVED } from '../track.js'

const near = (a, b, by, what = '') => assert.ok(Math.abs(a - b) <= by, `${what} ${a}, expected ${b}`)
const RIDER = ridden(RIDERS[0]), G = 9.81, DT = 1 / 16000
// The same weights with the body's centre on the axle: nothing topples, so that up, down and along can be looked at alone. No drag
const PLAIN = { ...RIDER.wheel, height: 0, drag: 0, rolling: 0 }
// A wheel on ground given by its height and slope at x, going this fast [m/s]
function on(ground, shape = PLAIN, velocity = 0, damping = {}) {
  const wheel = new Wheel(shape), suspension = Object.assign(suspended(RIDER.carried), damping)
  suspension.settle(); wheel.velocity = velocity
  wheel.terrain = new Dirt(suspension, { on: () => true, ground: x => [...ground(x), 0], over: () => LIP })
  return { wheel, suspension, dirt: wheel.terrain }
}
const LIP = { kind: 'jump', size: 0.4, start: 0 }

// ---- the shape -------------------------------------------------------------------------------------------------------------

test('the series: a bump and a jump of each size, each bigger than the last, and the same again every period, ahead and behind', () => {
  assert.deepEqual(SERIES.map(o => o.kind), SIZES.flatMap(() => ['bump', 'jump']))
  assert.ok(SIZES.every((s, k) => !k || s > SIZES[k - 1]))
  for (let x = 0; x < PERIOD; x += 0.37) for (const n of [-2, -1, 1, 5]) near(profile(x + n * PERIOD), profile(x), 1e-9)
  for (const o of SERIES) {
    const start = 50 + o.at; let top = 0
    for (let d = 0; d <= o.long; d += 0.001) top = Math.max(top, profile(start + d))
    near(top, o.size, 0.001, `${o.kind}`); assert.equal(profile(start - 0.01), 0); assert.equal(profile(start + o.long + 0.01), 0)
    assert.equal(obstacle(start + 0.1).size, o.size); assert.equal(obstacle(start + 0.1).start, start)
  }
})

test('a ramp ends 1 in 3 and drops at 45 degrees; the wheel, being round, rolls over the edge and never sinks into the ground', () => {
  const jump = SERIES.findLast(o => o.kind === 'jump'), lip = 50 + jump.at + jump.long - jump.size
  near((profile(lip - 0.01) - profile(lip - 0.02)) / 0.01, 0.33, 1e-3); near((profile(lip + 0.02) - profile(lip + 0.01)) / 0.01, -1, 1e-6)
  for (let x = 40; x < 40 + PERIOD; x += 0.0317) {
    const [high, ahead] = track.ground(x, DIRT.middle), h = 1e-5
    assert.ok(high >= profile(x) - 1e-3 && high <= jump.size + 1e-3, `${x}: ${high}`)
    near(ahead, (track.ground(x + h, DIRT.middle)[0] - track.ground(x - h, DIRT.middle)[0]) / (2 * h), 1e-3)
  }
  // just past the lip the wheel stands on the edge: a circle about it, r - sqrt(r^2 - d^2) down for a lip on level ground; at 45 degrees it is on the face
  assert.ok(track.ground(lip + 0.05, DIRT.middle)[0] > profile(lip + 0.05) + 0.02)
})

test('which ground: the paved road to 3.2 m either side with its own bumps, then level grass, then the dirt from 6 to 10 m to the right', () => {
  const top = 50 + SERIES[0].long / 2, road = () => 0.033
  assert.equal(height(top, 0, road), 0.033); assert.equal(height(top, PAVED, road), 0.033); assert.equal(height(top, 4.5, road), 0); assert.equal(height(top, -8, road), 0)
  near(height(top, 8, road), SIZES[0], 1e-4); assert.equal(height(top, 10.1, road), 0)
  // its obstacles run out to nothing at its edges, without a step
  let last = 0; for (let z = 5.9; z < 10.1; z += 0.001) { const h = height(top, z, road); assert.ok(Math.abs(h - last) < 4e-4); last = h }
})

// ---- riding on it ----------------------------------------------------------------------------------------------------------

test('level dirt rides as the paved road does, and off the dirt nothing is touched: the same numbers to the last bit', () => {
  const plain = new Wheel(RIDER.wheel), dirt = on(() => [0, 0], RIDER.wheel).wheel, paved = new Wheel(RIDER.wheel)
  paved.terrain = new Dirt(suspended(RIDER.carried), track)
  for (let k = 0; k < 3 / DT; k++) for (const w of [plain, dirt, paved]) { w.lean = 0.03; w.tip = 0.02; w.step(DT, 2000 * w.pitch + 250 * w.rate) }
  assert.ok(plain.velocity > 0.5 && !plain.fallen)
  near(dirt.velocity, plain.velocity, 2e-3); near(dirt.pitch, plain.pitch, 1e-4); near(dirt.place[0], plain.place[0], 5e-3); near(dirt.place[1], plain.place[1], 5e-3)
  for (const name of ['position', 'velocity', 'pitch', 'rate', 'roll', 'heading', 'acceleration', 'speed']) assert.equal(paved[name], plain[name], name)
  assert.deepEqual(paved.sensor(), plain.sensor()); assert.deepEqual(paved.place, plain.place)
})

test('coasting up a long hill 0.5 m high: 5 m/s falls to 3.94 m/s at the top, and comes back', () => {
  // energy: 1/2 (107.9 + 0.2 / 0.229^2) (25 - v^2) = 107.9 x 9.81 x 0.5. Moving weight 111.71 kg: v^2 = 25 - 1058.5 / 111.71 = 15.52, v = 3.94 m/s
  const top = Math.sqrt(25 - 2 * 107.9 * G * 0.5 / (107.9 + 0.2 / PLAIN.radius ** 2))
  const { wheel } = on(x => x < 0 || x > 40 ? [0, 0] : [0.25 * (1 - Math.cos(Math.PI * x / 20)), 0.25 * Math.PI / 20 * Math.sin(Math.PI * x / 20)], PLAIN, 5)
  for (let k = 0; k < 2e5 && wheel.place[0] < 20; k++) wheel.step(DT, 0)
  near(wheel.velocity, top, 0.01, 'at the top')
  for (let k = 0; k < 2e5 && wheel.place[0] < 42; k++) wheel.step(DT, 0)
  near(wheel.velocity, 5, 0.01, 'down again')
})

// Up a straight ramp of 1 in 4 at 4 m/s, held at that speed, off its lip and down to level ground `drop` below the lip
function leap(drop, speed = 4, damping = { compression: 0, rebound: 0 }) {
  const all = on(x => x < 6 ? [0.25 * x, 0.25] : [1.5 - drop, 0], { ...PLAIN, bodyInertia: 1e6 }, speed, damping), { wheel, suspension, dirt } = all, weight = 107.9 * G
  // (the body too heavy to turn, so that the torque on the ramp does not tip it over)
  // started on the ramp with everything already going up at 1 in 4
  suspension.step(1e-9, 0); wheel.place = [1, 0]; suspension.set(0.25, 0)
  let took = null, down = null, most = 0
  const settle = suspension.compression; suspension.compression = suspension.rebound = 4000          // no bounce left at the lip
  while (wheel.place[0] < 5.99 && !wheel.fallen) wheel.step(DT, weight * 0.25 * wheel.radius / Math.sqrt(1.0625) + 4000 * (speed - wheel.velocity))
  suspension.compression = damping.compression ?? settle; suspension.rebound = damping.rebound ?? settle
  all.used = suspension.used
  for (let t = 0; t < 1.5; t += DT) { wheel.step(DT, 0); if (dirt.air && took === null) took = t; if (took !== null && !dirt.air && down === null) down = t - took; if (down !== null) most = Math.max(most, suspension.used) }
  return { ...all, flight: down, most }
}

test('off a lip 0.4 m up at 4 m/s, going up 1 m/s: 0.398 s in the air, 1.59 m far, down at 2.91 m/s', () => {
  // the common centre of all the weights rises at 1 m/s and falls under gravity. The wheel first hangs down by the sag, 22.2 mm,
  // of which the centre's part is 99.9 / 107.9: the wheel is 20.6 mm lower under it, and has 0.3794 m left to fall
  //   0.3794 + t - 4.905 t^2 = 0: t = (1 + sqrt(1 + 7.4446)) / 9.81 = 0.39817 s; 4 m/s x that = 1.593 m; 9.81 x t - 1 = 2.906 m/s
  const { dirt, flight, wheel } = leap(0.4), t = (1 + Math.sqrt(1 + 4 * 4.905 * 0.3794)) / 9.81
  near(t, 0.39817, 1e-4)
  near(flight, t, 0.004); near(dirt.last.air, t, 0.004); near(dirt.last.far, 4 * t, 0.02); near(dirt.last.down, G * t - 1, 0.04)
  near(wheel.velocity, 4, 0.02)
})

test('the landing goes into the spring: with no damping its energy says how far it is pushed in, and when it reaches the stop', () => {
  // from fully out, landing at v: 1/2 k used^2 = 1/2 m v^2 + m g used. The stop is reached when v^2 > k travel^2 / m - 2 g travel:
  // 44115 x 0.007744 / 99.9 - 1.72656 = 1.6932, so from 1.301 m/s on
  const k = new Linkage(PUBLISHED).stiffness(0), m = RIDER.carried, most = Math.sqrt(k * 0.088 ** 2 / m - 2 * G * 0.088)
  near(most, 1.301, 2e-3)
  // held up by hand with the wheel hanging, and let go: a fall of h lands at sqrt(2 g h)
  const fall = h => {
    const { wheel, suspension, dirt } = on(() => [0, 0], PLAIN, 0, { compression: 0, rebound: 0 })
    wheel.step(DT, 0); suspension.used = 0; suspension.set(h, 0); dirt.air = DT
    let used = 0, down = false
    for (let t = 0; t < 0.6; t += DT) { wheel.step(DT, 0); down ||= !dirt.air; if (down) used = Math.max(used, suspension.used) }
    return { used, hits: suspension.hits, down: dirt.last.down, struck: suspension.struck }
  }
  const low = fall(0.05), v = Math.sqrt(2 * G * 0.05), sum = (m * G + Math.sqrt((m * G) ** 2 + k * m * v * v)) / k
  near(low.down, v, 0.01); near(low.used, sum, 0.001); assert.equal(low.hits, 0)
  assert.equal(fall(most ** 2 / 2 / G * 0.95).hits, 0)
  const hard = fall(0.2)
  assert.equal(hard.hits, 1); assert.equal(hard.used, 0.088)
  near(hard.struck, Math.sqrt(2 * G * 0.2 - most ** 2), 0.02)            // what the spring did not take: sqrt(3.924 - 1.693) = 1.494 m/s
})

test('in the air the motor spins the wheel freely and turns the body the other way; on landing spin and speed meet', () => {
  const { wheel, suspension, dirt } = on(() => [0, 0], PLAIN, 3)
  wheel.step(DT, 0); suspension.used = 0; suspension.set(0.5, 0); dirt.air = DT
  const spin = wheel.spun; near(spin, 3 / wheel.radius, 1e-9)
  for (let k = 0; k < 1600; k++) wheel.step(DT, 5)                        // 5 N m for 0.1 s
  near(wheel.spun - spin, 5 * 0.1 / 0.2, 1e-6); near(wheel.rate, -5 * 0.1 / wheel.about, 1e-6); near(wheel.velocity, 3, 1e-9)
  near(wheel.speed, wheel.spun - wheel.rate, 1e-12)                       // what the motor turns at
  const felt = wheel.sensor().accel; near(felt[2], 0, 0.02); near(felt[0], 0, 0.02)                              // weightless
  // it lands spinning faster than it rides by 2.5 rad/s: the turning part, 0.2 / r^2 kg, shares its extra speed with all of the weight
  const extra = 0.2 / wheel.radius ** 2, meet = (107.9 * 3 + extra * wheel.spun * wheel.radius) / (107.9 + extra)
  for (let k = 0; k < 2e4 && dirt.air; k++) wheel.step(DT, 0)
  near(wheel.velocity, meet, 1e-3); near(wheel.spun * wheel.radius, meet, 1e-3)
})

test('in the air the motor turns the shell alone, not the rider: weightless feet hold no pedal; on landing they are one again', () => {
  // the shell about the axle: 0.6 + 25 x 0.1^2 = 0.85 kg m^2. 5 N m for 20 ms turn it at 5 x 0.02 / 0.85 = 0.1176 rad/s, and the wheel by 5 x 0.02 / 0.2 = 0.5 rad/s
  const { wheel, suspension, dirt } = on(() => [0, 0], RIDER.wheel, 0); dirt.rider = RIDERS[0]
  wheel.step(DT, 0); suspension.used = 0; suspension.set(0.3, 0); dirt.air = DT; wheel.step(DT, 0)
  const spin = wheel.spun, rate = wheel.rate; for (let k = 0; k < 0.02 / DT; k++) wheel.step(DT, 5)
  near(wheel.rate - rate, -5 * 0.02 / 0.85, 1e-3); near(wheel.spun - spin, 0.5, 1e-6)
  for (let k = 0; k < 0.1 / DT; k++) wheel.step(DT, 0)
  assert.ok(dirt.air); assert.ok(wheel.pitch < -0.01); near(wheel.pitch + wheel.lean, 0, 1e-3, 'where the rider is')
  // down again the shell's turning is shared with a body of 68.7 kg m^2 in all: next to nothing is left of it
  const last = wheel.rate; while (dirt.air) wheel.step(DT, 0)
  near(wheel.rate, last * 0.85 / wheel.about, 0.01)
})

test('in the air gravity turns nothing: a rider leaning 5 degrees ahead, with no torque, stays at that angle', () => {
  // on the ground the same lean would turn the body at 99.9 x 9.81 x 0.670 x sin 5 / (68.7 - 67.0^2 / 111.7) = 2.0 rad/s^2: 23 degrees a second after 0.2 s.
  // In the air only the 5 ms over which the fall is felt are left of it: 2.0 x 0.005 = 0.01 rad/s, about half a degree a second
  const { wheel, suspension, dirt } = on(() => [0, 0], { ...RIDER.wheel, drag: 0 }, 4)
  wheel.lean = 5 * Math.PI / 180; wheel.step(DT, 57); suspension.used = 0; suspension.set(1, 0); dirt.air = DT
  const spin = wheel.spun; for (let k = 0; k < 0.2 / DT; k++) wheel.step(DT, 0)
  assert.ok(dirt.air > 0.19); near(wheel.rate, 0, 0.02); near(wheel.pitch, 0, 0.004); near(wheel.spun, spin, 1e-9)
})

test('in the air the rider brings the legs back under the weight: thrown forward at 60 degrees a second, they land as they lean', () => {
  // like a swing with just enough damping, of 12 a second: from x0 beyond the wanted lean, turning at v, x(t) = (x0 + (v + 12 x0) t) e^(-12 t).
  // From 5 degrees beyond it at 60 degrees a second: after 0.1 s (5 + 120 x 0.1) x 0.3012 = 5.12, after 0.3 s (5 + 36) x 0.02732 = 1.12 degrees. Left alone it would be 23
  const { wheel, suspension, dirt } = on(() => [0, 0], { ...RIDER.wheel, drag: 0 }, 6), deg = Math.PI / 180; dirt.rider = RIDERS[0]
  wheel.poise = POISE; wheel.asked = 3 * deg; wheel.lean = 8 * deg; wheel.step(DT, 0)
  suspension.used = 0; suspension.set(2, 0); dirt.air = DT; suspension.knees.speed = 0; wheel.lean = 8 * deg - wheel.pitch; wheel.rate = 60 * deg
  const beyond = () => (wheel.pitch + wheel.lean) / deg - 3
  for (let k = 0; k < 0.1 / DT; k++) wheel.step(DT, 0); near(beyond(), 5.12, 0.15)
  for (let k = 0; k < 0.2 / DT; k++) wheel.step(DT, 0); near(beyond(), 1.12, 0.15); assert.ok(dirt.air > 0.29)
})

test('the knees: at rest they carry the rider, and a landing bends them as far as its energy says', () => {
  // the spring carries 74.9 kg at 3 % of 1.626 m, s = 48.78 mm. Landing at v on straight legs, no damping:
  // bent = s (1 + sqrt(1 + v^2 / (g s))). They are through at 162.6 mm when v^2 = g s ((162.6 / 48.78 - 1)^2 - 1): v = 1.458 m/s
  const s = 0.03 * 1.626, land = v => { const knees = new Knees(RIDERS[0]); knees.damping = 0; knees.bent = 0; knees.speed = -v; let most = 0
    for (let k = 0; k < 0.4 / DT; k++) { knees.step(DT, knees.push(0), 0, 1e9); most = Math.max(most, knees.bent) } return { knees, most } }
  const rest = new Knees(RIDERS[0]); for (let k = 0; k < 1 / DT; k++) rest.step(DT, rest.push(0), 0, 1e9)
  near(rest.bent, s, 1e-6); near(rest.push(0), 74.9 * G, 0.01)
  near(land(1).most, s * (1 + Math.sqrt(1 + 1 / (G * s))), 1e-3); assert.equal(land(1.4).knees.hits, 0)
  const hard = land(2).knees; assert.ok(hard.hits >= 1); near(hard.reach, 0.1626, 1e-9)
})

test('with knees: all three weights fall together, standing still nothing moves, and a landing that bends the knees right through throws the rider off', () => {
  const all = on(() => [0, 0]), { wheel, suspension, dirt } = all; dirt.rider = RIDERS[0]
  for (let k = 0; k < 0.5 / DT; k++) wheel.step(DT, 0)
  near(suspension.used, suspension.sag, 1e-5); near(suspension.knees.bent, 0.04878, 1e-4)
  // thrown up at 1 m/s: the common centre goes up and down as one stone. mass x speed of all three = 107.9 x (1 - 9.81 t)
  suspension.set(1, 1); const { knees } = suspension; knees.speed = 1; dirt.air = DT
  // (the shell's own speed is still 0: 25 kg x 0 + 74.9 + 8 = 82.9 kg m/s at the start)
  for (let k = 0; k < 0.05 / DT; k++) wheel.step(DT, 0)
  const speed = suspension.climb - suspension.rate
  near(25 * speed + 74.9 * knees.speed + 8 * suspension.climb, 82.9 - 107.9 * G * 0.05, 0.02); assert.ok(dirt.air > 0.05)
  // let fall from 0.3 m the rider stays on, from 1.2 m not: the wheel is down
  const drop = h => { const { wheel, suspension, dirt } = on(() => [0, 0]); dirt.rider = RIDERS[0]; wheel.step(DT, 0); suspension.used = 0; suspension.set(h, 0); dirt.air = DT
    let most = 0; for (let k = 0; k < 1 / DT && !wheel.fallen; k++) { wheel.step(DT, 0); most = Math.max(most, suspension.knees?.bent ?? 0) } wheel.step(DT, 0); return { fallen: wheel.fallen, thrown: dirt.last.thrown, most, knees: suspension.knees } }
  const low = drop(0.3), high = drop(1.2)
  assert.deepEqual([low.fallen, low.thrown], [false, false]); assert.ok(low.most > 0.1 && low.most < 0.16, `${low.most}`)
  assert.deepEqual([high.fallen, high.thrown, high.knees], [true, true, null])
})

test('a wheel that falls in the air, is held, or rides off the dirt is given back: nothing is left of it in the paved road\'s sums', () => {
  const { wheel, suspension, dirt } = on(() => [0, 0], PLAIN, 3)
  wheel.step(DT, 0); suspension.set(0.5, 0); dirt.air = DT; wheel.step(DT, 0); assert.ok(dirt.air > 0)
  wheel.pitch = 1; wheel.step(DT, 0); assert.ok(wheel.fallen); wheel.step(DT, 0)
  assert.deepEqual([dirt.air, wheel.felt, wheel.spun, wheel.speed], [0, null, null, 0])
  const real = new Wheel(PLAIN); real.velocity = 2; real.place = [10, 6.0001]; real.heading = -0.5; real.terrain = new Dirt(suspended(RIDER.carried), track)
  real.step(DT, 0); assert.ok(real.felt > 0); for (let k = 0; k < 10; k++) real.step(DT, 0)
  assert.ok(real.place[1] < 6); assert.deepEqual([real.felt, real.spun], [null, null])
})
