// Tests for the simulator's clock: one count of processor cycles, and events that fire on it in a fixed order.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Clock } from '../clock.js'

// A clock, and a log that events write their name and time to
function setup() {
  const clock = new Clock(), log = []
  return { clock, log, say: name => () => log.push(`${name}@${clock.now}`) }
}

// A repeatable stream of whole numbers below n (a small generator, so that a run can be made twice)
function numbers(seed) {
  let s = seed >>> 0
  return n => { s = (Math.imul(s, 1664525) + 1013904223) >>> 0; return Math.floor(s / 2 ** 32 * n) }
}

test('starts at zero and moves only when told to', () => {
  const { clock } = setup()
  assert.equal(clock.now, 0)
  clock.advance(500)
  assert.equal(clock.now, 500)
})

test('events fire in order of time, however they were added', () => {
  const { clock, log, say } = setup()
  clock.at(300, say('c')); clock.at(100, say('a')); clock.at(200, say('b'))
  clock.advance(1000)
  assert.deepEqual(log, ['a@100', 'b@200', 'c@300'])
  assert.equal(clock.now, 1000)
})

test('events at the same time fire in the order they were added', () => {
  const { clock, log, say } = setup()
  for (const name of ['first', 'second', 'third']) clock.at(50, say(name))
  clock.advance(50)
  assert.deepEqual(log, ['first@50', 'second@50', 'third@50'])
})

test('an event is not fired before its time, and fires exactly on it', () => {
  const { clock, log, say } = setup()
  clock.at(100, say('a'))
  clock.advance(99); assert.deepEqual(log, [])
  clock.advance(100); assert.deepEqual(log, ['a@100'])
  clock.advance(200); assert.deepEqual(log, ['a@100'])
})

test('after() counts from now', () => {
  const { clock, log, say } = setup()
  clock.advance(40); clock.after(10, say('a')); clock.advance(100)
  assert.deepEqual(log, ['a@50'])
})

test('an event can add events: those due in the same step fire in it, in order', () => {
  const { clock, log, say } = setup()
  clock.at(10, () => { log.push(`a@${clock.now}`); clock.after(0, say('same')); clock.after(5, say('soon')); clock.after(500, say('late')) })
  clock.at(10, say('b'))
  clock.advance(100)
  assert.deepEqual(log, ['a@10', 'b@10', 'same@10', 'soon@15'])
  clock.advance(1000)
  assert.equal(log.at(-1), 'late@510')
})

test('an event can be cancelled, also by an earlier event', () => {
  const { clock, log, say } = setup()
  const b = clock.at(20, say('b'))
  clock.at(10, () => clock.cancel(b)); clock.at(30, say('c'))
  const d = clock.at(5, say('d')); clock.cancel(d); clock.cancel(d)
  clock.advance(100)
  assert.deepEqual(log, ['c@30'])
})

test('every() repeats on exact multiples and can stop itself', () => {
  const { clock, log } = setup()
  let count = 0
  const tick = clock.every(4500, () => { log.push(clock.now); if (++count === 4) clock.cancel(tick) })
  for (let t = 1000; t <= 40000; t += 1000) clock.advance(t)      // steps that do not line up with the period
  assert.deepEqual(log, [4500, 9000, 13500, 18000])
})

test('next() gives the time of the next event, so that the processor knows how far it may run', () => {
  const { clock, say } = setup()
  assert.equal(clock.next(), Infinity)
  const a = clock.at(70, say('a')); clock.at(90, say('b'))
  assert.equal(clock.next(), 70)
  clock.cancel(a); assert.equal(clock.next(), 90)
  clock.advance(90); assert.equal(clock.next(), Infinity)
})

test('time cannot go backwards and must be a whole number of cycles', () => {
  const { clock, say } = setup()
  clock.advance(100)
  assert.throws(() => clock.advance(99), /backwards/)
  assert.throws(() => clock.at(99, say('x')), /past/)
  assert.throws(() => clock.at(100.5, say('x')), /whole/)
  assert.throws(() => clock.every(0, say('x')), /period/)
  assert.throws(() => clock.advance(2 ** 53), /whole/)
})

test('an hour of the wheel at 72 MHz is still counted exactly', () => {
  const { clock, log, say } = setup()
  const hour = 72_000_000 * 3600
  clock.at(hour + 1, say('a')); clock.at(hour, say('b'))
  clock.advance(hour + 1)
  assert.deepEqual(log, [`b@${hour}`, `a@${hour + 1}`])
  assert.equal(clock.seconds(72_000_000), 3600 + 1 / 72_000_000)
})

test('an event that throws leaves the clock at that event, with the later ones still waiting', () => {
  const { clock, log, say } = setup()
  clock.at(10, () => { throw new Error('broken') }); clock.at(20, say('b'))
  assert.throws(() => clock.advance(100), /broken/)
  assert.equal(clock.now, 10)
  clock.advance(100)
  assert.deepEqual(log, ['b@20'])
})

// The same made-up busy schedule on a clock: events that add and cancel other events. Returns its log
function busy(seed, makeClock) {
  const pick = numbers(seed), clock = makeClock(), log = [], handles = []
  const event = name => () => {
    log.push(`${name}@${clock.now}`)
    if (pick(3) === 0) handles.push(clock.after(pick(50), event(name + '.' + pick(10))))
    if (pick(5) === 0 && handles.length) clock.cancel(handles[pick(handles.length)])
  }
  for (let i = 0; i < 300; i++) handles.push(clock.at(pick(2000), event('e' + i)))
  for (let t = 0; t <= 2500; t += 1 + pick(40)) clock.advance(t)
  return log
}

// The simplest clock that could be right: a list, searched in full every time. Slow, but easy to check by reading
class PlainClock {
  now = 0; list = []; added = 0
  at(time, run) { const e = { time, order: this.added++, run }; this.list.push(e); return e }
  after(delay, run) { return this.at(this.now + delay, run) }
  cancel(e) { this.list = this.list.filter(x => x !== e) }
  advance(to) {
    for (;;) {
      const due = this.list.filter(e => e.time <= to).sort((a, b) => a.time - b.time || a.order - b.order)[0]
      if (!due) break
      this.cancel(due); this.now = due.time; due.run()
    }
    this.now = to
  }
}

test('the same run twice gives the same log', () => {
  assert.deepEqual(busy(7, () => new Clock()), busy(7, () => new Clock()))
  assert.notDeepEqual(busy(7, () => new Clock()), busy(8, () => new Clock()))
})

test('a busy schedule gives the same log as the simplest possible clock', () => {
  for (const seed of [1, 2, 3, 4, 5]) {
    const log = busy(seed, () => new Clock())
    assert.ok(log.length > 300)
    assert.deepEqual(log, busy(seed, () => new PlainClock()))
  }
})
