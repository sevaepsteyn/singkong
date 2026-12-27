// The dirt road's small sizes, ridden as somebody at the page does it: the lean comes from the keys (../keys.js) and is kept, so the speed is
// whatever that lean gives, up to about 25 km/h; or it is let go with Space before an obstacle. The bumps and jumps of 10 and 22 cm must be ridden over.
// In the page's worker with KingSong's 2.55, the average female. Run: node --test sim/web/test/jumps.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { ride, more, DEGREES } from './riding.js'
import { RIDERS } from '../../engine/rider.js'
import { leaned } from '../keys.js'

const TICK = 0.1

// Onto the dirt and along it with the keys. keys(state): which of ahead (-1, 0, 1) and upright (Space) are held. Steering is by the keys' way of leaning
// to the side, but finely. Until x, or until the wheel is down. Returns the obstacles met
async function along({ send, until, last }, keys, to) {
  let at = { lean: 0, tip: 0 }; const met = new Map()
  while (last().x < to && !last().fallen) {
    const s = last(), want = Math.max(-0.5, Math.min(0.5, (8 - s.z) * 0.2)), t = s.time, held = keys(s, at.lean)
    at = { lean: leaned(at, { ahead: 0, side: 0, ...held }, TICK).lean, tip: Math.max(-20, Math.min(20, (want - s.heading) * 30)) }
    send({ lean: at.lean / DEGREES, tip: at.tip / DEGREES, stopping: Boolean(held.upright) })          // Space also brakes, as on the page
    await until(s => { if (s.obstacle) met.set(s.obstacle.start, s.obstacle); return s.time > t + TICK - 0.01 })
  }
  return [...met.values()]
}
const told = (met, s) => `${met.map(o => `${o.kind} ${o.size * 100} cm at ${o.kmh.toFixed(0)} km/h`).join(', ')}; pitch ${(s.pitch * DEGREES).toFixed(0)}, thrown ${s.obstacle?.thrown}, x ${s.x.toFixed(0)}`

// The key is held until the lean is this many degrees, and again when the wheel is slower than `slow`; let go with Space above `fast` [km/h]
const cruise = (lean, slow, fast) => (s, at) => s.kmh > fast ? { upright: true } : at < lean && s.kmh < slow ? { ahead: 1 } : {}

for (const [name, keys, least] of [
  ['a lean of 3 degrees that is kept', cruise(3, 99, 99), 20],
  ['a lean of 5 degrees, let go with Space at 24 km/h and taken up again at 20', cruise(5, 20, 24), 17],
  ['a lean of 5 degrees, let go with Space just before every obstacle', (s, at) => { const d = (s.x - 50 + 200) % 20; return d > 16 && s.x > 40 || d < 6 && s.x > 49 ? { upright: true } : cruise(5, 24, 25)(s, at) }, 15],
]) test(`the bumps and jumps of 10 and 22 cm with ${name}`, more, () => ride(RIDERS[0], async page => {
  const met = await along(page, keys, 126), s = page.last()
  assert.ok(!s.fallen, `the wheel is down: ${told(met, s)}`)
  assert.deepEqual(met.map(o => [o.kind, o.size]), [['bump', 0.1], ['jump', 0.1], ['bump', 0.22], ['jump', 0.22]])
  assert.ok(met.every(o => !o.thrown)); assert.ok(met.at(-1).kmh > least, told(met, s))
}))
