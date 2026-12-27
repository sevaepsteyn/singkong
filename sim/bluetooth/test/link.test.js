// The page's end of the link to the radio: link.js between a simulated wheel and a socket. Here the socket is a stand-in
// that keeps what it is sent, and the wheel is controller 2.55 with the display and both packs. The phone's part is the
// 28 writes KingSong's iPhone app made in the owner's test. Takes about ten seconds.
// Run: node --test sim/bluetooth/test/link.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { files } from '../../engine/test/versions.js'
import { prepared } from '../../engine/test/made.js'
import { Board } from '../../engine/board.js'
import { Display, connect as show } from '../../engine/display.js'
import { Pack, connect as plug } from '../../engine/pack.js'
import { Link, address } from '../link.js'

const file = files.find(f => f.includes('_v255')), skip = !file && 'needs the decrypted controller file of 2.55'
const opening = JSON.parse(readFileSync(new URL('./iphone-opening.json', import.meta.url))).writes.map(w => w.replace(/\s+/g, ''))
const command = n => 'aa55' + '00'.repeat(14) + n + '145a5a'

// A wheel with a link, and the stand-in for the socket
function rig() {
  const r = { sockets: [], told: [], notes: {}, time: 0 }
  r.link = new Link({
    open: url => { const socket = { url, sent: [], closed: false, send(line) { this.sent.push(line) }, close() { this.closed = true; this.onclose?.() } }; r.sockets.push(socket); return socket },
    tell: status => r.told.push(status), note: (name, by) => { r.notes[name] = (r.notes[name] ?? 0) + by },
    clock: () => new Date('2026-12-26T12:00:00Z'), about: { controller: file, serial: 'KSSE61SIMULATED00' },
  })
  r.power = flash => {
    r.board = new Board(flash); show(r.board, new Display()); for (const line of [3, 4]) plug(r.board, line, new Pack())
    r.board.machine.parts.serial1.sent = byte => r.link.heard(byte)
    r.link.attach(r.board); r.board.lifted(true); r.board.button(true); r.run(1.5); r.board.button(false); r.run(2.5)
  }
  r.run = seconds => { for (let t = 0; t < seconds; t += 0.02) { r.board.run(0.02); r.time += 0.02; r.link.step(r.time) } }
  r.sends = socket => socket.sent.filter(l => l.startsWith('send ')).map(l => l.slice(5).match(/../g).map(h => parseInt(h, 16)))
  r.logs = socket => socket.sent.filter(l => l.startsWith('log ')).map(l => JSON.parse(l.slice(4)))
  r.power(prepared(file, 'KSSE61SIMULATED00').flash)
  return r
}

test('switched off, the link opens no socket and the wheel is as it was; switched on, it says how far it has got', { skip }, () => {
  const r = rig()
  assert.deepEqual([r.sockets.length, r.link.status.state], [0, 'off'])
  r.link.connect('ws://127.0.0.1:8377/?token=abc')
  assert.deepEqual([r.sockets.length, r.sockets[0].url, r.link.status.state], [1, 'ws://127.0.0.1:8377/?token=abc', 'connecting'])
  r.sockets[0].onerror?.(); r.sockets[0].onclose?.()
  assert.equal(r.link.status.state, 'no helper', 'the socket could not be opened: nothing listens, or the door refused')
  r.run(0.1)
  assert.deepEqual(r.sockets[0].sent, [], 'nothing is sent into a socket that is not open')

  r.link.connect('ws://127.0.0.1:8377/?token=abc')
  const socket = r.sockets[1]
  socket.onopen(); socket.onmessage({ data: 'advertising KSN-S16P-SIM' })
  assert.deepEqual([r.link.status.state, r.link.status.name], ['connected', 'KSN-S16P-SIM'])
  socket.onmessage({ data: 'subscribed 1 182' })
  assert.deepEqual([r.link.status.state, r.link.status.phones], ['phone', 1])
  socket.onmessage({ data: 'unsubscribed 1' })
  assert.equal(r.link.status.state, 'connected')
  socket.onclose()
  assert.deepEqual([r.link.status.state, r.link.status.why], ['no helper', 'the helper went away'])
  assert.ok(r.told.map(s => s.state).join(' ').startsWith('connecting no helper connecting connected'), r.told.map(s => s.state).join(' '))
})

test('KingSong\'s iPhone app\'s opening writes are answered by 2.55 through the link, logged, and the update start is held', { skip }, () => {
  const r = rig()
  r.link.connect('ws://x'); const socket = r.sockets[0]; socket.onopen()
  socket.onmessage({ data: 'advertising KSN-S16P-SIM' }); socket.onmessage({ data: 'subscribed 1 182' })
  r.run(1)
  assert.deepEqual(r.sends(socket), [], 'what the controller says to its Bluetooth module does not reach the phone, and it sends no status unasked')
  for (const write of opening) { socket.onmessage({ data: `write 1 ${write}` }); r.run(0.06) }
  socket.onmessage({ data: `write 1 ${command('70')}` }); socket.onmessage({ data: 'read 1' })
  r.run(1.5)
  const sent = r.sends(socket), kind = n => sent.filter(m => m.length === 20 && m[16] === n)
  assert.equal(String.fromCharCode(...kind(0xBB)[0].slice(2, 14)), 'KS-S16P-0255')
  assert.equal(String.fromCharCode(...kind(0xB3)[0].slice(2, 16), ...kind(0xB3)[0].slice(17)), 'KSSE61SIMULATED00')
  assert.ok(kind(0xA9).length >= 4, `the status messages started: ${kind(0xA9).length}`)
  assert.ok(sent.every(m => m[0] === 0xAA && m[1] === 0x55))
  const { status } = r.link
  assert.deepEqual([status.writes, status.held, status.fromPhone], [29, 1, 29 * 20])
  assert.equal(status.toPhone, sent.reduce((n, m) => n + m.length, 0))
  assert.deepEqual([r.notes.radioIn, r.notes.radioOut], [status.fromPhone, status.toPhone], 'the same counts go to the Architecture panel')
  assert.match(status.last, /held.*70/i)

  r.link.disconnect()
  assert.ok(socket.closed); assert.equal(r.link.status.state, 'off')
  const logs = r.logs(socket), writes = logs.filter(l => l.event === 'write')
  assert.deepEqual([logs[0].event, logs[0].mode, logs[0].serial, logs[0].flash, logs.at(-1).event], ['session', 'page', 'KSSE61SIMULATED00', 'not kept: the page saves nothing', 'end'])
  assert.equal(writes.reduce((n, l) => n + l.count, 0), 29, 'every write is in the log')
  assert.deepEqual(writes.filter(l => l.command === '9B').map(l => l.answer[0].kind), ['BB'])
  assert.deepEqual(writes.filter(l => l.command === '70').map(l => [l.bridge, l.answer]), [['held', 'not passed on']])
  assert.ok(logs.some(l => l.event === 'subscribed' && l.phone === 1) && logs.some(l => l.event === 'read'))
  assert.ok(writes[0].wheel > 4, 'the wheel\'s time of the write')
  const before = socket.sent.length; r.run(0.5)
  assert.equal(socket.sent.length, before, 'after switching off, nothing more goes to the socket')
})

test('a power-off and a new start keep the link; lines that are not the helper\'s are ignored', { skip }, () => {
  const r = rig()
  r.link.connect('ws://x'); const socket = r.sockets[0]; socket.onopen(); socket.onmessage({ data: 'subscribed 1 182' })
  for (const junk of ['', 'write', 'write 1 zz', 'write x aa', 'subscribed', 'eval 1', 'x'.repeat(5000), 12, null]) socket.onmessage({ data: junk })
  socket.onmessage({ data: `write 1 ${command('9b')}` }); r.run(0.5)
  assert.equal(r.sends(socket).filter(m => m[16] === 0xBB).length, 1)
  socket.onmessage({ data: `write 1 ${command('40')}` }); r.run(3)
  assert.equal(r.board.powered, false, 'the phone switched the wheel off')
  r.power(r.board.flash())
  socket.onmessage({ data: `write 1 ${command('9b')}` }); r.run(0.5)
  assert.equal(r.sends(socket).filter(m => m[16] === 0xBB).length, 2, 'the new board answers on the same link')
  r.link.disconnect()
  assert.deepEqual(r.logs(socket).filter(l => ['power-on', 'power-off'].includes(l.event)).map(l => l.event), ['power-off', 'power-on'])
})

test('a key gives an address on this computer and nowhere else', () => {
  const token = '0123456789abcdef0123456789abcdef'
  assert.equal(address(`8377.${token}`), `ws://127.0.0.1:8377/?token=${token}`)
  assert.equal(address(` 8377.${token}\n`), `ws://127.0.0.1:8377/?token=${token}`)
  for (const key of ['', '8377', `8377.${token}0`, `example.com:80.${token}`, `8377.${token}@example.com`, `0.${token}`, `70000.${token}`, `8377.${token.toUpperCase()}`, null, undefined, 8377])
    assert.equal(address(key), null, String(key))
  const link = new Link({ open: () => { throw new Error('must not open') } })
  link.connect(address('nonsense'))
  assert.match(link.status.why, /start a ride first/)
})
