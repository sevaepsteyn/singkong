// The relay's door: who may connect to the socket that joins the page to the radio, and the WebSocket frames themselves.
// Pure: no socket is opened. The handshake value is the example of RFC 6455, section 1.3.
// Run: node --test sim/bluetooth/test/websocket.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { allowed, accept, frame, Frames } from '../websocket.mjs'

const TOKEN = '0123456789abcdef0123456789abcdef'
const ask = more => allowed({ origin: 'http://localhost:8000', url: `/?token=${TOKEN}`, host: '127.0.0.1:8377', token: TOKEN, busy: false, ...more })

test('only a page served from this computer, with this run\'s token, may connect, and only one at a time', () => {
  assert.deepEqual(ask({}), { ok: true })
  for (const origin of ['http://127.0.0.1:8000', 'http://localhost', 'http://[::1]:8000', 'http://localhost:9']) assert.equal(ask({ origin }).ok, true, origin)
  // any page the owner visits can try to open a socket to this computer: its origin gives it away
  for (const origin of ['https://example.com', 'http://localhost.example.com:8000', 'http://example.com:8000', 'http://127.0.0.1.example.com', 'https://localhost:8000', 'null', 'file://', '', undefined, 'http://localhost:8000/x', 'http://user@localhost:8000'])
    assert.deepEqual([ask({ origin }).ok, ask({ origin }).status], [false, 403], String(origin))
  assert.equal(ask({ url: '/?token=' + '0'.repeat(32) }).status, 403, 'a wrong token')
  assert.equal(ask({ url: '/' }).status, 403, 'no token')
  assert.equal(ask({ url: `/?token=${TOKEN.slice(0, 31)}` }).status, 403, 'a token cut short')
  assert.equal(ask({ url: `/other?token=${TOKEN}` }).status, 404, 'another path')
  // a page elsewhere that makes the browser look this computer up under its own name (DNS rebinding) sends that name as the host
  assert.equal(ask({ host: 'evil.example.com:8377' }).status, 403)
  for (const host of ['localhost:8377', '127.0.0.1:8377']) assert.equal(ask({ host }).ok, true, host)
  assert.deepEqual([ask({ busy: true }).ok, ask({ busy: true }).status], [false, 409], 'a second page is refused')
  assert.match(ask({ busy: true }).why, /another page/)
})

test('the handshake answer is the one the standard gives for its example key', () => {
  assert.equal(accept('dGhlIHNhbXBsZSBub25jZQ=='), 's3pPLMBiTxaQ9kYGzzhZRbK+xOo=')
})

test('text goes into frames and comes out again: short, long, masked as a browser sends it, and cut anywhere', () => {
  for (const text of ['send aa55', 'x'.repeat(125), 'y'.repeat(126), 'z'.repeat(70000), 'grüße']) for (const mask of [false, true]) {
    const bytes = frame(text, { mask }), frames = new Frames({ most: 100000 }), got = []
    for (let at = 0; at < bytes.length; at += 7) got.push(...frames.take(bytes.subarray(at, at + 7)))
    assert.deepEqual(got, [{ text }], `${text.length} characters, mask ${mask}`)
  }
  assert.equal(frame('abc')[0], 0x81, 'one whole text frame'); assert.equal(frame('abc')[1], 3, 'not masked: from the server')
  assert.equal(frame('abc', { mask: true })[1], 0x83, 'masked: from the page')
})

test('two frames in one piece both come out; a close and a ping are told apart; anything too long ends the talk', () => {
  const frames = new Frames()
  assert.deepEqual(frames.take(Buffer.concat([frame('one', { mask: true }), frame('two', { mask: true })])), [{ text: 'one' }, { text: 'two' }])
  assert.deepEqual(frames.take(Buffer.from([0x88, 0x80, 1, 2, 3, 4])), [{ close: true }])
  assert.deepEqual(new Frames().take(Buffer.from([0x89, 0x80, 1, 2, 3, 4])), [{ ping: Buffer.alloc(0) }])
  assert.deepEqual(new Frames({ most: 1000 }).take(frame('q'.repeat(1001), { mask: true })), [{ close: true, why: 'too long' }])
  assert.deepEqual(new Frames().take(Buffer.from([0x82, 0x81, 1, 2, 3, 4, 9])), [{ close: true, why: 'not text' }], 'binary is not spoken here')
})
