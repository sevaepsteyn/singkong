// The motor drive and warning 18 on a ride in the page's worker: a hard pull raises the percent, and over the load setting the program
// itself sets its warning bit. Needs a controller file; takes about 10 s. Run: node --test sim/web/test/dials-ride.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { ride, more, RIDER } from './riding.js'
import { setting } from '../settings.js'

test('a hard pull raises the motor drive, over the load setting the warning comes, and off there is nothing', more, () => ride(RIDER, async ({ send, until, pass, last, told, states }) => {
  send({ settings: true }); await until(() => told.some(t => t.settings))
  send({ commands: setting('load').write(30, told.at(-1).settings) }); await until(s => s.dials.tilts === 30)
  assert.deepEqual([last().dials.limit, last().dials.set, last().dials.warnings], [20, 20, []])
  const still = last().dials.drive; assert.ok(still < 15, `standing: ${still} %`)
  send({ lean: 0.12, pushing: true }); await until(s => s.dials.warnings.includes(18), 25)
  assert.ok(Math.max(...states.slice(-25).map(s => s.dials.drive)) > 30, 'the program saw more than the 30 % that was set')
  send({ lean: 0, pushing: false, stopping: true }); await until(s => Math.abs(s.kmh) < 1, 40); await pass(3); assert.ok(last().dials.drive < 15 && !last().dials.warnings.includes(18))
  send({ button: true }); await pass(3); send({ button: false }); await until(s => !s.powered, 15); assert.equal(last().dials, null)
}))
