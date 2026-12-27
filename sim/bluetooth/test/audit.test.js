// The audit log of what a phone writes to the simulated wheel: what each write is called, what a log line holds, how
// answers are matched to writes, how repeats are folded without losing any, and the summary.
// The fixture is what KingSong's iPhone app wrote on 2026-12-26 (iphone-opening.json). No controller file is needed.
// Run: node --test sim/bluetooth/test/audit.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { describe, isStatus, answers, Audit, summary, crc } from '../audit.js'

const bytes = text => text.trim().split(/\s+/).map(h => parseInt(h, 16))
const opening = JSON.parse(readFileSync(new URL('./iphone-opening.json', import.meta.url))).writes.map(bytes)
const plain = (n, payload = []) => [0xAA, 0x55, ...payload, ...Array(14 - payload.length).fill(0), n, 0x14, 0x5A, 0x5A]
const hex = b => b.map(x => x.toString(16).padStart(2, '0')).join(' ')
const by = number => opening.filter(w => w[16] === number)

test('every write of the iPhone app\'s opening is a whole command, and those with a checksum have a right one', () => {
  for (const write of opening) {
    const d = describe(write)
    assert.notEqual(d.form, 'malformed', d.why)
    if (d.form === 'summed') assert.equal(d.checksum, true)
  }
  assert.deepEqual(opening.filter(w => describe(w).form === 'summed').length, 15)
})

test('the commands have their names from the app and the controller pages; unknown ones say so', () => {
  const name = write => describe(write).name
  assert.match(name(by(0x9B)[0]), /model/i)
  assert.match(name(by(0x63)[0]), /serial number/i)
  assert.match(name(by(0x45)[0]), /password/i)
  assert.match(name(by(0x54)[0]), /headlight/i)
  assert.match(name(by(0xE5)[0]), /battery 1.*version/i)
  assert.match(name(by(0xE6)[0]), /battery 2.*version/i)
  assert.match(name(by(0x00)[0]), /keep-alive/i)
  assert.match(name(by(0x1B)[0]), /display/i)
  assert.match(name(plain(0x33)), /not known/i)
  assert.deepEqual([describe(by(0x9B)[0]).command, describe(by(0xF9)[0]).command, describe(by(0xF9)[0]).sub], ['9B', 'F9', '01'])
  assert.equal(describe(by(0x9B)[0]).sub, null)
})

test('the fields we know are decoded', () => {
  assert.match(describe(by(0xF9)[0]).fields, /2026-12-26 14:42:46/)
  assert.match(describe(by(0xE3)[0]).fields, /2026-12-26 14:42:46/)
  assert.match(describe(by(0x74)[0]).fields, /654321/)
  assert.match(describe(by(0x8A)[1]).fields, /8/)
  assert.match(describe(plain(0x3F, [1, 0, 0x58, 0x02])).fields, /600/, 'the idle time to set, low byte first')
  assert.match(describe(plain(0x85, [18, 0, 19, 0, 20, 0, 20, 0, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36])).fields, /18.*19.*20.*20/, 'the three alarms and the limit')
  assert.match(describe(plain(0x41, [0x31, 0x32, 0x33, 0x34])).fields, /1234/, 'the new password')
})

test('what changes the wheel is marked, and what only asks is not', () => {
  const changes = write => describe(write).changes
  assert.equal(changes(by(0x9B)[0]), null)
  assert.equal(changes(by(0x63)[0]), null)
  assert.equal(changes(by(0x00)[0]), null)
  assert.equal(changes(by(0xF9)[0]), 'clock', 'the clock, with a time in it')
  assert.equal(changes(by(0xF9)[1]), null, 'the clock, empty: a read')
  assert.equal(changes(by(0xE3)[0]), 'clock')
  assert.equal(changes(by(0x74)[0]), 'battery', 'the batteries\' unlock code')
  assert.equal(changes(plain(0x5D, [1])), 'lock')
  assert.equal(changes(plain(0x47)), 'lock')
  assert.equal(changes(plain(0x5E)), null)
  assert.equal(changes(plain(0x41, [0x31, 0x32, 0x33, 0x34])), 'password')
  assert.equal(changes(plain(0x42)), 'password')
  assert.equal(changes(plain(0x44)), 'password')
  assert.equal(changes(plain(0x40)), 'power-off')
  assert.equal(changes(plain(0x66)), 'reset')
  assert.equal(changes(plain(0x70)), 'update')
  assert.equal(changes(plain(0x85)), 'settings')
  assert.equal(changes(plain(0x3F, [1])), 'settings')
  assert.equal(changes(plain(0x3F, [0])), null)
  assert.equal(changes(plain(0x8A, [1])), 'settings')
  assert.equal(changes(plain(0x8A, [0])), null)
  assert.equal(changes(plain(0x61)), 'serial number')
  assert.equal(changes(plain(0x89)), 'calibration')
  assert.equal(changes(plain(0x33)), 'not known', 'an unknown command may change something: it is listed, not hidden')
})

test('bytes that are not a command are malformed, with the reason', () => {
  assert.deepEqual([describe([1, 2, 3]).form, describe([1, 2, 3]).why], ['malformed', '3 bytes, not 20'])
  assert.equal(describe([0x55, 0xAA, ...plain(0x9B).slice(2)]).why, 'does not start AA 55')
  const bad = [...by(0xF9)[0]]; bad[19] ^= 1
  assert.deepEqual([describe(bad).form, describe(bad).checksum], ['summed', false])
})

test('the status messages are told from answers', () => {
  assert.ok(isStatus(plain(0xA9)) && isStatus(plain(0xF6)) && isStatus([...plain(0xF1).slice(0, 17), 0xD0, 0x5A, 0x5A, ...Array(83).fill(0)]))
  assert.ok(!isStatus(plain(0xBB)) && !isStatus(plain(0xB3)))
})

test('an answer is matched to its write: the same number, or the one we know it by', () => {
  assert.ok(answers(plain(0x9B), plain(0xBB)))
  assert.ok(answers(plain(0x63), plain(0xB3)))
  assert.ok(answers(plain(0x45), plain(0x46)))
  assert.ok(answers(plain(0x8A, [8]), plain(0x8A, [8, 0, 100])))
  assert.ok(!answers(plain(0x8A, [8]), plain(0x8A, [10])), 'a settings read is answered with its own number')
  assert.ok(answers(by(0xF9)[1], [...plain(0xF9).slice(0, 17), 0x01, 0, 0]))
  assert.ok(!answers(by(0xF9)[1], [...plain(0xF9).slice(0, 17), 0x23, 0, 0]), 'another sub-command is another question')
  assert.ok(!answers(plain(0x63), plain(0xBB)))
})

// An audit that writes its lines into a list, with a clock that says what the test sets
function audit(more = {}) {
  const lines = [], clock = { now: new Date('2026-12-26T14:42:46.000Z') }
  const a = new Audit({ append: line => lines.push(JSON.parse(line)), clock: () => clock.now, wait: 0.5, ...more })
  return { a, lines, clock }
}

test('a write and its answer make one line with everything in it', () => {
  const { a, lines } = audit()
  a.session({ mode: 'live', name: 'KSN-S16P-SIM', controller: '2.55' })
  a.event('subscribed', 1, 10.0, { takes: 512 })
  a.write(1, plain(0x9B), 'passed', 12.0)
  a.fromWheel(plain(0xA9), 12.01)                       // a status message: not an answer, not logged
  a.fromWheel([...plain(0xBB, [0x4B, 0x53])], 12.02)
  a.tick(12.1)
  assert.deepEqual(lines.map(l => l.event), ['session', 'subscribed', 'write'])
  const line = lines[2]
  assert.equal(line.time, '2026-12-26T14:42:46.000Z')
  assert.equal(line.wheel, 12)
  assert.equal(line.session, lines[0].session)
  assert.equal(line.phone, 1)
  assert.equal(line.bytes, 'aa 55 00 00 00 00 00 00 00 00 00 00 00 00 00 00 9b 14 5a 5a')
  assert.equal(line.command, '9B')
  assert.match(line.name, /model/i)
  assert.equal(line.bridge, 'passed')
  assert.deepEqual(line.answer, [{ kind: 'BB', bytes: 'aa 55 4b 53 00 00 00 00 00 00 00 00 00 00 00 00 bb 14 5a 5a', after: 0.02 }])
  assert.equal(lines[0].mode, 'live')
  assert.equal(lines[1].takes, 512)
})

test('no answer within the set time is said, not left out', () => {
  const { a, lines } = audit()
  a.session({}); a.write(1, plain(0x00), 'passed', 5)
  a.tick(5.4); assert.equal(lines.length, 1, 'still waiting')
  a.tick(5.6); a.close(6)
  const line = lines.find(l => l.event === 'write')
  assert.equal(line.answer, 'none in 0.5 s')
})

test('a held command and malformed bytes are logged as such', () => {
  const { a, lines } = audit()
  a.session({}); a.write(1, plain(0x70), 'held', 1); a.write(1, [1, 2, 3], 'passed', 1.1); a.close(3)
  const [held, odd] = lines.filter(l => l.event === 'write')
  assert.deepEqual([held.bridge, held.changes, held.answer], ['held', 'update', 'not passed on'])
  assert.deepEqual([odd.bridge, odd.command, odd.malformed], ['passed', null, '3 bytes, not 20'])
})

test('repeats of the same unanswered write are folded into one line with a count; nothing is lost', () => {
  const { a, lines } = audit()
  a.session({})
  for (let i = 0; i < 5; i++) { a.write(1, plain(0x00), 'passed', 10 + i); a.tick(10.6 + i) }
  a.write(1, plain(0x63), 'passed', 16); a.fromWheel(plain(0xB3), 16.02); a.tick(16.1)
  a.write(1, plain(0x00), 'passed', 17); a.close(18)
  const writes = lines.filter(l => l.event === 'write')
  assert.deepEqual(writes.map(l => [l.command, l.count]), [['00', 5], ['63', 1], ['00', 1]])
  assert.deepEqual([writes[0].wheel, writes[0].until], [10, 14], 'the first and the last of the five')
  assert.equal(writes.reduce((n, l) => n + l.count, 0), 7, 'all seven writes are accounted for')
})

test('answered writes are not folded, and a different phone or different bytes start a new line', () => {
  const { a, lines } = audit()
  a.session({})
  for (let i = 0; i < 3; i++) { a.write(1, plain(0x63), 'passed', i); a.fromWheel(plain(0xB3), i + 0.02); a.tick(i + 0.1) }
  a.write(1, plain(0x00), 'passed', 5); a.tick(5.6); a.write(2, plain(0x00), 'passed', 6); a.tick(6.6); a.write(2, plain(0x00, [1]), 'passed', 7)
  a.close(9)
  assert.deepEqual(lines.filter(l => l.event === 'write').map(l => [l.command, l.phone, l.count]), [['63', 1, 1], ['63', 1, 1], ['63', 1, 1], ['00', 1, 1], ['00', 2, 1], ['00', 2, 1]])
})

test('a message from the wheel that nobody asked for gets a line of its own', () => {
  const { a, lines } = audit()
  a.session({}); a.fromWheel(plain(0xA4, [1]), 3); a.close(4)
  const line = lines.find(l => l.event === 'wheel')
  assert.deepEqual([line.kind, line.wheel], ['A4', 3])
})

test('the end of a session says how many writes it held, and a new session has a new mark', () => {
  const { a, lines, clock } = audit()
  a.session({}); a.write(1, plain(0x9B), 'passed', 1); a.close(2)
  clock.now = new Date('2026-12-26T15:00:00.000Z')
  a.session({}); a.close(1)
  const ends = lines.filter(l => l.event === 'end'), starts = lines.filter(l => l.event === 'session')
  assert.deepEqual(ends.map(l => l.writes), [1, 0])
  assert.notEqual(starts[0].session, starts[1].session)
})

test('the summary counts the commands by kind and lists in full what changes the wheel', () => {
  const { a, lines } = audit()
  a.session({ mode: 'live' })
  a.event('subscribed', 1, 0, { takes: 512 })
  for (const [i, write] of opening.entries()) { a.write(1, write, 'passed', 1 + i * 0.6); if (write[16] === 0x9B) a.fromWheel(plain(0xBB), 1.01); a.tick(1.55 + i * 0.6) }
  a.write(1, plain(0x5D, [1]), 'passed', 30); a.write(1, plain(0x70), 'held', 31); a.close(33)
  const text = summary(lines)
  assert.match(text, /1 session/)
  assert.match(text, /9B\s+1\s+1 answered.*model/i)
  assert.match(text, /F9 01\s+2\s+0 answered/)
  assert.match(text, /Changes to the wheel/)
  const changes = text.slice(text.indexOf('Changes to the wheel'))
  assert.match(changes, /lock.*aa 55 01 00.*5d 14 5a 5a/)
  assert.match(changes, /update.*held/)
  assert.match(changes, /clock.*2026-12-26 14:42:46/)
  assert.match(changes, /battery.*654321/)
  assert.doesNotMatch(changes, /9b 14 5a 5a/, 'a plain question is not a change')
})

// A command with a sub-command and KingSong's checksum
const summed = (n, sub, data = []) => { const m = [0xAA, 0x55, ...data, ...Array(14 - data.length).fill(0), n, sub, 0, 0]; const c = crc(m.slice(2, 18)); m[18] = c >> 8; m[19] = c & 255; return m }

test('the commands that start an update of the controller, a battery or the display are all called an update', () => {
  // 70: the controller's own. 7A: the battery file, kept by the controller. 1D: passed on to the display; step 10 becomes
  // the display's B0. E3 and E4 with FF and argument 50: the battery restarts into update mode (docs/updates.md)
  for (const write of [plain(0x70), summed(0x7A, 0x10), summed(0x7A, 0x31, [1, 2, 3]), summed(0x1D, 0x10), summed(0xE3, 0xFF, [0x50]), summed(0xE4, 0xFF, [0x50])])
    assert.equal(describe(write).changes, 'update', hex(write))
  assert.match(describe(summed(0x1D, 0x10)).fields, /B0.*update mode/)
  assert.equal(describe(summed(0xE3, 0xFF, [0x01])).changes, 'battery')
})

test('an update attempt is never folded: each write of it, and each odd write after it, has its own line', () => {
  const { a, lines } = audit()
  a.session({})
  for (let i = 0; i < 3; i++) a.write(1, plain(0x70), 'held', i)
  for (let i = 0; i < 3; i++) { a.write(1, summed(0x7A, 0x10), 'passed', 4 + i); a.tick(4.6 + i) }
  for (let i = 0; i < 3; i++) { a.write(1, [0x43], 'passed', 8 + i); a.tick(8.6 + i) }          // what a file transfer might send
  a.close(12)
  const writes = lines.filter(l => l.event === 'write')
  assert.deepEqual(writes.map(l => [l.command, l.count]), [['70', 1], ['70', 1], ['70', 1], ['7A', 1], ['7A', 1], ['7A', 1], [null, 1], [null, 1], [null, 1]])
  assert.match(summary(lines), /update.*70 14 5a 5a.*held/)
})

test('the answers that 2.55 gives under another number are matched: alarms, passwords, the lock', () => {
  for (const [w, m] of [[0x85, 0xA4], [0x98, 0xB5], [0x99, 0xE7], [0x41, 0x43], [0x5D, 0x5F], [0x5E, 0x5F]]) assert.ok(answers(plain(w), plain(m)), `${w.toString(16)} by ${m.toString(16)}`)
  assert.ok(answers(summed(0x7A, 0x10), summed(0x7A, 0x30)), 'an update step is answered with another step number')
})
