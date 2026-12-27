// A controller file as KingSong publishes it is made readable in the page; one that is readable already is left alone.
// The made-up image here is enciphered with Node's own AES, not with the code under test.
import test from 'node:test'
import assert from 'node:assert/strict'
import { createCipheriv } from 'node:crypto'
import { readFileSync, existsSync } from 'node:fs'
import { plain, startable, KEY } from '../image.js'

// A made-up image of 64 bytes: a stack address in RAM, a start address inside the image with the Thumb bit, then counting bytes
function made() {
  const b = new Uint8Array(64); for (let k = 8; k < 64; k++) b[k] = k * 7 & 255
  new DataView(b.buffer).setUint32(0, 0x20005000, true); new DataView(b.buffer).setUint32(4, 0x08008021, true)
  return b
}
// The same bytes as KingSong would publish them: AES-256-CBC, a start block of zeros, no padding
function published(bytes) {
  const c = createCipheriv('aes-256-cbc', Buffer.from(KEY, 'hex'), Buffer.alloc(16)); c.setAutoPadding(false)
  return new Uint8Array(Buffer.concat([c.update(bytes), c.final()]))
}

test('a readable image is known by its two start addresses', () => {
  assert.equal(startable(made()), true)
  assert.equal(startable(published(made())), false)
  assert.equal(startable(new Uint8Array(4)), false)
})

test('a published file comes out readable, byte for byte', async () => {
  assert.deepEqual(await plain(published(made())), made())
})

test('a readable file is given back as it is', async () => {
  assert.deepEqual(await plain(made()), made())
})

test('anything else is refused, with words that do not blame the user', async () => {
  await assert.rejects(plain(new Uint8Array(64).fill(3)), /not a controller program/)
  await assert.rejects(plain(new Uint8Array(30).fill(3)), /not a controller program/)
})

const folder = new URL('../../../firmware/controller/', import.meta.url), name = 'KS-S16Pt_v255'
const have = existsSync(new URL(`${name}.bin`, folder)) && existsSync(new URL(`${name}-decrypted.bin`, folder))
test('KingSong\'s 2.55 as published gives the file the Python tool made', { skip: !have && 'needs the controller files' }, async () => {
  const out = await plain(new Uint8Array(readFileSync(new URL(`${name}.bin`, folder))))
  assert.deepEqual(out, new Uint8Array(readFileSync(new URL(`${name}-decrypted.bin`, folder))))
})
