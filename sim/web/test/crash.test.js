// A crash as the page gets it: a ride in the page's worker that ends in one, and where the drawing (fallen.js) puts the parts.
// The rides need a controller file. Run: node --test sim/web/test/crash.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { ride, more } from './riding.js'
import { groups, arrange, restored, limbs, watched } from '../fallen.js'
import { wheelParts } from '../wheel.js'
import { riderParts, joints } from '../rider.js'
import { pose } from '../model.js'
import { multiply, apply } from '../matrix.js'
import { RIDERS } from '../../engine/rider.js'
import { Wheel } from '../../engine/wheel.js'
import { Crash } from '../../engine/crash.js'
import { ridden } from '../../engine/rider.js'

const RISE = 0.0824, near = (a, b, by, what = '') => assert.ok(Math.abs(a - b) <= by, `${what} ${a}, not ${b}`)
// The lowest point of each part, by name, where these groups have it
function lowest(list, at) {
  return Object.fromEntries(list.map(p => { const m = multiply(at[p.group], p.place), all = p.shape.positions; let y = 1e9; for (let i = 0; i < all.length; i += 3) y = Math.min(y, m[1] * all[i] + m[5] * all[i + 1] + m[9] * all[i + 2] + m[13]); return [p.name, y] }))
}
// A wheel with this rider, going over like this
function over(who, how) {
  const wheel = new Wheel(ridden(who).wheel); wheel.crash = new Crash(); wheel.crash.who = who; Object.assign(wheel, how, { fallen: true }); wheel.crash.begin(wheel); return wheel
}

test('as the crash begins, the wheel is drawn where it was', () => {
  const how = { velocity: 5, pitch: 0.7, roll: 0.1, heading: 0.4, place: [3, 1], position: 2 }, wheel = over(RIDERS[0], how)
  const now = groups({ crash: wheel.crash.shown(), rise: RISE }, null), then = pose({ x: 3, z: 1, heading: 0.4, roll: 0.1, pitch: 0.7, spin: 2 / wheel.radius, rise: RISE })
  for (const name of ['wheel', 'fork', 'shell', 'spring']) now[name].forEach((v, k) => near(v, then[name][k], 2e-3, name))        // our tyre is round across, and touches a little differently
})

test('through whole falls nothing is drawn far under the road, and at the end both lie or stand on it; afterwards every part is back', () => {
  for (const who of RIDERS.slice(0, 2)) for (const how of [{ velocity: 8, pitch: 0.785, rate: 2.5 }, { velocity: 8, pitch: -0.785, rate: -2.5 }, { velocity: 4, roll: 0.75, rollRate: 1 }, { velocity: 1.4, pitch: 0.3, rate: 0 }]) {
    const wheel = over(who, how), list = [...wheelParts(), ...riderParts(who)], first = list.map(p => p.place)
    for (let k = 0; k < 40 * 16000 && !wheel.crash.done; k++) {
      wheel.step(1 / 16000, 0)
      if (k % 1600) continue
      const crash = wheel.crash.shown(); arrange(list, crash, who)
      const low = lowest(list, groups({ crash, rise: RISE }, who)), under = Object.entries(low).sort((a, b) => a[1] - b[1])[0]
      assert.ok(under[1] > -0.09, `${under} at ${crash.time} s, ${JSON.stringify(how)}`)        // a hard strike squeezes the tyre, and our corners are not quite the drawing's
    }
    const crash = wheel.crash.shown(); assert.ok(crash.done); arrange(list, crash, who)
    const low = lowest(list, groups({ crash, rise: RISE }, who)), body = Math.min(...list.filter(p => ['rider', 'feet'].includes(p.group)).map(p => low[p.name])), machine = Math.min(...wheelParts().map(p => low[p.name]))
    near(body, 0, 0.05, `the rider, ${crash.rider.mode}`); near(machine, 0, 0.04, 'the wheel')
    restored(list); list.forEach((p, k) => assert.deepEqual(p.place, first[k], p.name))
  }
})

test('the limbs keep their length however they are bent, and a knee bends the shin back', () => {
  const who = RIDERS[1], j = joints(who), long = (a, b) => Math.hypot(...a.map((v, k) => v - b[k]))
  const l = limbs(who, { hip: [0, 1], knee: [0, 1.2], shoulder: [0, 2], out: [0, 0.5], elbow: [0, 1] }, 1)
  near(long(l.hip, l.knee), long(j.hip, j.knee), 1e-9); near(long(l.knee, l.ankle), long(j.knee, j.ankle), 1e-9); near(long(l.shoulder, l.elbow), long(j.shoulder, j.elbow), 1e-9); near(long(l.elbow, l.wrist), long(j.elbow, j.wrist), 1e-9)
  assert.ok(l.knee[0] > l.hip[0] && l.ankle[0] < l.knee[0])
})

test('the camera looks between the wheel and the rider, further off as they part', () => {
  const crash = { axle: [1, 0.2, 0], rider: { place: [5, 0.1, 3] }, heading: 0.3, time: 2 }
  const view = watched({ crash }); assert.deepEqual([view.x, view.z, view.heading], [3, 1.5, 0.3]); near(view.further, 4.5, 1e-9)
  const gone = watched({ crash: { ...crash, axle: [25, 0.2, 3] } }); assert.deepEqual([gone.x, gone.z, gone.further], [25, 3, 0])
  assert.deepEqual([watched({ crash }, true).x, watched({ crash }, true).further], [1, 0])
})

test('a ride that ends in a crash: it plays out in time, the rider goes down, the banner tells it when it is over, and Reset starts again', more, async () => {
  await ride({ mass: 74.9, height: 1.626 }, async ({ send, until, pass, last, states, says }) => {
    assert.equal(last().crash, null)
    send({ lean: 0.06 }); await until(s => s.kmh > 15, 40); send({ lean: 0, tip: 1.5 })
    await until(s => s.fallen); const at = states.findIndex(s => s.fallen), before = says.length
    await until(s => s.crash.done, 40); await pass(0.5)
    const fall = states.slice(at)
    // one picture every 20 ms, none far from the one before: the wheel and the rider move, they do not jump
    for (let k = 1; k < fall.length; k++) for (const place of [s => s.crash.axle, s => s.crash.rider.place]) {
      const [a, b] = [place(fall[k - 1]), place(fall[k])]; assert.ok(Math.hypot(...a.map((v, i) => v - b[i])) < 0.3, `${fall[k].time}`)
    }
    assert.ok(fall[0].kmh > 5 && last().kmh === 0 && last().fallen && Math.abs(last().roll) > 1); assert.ok(fall.some(s => s.crash.rider.mode === 'slides'))
    assert.equal(last().crash.rider.mode, 'lies'); assert.equal(last().driven, false)
    assert.ok(says.slice(before - 1).some(s => /^Going down/.test(s))); assert.match(says.at(-1), /^The wheel went over to the right at 1\d km\/h\. .*rest after .* The rider went down.* "Reset" starts again\.$/)
    const place = [last().x, last().z]
    send({ stand: true, tip: 0 }); await until(s => !s.fallen && s.driven, 20); await pass(2)
    assert.equal(last().crash, null); assert.ok(last().aboard && Math.abs(last().kmh) < 0.5 && Math.abs(last().roll) < 0.02); near(last().x, place[0], 0.3); near(last().z, place[1], 0.3)
  })
})
