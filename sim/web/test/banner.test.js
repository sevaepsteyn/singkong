// The orange bar at the top: what the ride says, and over it for a while a notice such as a refused file
import test from 'node:test'
import assert from 'node:assert/strict'
import { Banner } from '../banner.js'

// A bar with a clock of its own: run() lets the waiting time pass
const made = () => { const shown = [], waits = new Map(); let n = 0
  const banner = new Banner(text => shown.push(text), { after: fn => { waits.set(++n, fn); return n }, cancel: k => waits.delete(k) })
  return { banner, now: () => shown.at(-1), run: () => { const all = [...waits.values()]; waits.clear(); for (const fn of all) fn() } } }

test('a notice is seen though the ride speaks, and the ride\'s own words come back after it', () => {
  const { banner, now, run } = made()
  banner.ride('The wheel is off.'); banner.notice('Refused.', 10); assert.equal(now(), 'Refused.')
  banner.ride('Hold P.'); assert.equal(now(), 'Refused.')
  run(); assert.equal(now(), 'Hold P.')
})

test('a second notice has its own time, one without a time stays until it is taken away, and nothing to say is null', () => {
  const { banner, now, run } = made()
  banner.notice('One.', 10); banner.notice('Two.'); run(); assert.equal(now(), 'Two.')
  banner.notice(null); assert.equal(now(), null)
})
