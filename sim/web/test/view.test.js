// The parts of the view that can be checked without a browser: the picture on the display, the light strips, the sky for a
// time of day and the rate meter. Run: node --test sim/web/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { dots, text, lights } from '../screen.js'
import { sky } from '../sky.js'
import { Meter } from '../meter.js'
import { History } from '../history.js'
import { gauge } from '../gauge.js'
import { spoken, Heard } from '../sound.js'
import { pose, RADIUS } from '../model.js'
import { wheelParts } from '../wheel.js'
import { riderParts } from '../rider.js'
import { apply, multiply } from '../matrix.js'

const parts = () => [...wheelParts(), ...riderParts()]
const near = (a, b, by = 1e-6) => assert.ok(Math.abs(a - b) <= by, `${a}, expected ${b}`)
const RIDING = { screen: 3, kmh: 25, amps: 7, volts: 79, error: 0, battery: [80, 60], percent: true, charging: false, page: 0, voice: 0,
  braking: false, turning: [false, false], alarm: false, padlock: false, stop: false, warning: false, lightsOff: false, miles: false }
const lit = rows => [...rows].reduce((n, row) => n + row.toString(2).replace(/0/g, '').length, 0)
const top = rows => [...rows].slice(0, 12)

test('the screen is 16 rows of 16 dots, dark with nothing to show and when the controller says off', () => {
  for (const rows of [dots(null), dots({ ...RIDING, screen: 7 })]) { assert.equal(rows.length, 16); assert.equal(lit(rows), 0) }
  assert.ok([...dots(RIDING)].every(row => row >= 0 && row < 65536))
})

test('riding it shows the speed, the volts or the amps by the page, and miles as the display works them out', () => {
  assert.deepEqual(top(dots(RIDING)), top(text('25'))); assert.ok(lit(text('25')) > 10)
  assert.notDeepEqual(top(dots(RIDING)), top(dots({ ...RIDING, kmh: 26 })))
  assert.deepEqual(top(dots({ ...RIDING, page: 1 })), top(text('79V')))
  assert.deepEqual(top(dots({ ...RIDING, page: 5 })), top(text('7A')))
  assert.deepEqual(top(dots({ ...RIDING, miles: true })), top(text('15')))                  // 25 x 0.62 = 15.5, the fraction dropped
})

test('text is drawn in the middle, and a sign it does not know is left blank', () => {
  const one = text('1'), columns = [...Array(16).keys()].filter(c => [...one].some(row => row >> c & 1))
  assert.ok(columns[0] >= 5 && columns.at(-1) <= 10, `columns ${columns}`)
  assert.equal(lit(text('?')), 0)
})

test('an error number is shown at a standstill only', () => {
  assert.deepEqual(top(dots({ ...RIDING, kmh: 0, error: 5 })), top(text('E5')))
  assert.deepEqual(top(dots({ ...RIDING, error: 5 })), top(text('25')))
})

test('standing with the battery screen it shows the mean of the two batteries, as percent or as volts', () => {
  assert.deepEqual(top(dots({ ...RIDING, screen: 0 })), top(text('70%')))
  assert.deepEqual(top(dots({ ...RIDING, screen: 0, percent: false })), top(text('79V')))
})

test('the bar along the bottom is as long as the battery is full, and blinks on a battery warning', () => {
  const bar = rows => lit([...rows].slice(13))
  assert.ok(bar(dots({ ...RIDING, battery: [100, 100] })) > bar(dots(RIDING)) && bar(dots(RIDING)) > bar(dots({ ...RIDING, battery: [10, 10] })))
  const warned = { ...RIDING, warning: true }
  assert.deepEqual([bar(dots(warned, 0.1)) > 0, bar(dots(warned, 0.6))], [true, 0])
  assert.equal(bar(dots(RIDING, 0.6)), bar(dots(RIDING, 0.1)))
})

test('locked it shows a padlock only when the controller asks; starting and stopping it shows 16', () => {
  assert.equal(lit(dots({ ...RIDING, screen: 4 })), 0)
  assert.ok(lit(dots({ ...RIDING, screen: 4, padlock: true })) > 20)
  assert.deepEqual([...dots({ ...RIDING, screen: 1 })], [...text('16')]); assert.deepEqual([...dots({ ...RIDING, screen: 9 })], [...text('16')])
})

test('the strips are dark with nothing to show, red and fading at the third alarm, and dark when the lights are switched off', () => {
  assert.deepEqual(lights(null, 0), { left: [0, 0, 0], right: [0, 0, 0] })
  const a = lights({ ...RIDING, alarm: true }, 0.1), b = lights({ ...RIDING, alarm: true }, 0.6)
  assert.ok(a.left[0] > 0.2 && a.left[1] === 0 && a.left[2] === 0); assert.notEqual(a.left[0], b.left[0]); assert.deepEqual(a.left, a.right)
  assert.deepEqual(lights({ ...RIDING, alarm: true, lightsOff: true }, 0.1), { left: [0, 0, 0], right: [0, 0, 0] })
})

test('riding, standing, charging and an error each have their own light, and an error shows at a standstill only', () => {
  const at = status => lights(status, 0.3).left.join()
  const kinds = [RIDING, { ...RIDING, kmh: 0 }, { ...RIDING, kmh: 0, charging: true }, { ...RIDING, kmh: 0, error: 5 }].map(at)
  assert.equal(new Set(kinds).size, 4)
  assert.equal(at({ ...RIDING, error: 5 }), at(RIDING))
  const error = lights({ ...RIDING, kmh: 0, error: 5 }, 0.3).left; assert.ok(error[0] > error[1] && error[0] > error[2])
})

test('braking is red on both sides and turning blinks amber on one, even with the lights switched off', () => {
  const braking = lights({ ...RIDING, braking: true, lightsOff: true }, 0.3)
  assert.deepEqual(braking.left, braking.right); assert.ok(braking.left[0] > 0.8 && braking.left[2] === 0)
  const turning = lights({ ...RIDING, turning: [true, false] }, 0.1), plain = lights(RIDING, 0.1)
  assert.ok(turning.left[0] > 0.8 && turning.left[1] > 0.3 && turning.left[2] === 0); assert.deepEqual(turning.right, plain.right)
  assert.deepEqual(lights({ ...RIDING, turning: [true, false] }, 0.5).left, lights(RIDING, 0.5).left)             // the off half of the blink
  assert.deepEqual(lights({ ...RIDING, turning: [false, true] }, 0.1).left, plain.left)
})

test('the sun is overhead at noon, on the horizon at 6 and 18, and under it at midnight; the hours go round', () => {
  near(sky(12).sun[1], 1, 1e-9); near(sky(6).sun[1], 0, 1e-9); near(sky(18).sun[1], 0, 1e-9); assert.ok(sky(0).sun[1] < -0.9)
  for (const hour of [0, 5.5, 9, 17.6, 21]) near(Math.hypot(...sky(hour).sun), 1, 1e-9)
  assert.deepEqual(sky(25), sky(1)); assert.deepEqual(sky(-2), sky(22))
})

test('the day is bright and blue with no stars, the night dark with stars, and every colour is a colour', () => {
  const noon = sky(12), night = sky(1)
  assert.deepEqual([noon.stars, night.stars, noon.dark, night.dark], [0, 1, false, true])
  assert.ok(noon.zenith[2] > noon.zenith[0] && noon.ground > night.ground * 3)
  assert.ok(night.sunLight.every(v => v < 0.3))
  for (let hour = 0; hour < 24; hour += 0.25) { const s = sky(hour)
    for (const name of ['sunLight', 'haze', 'mid', 'zenith', 'low', 'high']) assert.ok(s[name].length === 3 && s[name].every(v => v >= 0 && v <= 1), `${name} at ${hour}`)
    assert.ok(s.stars >= 0 && s.stars <= 1 && s.ground > 0) }
})

test('the meter gives the rate over its last two seconds, and nothing before it has two readings', () => {
  const frames = new Meter(2); assert.equal(frames.rate, null)
  frames.add(0, 0); assert.equal(frames.rate, null)
  for (let k = 1; k <= 180; k++) frames.add(k / 60, k)
  near(frames.rate, 60, 1e-6)
  const pace = new Meter(2)
  for (let t = 0; t <= 3; t += 0.1) pace.add(t, t)                                           // in step with the clock
  near(pace.rate, 1, 1e-6)
  for (let t = 3.1; t <= 6; t += 0.1) pace.add(t, 3 + (t - 3) * 0.3)                         // then at 0.3 of it
  near(pace.rate, 0.3, 1e-6)
  pace.clear(); assert.equal(pace.rate, null)
})

test('the suspension lifts the shell and the rider along the shell\'s own upright, and a bump lifts everything', () => {
  const still = pose(), up = pose({ rise: 0.05 }), point = [0, 0.3, 0]
  assert.deepEqual(up.wheel, still.wheel); assert.deepEqual(up.fork, still.fork)
  near(apply(up.shell, point)[1] - apply(still.shell, point)[1], 0.05); near(apply(up.rider, point)[1] - apply(still.rider, point)[1], 0.05)
  const tilted = pose({ rise: 0.05, pitch: 0.3 }), flat = pose({ pitch: 0.3 })
  near(apply(tilted.shell, point)[0] - apply(flat.shell, point)[0], 0.05 * Math.sin(0.3)); near(apply(tilted.shell, point)[1] - apply(flat.shell, point)[1], 0.05 * Math.cos(0.3))
  assert.deepEqual(tilted.fork, flat.fork)
  for (const group of ['wheel', 'fork', 'shell', 'spring', 'rider']) near(apply(pose({ ground: 0.04 })[group], point)[1] - apply(still[group], point)[1], 0.04)
})

test('the model has light strips on both sides, a display on top, four headlights, and the sliders the shell rides on', () => {
  const list = parts(), find = name => list.find(p => p.name === name)
  for (const name of ['left strip', 'right strip', 'display', 'left upper headlight', 'right lower headlight', 'tail light']) assert.equal(find(name).group, 'shell', name)
  for (const name of ['left slider', 'right slider']) assert.equal(find(name).group, 'fork', name)
  assert.ok(apply(find('left strip').place, [0, 0, 0])[2] < -0.1 && apply(find('right strip').place, [0, 0, 0])[2] > 0.1)
  // the slider still reaches into the shell with the suspension fully out
  const reach = apply(multiply(pose().fork, find('left slider').place), [0, 0.3, 0])[1]; assert.ok(reach > RADIUS + 0.25)
})

test('the history keeps the last minute of a live ride for the chart, and gives rows and ranges as a recording does', () => {
  const history = new History(60)
  assert.deepEqual([history.length, history.duration, history.range('kmh')], [0, 0, [0, 0]])
  for (let t = 0; t <= 100; t += 0.5) history.add({ time: t, kmh: t / 10, pitch: -t })
  assert.deepEqual([history.start, history.duration, history.length], [40, 60, 121])
  assert.deepEqual(history.row(0), { time: 40, kmh: 4, pitch: -40 }); assert.deepEqual(history.range('kmh'), [4, 10]); assert.deepEqual(history.range('pitch'), [-100, -40])
  history.add({ time: 100.01, kmh: 99 }); assert.equal(history.length, 121)                 // too soon after the last row: left out
  history.clear(); assert.equal(history.length, 0)
})

test('a voice message is spoken as its number and what it is for, and an unknown one as its number alone', () => {
  assert.match(spoken(11), /^Message 11\. .*speed/); assert.match(spoken(23), /light/i); assert.equal(spoken(99), 'Message 99.')
})

test('new beeps and voice messages are told apart from old ones', () => {
  const heard = new Heard()
  const message = (count, number) => ({ count, number })
  assert.deepEqual(heard.take({ beeps: 0 }), { beeps: 0, voice: 0 })
  assert.deepEqual(heard.take({ beeps: 2, voice: message(1, 11) }), { beeps: 2, voice: 11 })
  assert.deepEqual(heard.take({ beeps: 2, voice: message(1, 11) }), { beeps: 0, voice: 0 })             // no new message
  assert.deepEqual(heard.take({ beeps: 3, voice: message(1, 11) }), { beeps: 1, voice: 0 })
  assert.deepEqual(heard.take({ beeps: 3, voice: message(2, 11) }), { beeps: 0, voice: 11 })            // the same number again, as a new message
  assert.deepEqual(heard.take({ beeps: 0, voice: message(0, 0) }), { beeps: 0, voice: 0 })              // a new ride counts from 0
  assert.deepEqual(heard.take({ beeps: 1 }), { beeps: 1, voice: 0 })
})

test('the suspension\'s bar: 20 mm of 80 mm is a quarter of the way, the rest mark is at the sag, and the ends are kept', () => {
  const at = gauge({ used: 0.02, sag: 0.026, travel: 0.08 }); near(at.used, 0.25, 1e-12); near(at.rest, 0.325, 1e-12); assert.equal(at.stopped, false)
  assert.deepEqual(gauge({ used: 0.08, sag: 0.09, travel: 0.08 }), { used: 1, rest: 1, stopped: true })
  assert.deepEqual(gauge({ used: -0.001, sag: 0, travel: 0.08 }), { used: 0, rest: 0, stopped: false })
})
