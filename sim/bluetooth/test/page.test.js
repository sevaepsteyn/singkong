// The relay between the page and the radio, end to end without either: page.mjs with a stand-in for the Swift helper, and
// this test as the page, speaking WebSocket over a plain connection so that it can give any Origin it likes.
// The stand-in's phone subscribes after 1 s, asks for the model and the serial number at 1.2 s, tries an update at 2.5 s.
// Takes about five seconds. Run: node --test sim/bluetooth/test/page.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { spawn } from 'node:child_process'
import { connect } from 'node:net'
import { mkdtempSync, readFileSync } from 'node:fs'
import { tmpdir } from 'node:os'
import { join, dirname } from 'node:path'
import { fileURLToPath } from 'node:url'
import { createInterface } from 'node:readline'
import { frame, Frames } from '../websocket.mjs'

const HERE = dirname(fileURLToPath(import.meta.url)), TOKEN = 'feedfacefeedfacefeedfacefeedface'
const wait = ms => new Promise(done => setTimeout(done, ms)), errors = []

// Ask for the socket as a browser would. Gives the status line, the lines that came, and a way to send and to close
function ask(port, { origin = 'http://localhost:8000', token = TOKEN, host = `127.0.0.1:${port}` } = {}) {
  return new Promise(done => {
    const socket = connect(port, '127.0.0.1'), frames = new Frames(), got = { status: null, lines: [], send: text => socket.write(frame(text, { mask: true })), close: () => socket.destroy() }
    let head = Buffer.alloc(0)
    socket.on('connect', () => socket.write(`GET /?token=${token} HTTP/1.1\r\nHost: ${host}\r\nOrigin: ${origin}\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\nSec-WebSocket-Version: 13\r\n\r\n`))
    socket.on('data', bytes => {
      if (got.status === null) {
        head = Buffer.concat([head, bytes])
        const end = head.indexOf('\r\n\r\n')
        if (end < 0) return
        got.status = Number(head.toString().split(' ')[1]); bytes = head.subarray(end + 4); done(got)
      }
      for (const f of frames.take(bytes)) if (f.text !== undefined) got.lines.push(f.text)
    })
    socket.on('error', () => {})
  })
}

test('the relay lets in only this computer\'s page with the run\'s token, one at a time, and passes lines both ways', async () => {
  const folder = mkdtempSync(join(tmpdir(), 'kingsong-page-')), auditFile = join(folder, 'audit.jsonl'), sentFile = join(folder, 'sent.json')
  const relay = spawn(process.execPath, [join(HERE, '../page.mjs'), '--port', '0', '--token', TOKEN, '--helper', join(HERE, 'fake-helper.mjs'), '--log', sentFile, '--audit', auditFile], { stdio: ['ignore', 'pipe', 'pipe'] })
  try {
    relay.stderr.on('data', d => errors.push(String(d)))
    const key = await new Promise(done => createInterface({ input: relay.stdout }).on('line', line => { if (line.startsWith('key ')) done(line.slice(4)) }))
    const port = Number(key.split('.')[0])
    assert.equal(key, `${port}.${TOKEN}`)

    assert.equal((await ask(port, { origin: 'https://example.com' })).status, 403, 'a page from elsewhere')
    assert.equal((await ask(port, { token: '0'.repeat(32) })).status, 403, 'a wrong token')
    assert.equal((await ask(port, { host: 'evil.example.com' })).status, 403, 'asked for under another name')

    const page = await ask(port)
    assert.equal(page.status, 101)
    assert.equal((await ask(port)).status, 409, 'a second page while the first is connected')
    page.send('log ' + JSON.stringify({ event: 'session', session: 's1', mode: 'page' }))
    await wait(1600)                                 // the stand-in's phone has subscribed and written twice
    assert.deepEqual(page.lines, ['advertising KSN-S16P-SIM', 'subscribed 1 182', `write 1 aa55${'00'.repeat(14)}9b145a5a`, `write 1 aa55${'00'.repeat(14)}63145a5a`])
    page.send('send aa55bb'); page.send('send zz'); page.send('evil rm -rf'); page.send('log not json'); page.send('log [1]')
    page.send('log ' + JSON.stringify({ event: 'write', session: 's1', command: '9B' }))
    await wait(200); page.close(); await wait(300)

    const later = await ask(port)                    // the page comes back: it is told what is on the air and who listens
    await wait(200)
    assert.deepEqual([later.status, later.lines], [101, ['advertising KSN-S16P-SIM', 'subscribed 1 182']])
    later.close(); await wait(900)                   // by now the phone has tried an update, with no page connected
  } catch (error) { console.log(errors.join('')); throw error } finally { relay.kill('SIGTERM'); await new Promise(done => relay.on('exit', done)) }

  assert.deepEqual(JSON.parse(readFileSync(sentFile)), ['send aa55bb'], 'only a well-formed "send" reaches the helper')
  const logged = readFileSync(auditFile, 'utf8').trim().split('\n').map(l => JSON.parse(l))
  assert.deepEqual(logged.map(l => [l.event, l.session ?? null, l.note ?? l.bridge ?? l.mode ?? null]),
    [['session', 's1', 'page'], ['write', 's1', null], ['end', 's1', 'the page went away'], ['write', null, 'no page']])
  assert.deepEqual([logged[3].command, logged[3].changes, logged[3].phone], ['70', 'update', 1], 'a write with no page connected is logged by the relay itself')
})
