// Which controller program the next ride starts with: a file chosen by hand stays chosen, with and without a list of files
import test from 'node:test'
import assert from 'node:assert/strict'
import { Programs, OWN } from '../programs.js'

const listed = { value: 'KS-S16Pt_v255-decrypted.bin', label: '2.55 (KS-S16Pt)' }, file = new Uint8Array([1, 2, 3])
const made = () => new Programs(async name => `the bytes of ${name}`)

test('a file chosen by hand is given at every start, until one of the list is chosen; then it can be chosen again', async () => {
  const programs = made(), name = programs.keep('KS-S16P_v254-decrypted.bin', file), own = { value: OWN, label: name }
  assert.equal(name, 'KS-S16P_v254')
  for (let k = 0; k < 3; k++) assert.deepEqual(await programs.get(own), { name, firmware: file })
  assert.deepEqual(await programs.get(listed), { name: listed.label, firmware: `the bytes of ${listed.value}` })
  assert.deepEqual(await programs.get(own), { name, firmware: file })
})

test('a second file takes the place of the first', async () => {
  const programs = made(), other = new Uint8Array([4])
  programs.keep('a.bin', file); assert.equal(programs.keep('b.bin', other), 'b')
  assert.deepEqual(await programs.get({ value: OWN, label: 'b' }), { name: 'b', firmware: other })
})

test('with no list and no file there is nothing to start', async () => {
  assert.equal(await made().get(undefined), null); assert.equal(await made().get({ value: OWN, label: '' }), null)
})
