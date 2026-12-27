// Of several requests on their way, which answers still count: the change of rider and the choice of programs in app.js.
// The orders of events are TLC's examples (docs/state-machines.md). Run: node --test sim/web/test/newest.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Newest, answered } from '../newest.js'

// The page's side of a change of rider, as app.js has it: the list's rider, the one taken to be on the wheel, and the requests
function page() {
  const asked = new Newest(), it = { list: 'a', rider: 'a', asks: [] }
  it.choose = rider => { it.list = rider; it.asks.push({ rider, number: asked.next() }) }
  it.hears = (ask, done) => { const what = answered({ done, number: ask.number }, asked); if (what === 'on') it.rider = ask.rider; if (what === 'back') it.list = it.rider }
  return it
}

test('only the last number given out is the newest', () => {
  const n = new Newest(), first = n.next(); assert.equal(n.is(first), true)
  const second = n.next(); assert.deepEqual([n.is(first), n.is(second)], [false, true])
})

test('two riders close together, the first refused and the second taken: the list shows the second', () => {
  const p = page(); p.choose('b'); p.choose('c')
  p.hears(p.asks[0], false); assert.equal(p.list, 'c', 'the old refusal put the list back')
  p.hears(p.asks[1], true); assert.deepEqual([p.list, p.rider], ['c', 'c'])
})

test('the first taken and the second refused: the list goes back to the first, who is on the wheel', () => {
  const p = page(); p.choose('b'); p.choose('c')
  p.hears(p.asks[0], true); assert.deepEqual([p.list, p.rider], ['c', 'b'])
  p.hears(p.asks[1], false); assert.deepEqual([p.list, p.rider], ['b', 'b'])
})

test('one alone: taken it is on, refused the list goes back', () => {
  const p = page(); p.choose('b'); p.hears(p.asks[0], false); assert.deepEqual([p.list, p.rider], ['a', 'a'])
  p.choose('b'); p.hears(p.asks[1], true); assert.deepEqual([p.list, p.rider], ['b', 'b'])
})
