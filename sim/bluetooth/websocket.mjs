// What the relay (page.mjs) needs to speak WebSocket with the simulator's page, without a package: who may connect, the
// handshake's answer, and the frames (RFC 6455). Only whole text frames are spoken; a frame in pieces, binary, or anything
// longer than `most` ends the talk. For Node: it uses Node's Buffer and crypto.
import { createHash, randomBytes, timingSafeEqual } from 'node:crypto'

const LOCAL = /^http:\/\/(localhost|127\.0\.0\.1|\[::1\])(:\d{1,5})?$/         // a page served from this computer, over plain http
const HOST = /^(localhost|127\.0\.0\.1|\[::1\])(:\d{1,5})?$/

// May this request become the socket? origin and host: the request's headers. url: its path and query. token: this run's.
// busy: a page is connected already. Gives { ok: true }, or { ok: false, status, why } for the refusal
export function allowed({ origin, url, host, token, busy }) {
  const no = (status, why) => ({ ok: false, status, why })
  if (typeof origin !== 'string' || !LOCAL.test(origin)) return no(403, 'only a page served from this computer may connect')
  if (typeof host !== 'string' || !HOST.test(host)) return no(403, 'asked for under another name than this computer\'s own')
  let asked
  try { asked = new URL(url, 'http://127.0.0.1') } catch { return no(404, 'no such place') }
  if (asked.pathname !== '/') return no(404, 'no such place')
  const given = Buffer.from(asked.searchParams.get('token') ?? ''), wanted = Buffer.from(token)
  if (given.length !== wanted.length || !timingSafeEqual(given, wanted)) return no(403, 'the token is not this run\'s')
  if (busy) return no(409, 'another page is connected already')
  return { ok: true }
}

// The value of Sec-WebSocket-Accept for a request's Sec-WebSocket-Key
export const accept = key => createHash('sha1').update(key + '258EAFA5-E914-47DA-95CA-C5AB0DC85B11').digest('base64')

// One text frame. mask: as a browser must send it (the tests' stand-in for the page); a server sends without
export function frame(text, { mask = false, code = 1 } = {}) {
  const data = Buffer.from(text), n = data.length
  const head = n < 126 ? Buffer.from([0x80 | code, n]) : n < 65536 ? Buffer.from([0x80 | code, 126, n >> 8, n & 255]) : Buffer.from([0x80 | code, 127, 0, 0, 0, 0, n >>> 24, n >> 16 & 255, n >> 8 & 255, n & 255])
  if (!mask) return Buffer.concat([head, data])
  head[1] |= 0x80
  const key = randomBytes(4), masked = Buffer.from(data)
  for (let i = 0; i < n; i++) masked[i] ^= key[i & 3]
  return Buffer.concat([head, key, masked])
}

// Takes the bytes of a connection as they come and gives the frames in them: { text }, { ping: data }, { pong: true } or
// { close: true, why }. After a close it gives nothing more
export class Frames {
  #rest = Buffer.alloc(0); #closed = false

  constructor({ most = 65536 } = {}) { this.most = most }

  take(bytes) {
    const out = []
    if (this.#closed) return out
    this.#rest = Buffer.concat([this.#rest, bytes])
    const end = why => { this.#closed = true; this.#rest = Buffer.alloc(0); out.push(why ? { close: true, why } : { close: true }); return out }
    for (;;) {
      const rest = this.#rest
      if (rest.length < 2) return out
      const whole = rest[0] & 0x80, code = rest[0] & 0x0F, masked = rest[1] & 0x80
      let n = rest[1] & 0x7F, at = 2
      if (n === 126) { if (rest.length < 4) return out; n = rest.readUInt16BE(2); at = 4 }
      else if (n === 127) { if (rest.length < 10) return out; if (rest.readUInt32BE(2)) return end('too long'); n = rest.readUInt32BE(6); at = 10 }
      if (n > this.most) return end('too long')
      const key = masked ? at : -1
      if (masked) at += 4
      if (rest.length < at + n) return out
      const data = Buffer.from(rest.subarray(at, at + n))
      if (masked) for (let i = 0; i < n; i++) data[i] ^= rest[key + (i & 3)]
      this.#rest = rest.subarray(at + n)
      if (code === 8) return end()
      if (code === 9) out.push({ ping: data })
      else if (code === 10) out.push({ pong: true })
      else if (code === 1 && whole) out.push({ text: data.toString('utf8') })
      else return end(code === 1 || code === 0 ? 'in pieces' : 'not text')
    }
  }
}
