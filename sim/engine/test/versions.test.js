// The helper that runs a job for every controller version: how many worker threads it starts.
import test from 'node:test'
import assert from 'node:assert/strict'
import { lanes, pick } from './versions.js'

test('with no setting, one thread for each processor but one, and never more than there are runs', () => {
  assert.equal(lanes(20, undefined, 10), 9)
  assert.equal(lanes(3, undefined, 10), 3)
  assert.equal(lanes(20, undefined, 1), 1)
})

test('the KS_JOBS setting, which tools/verify.py gives, holds the number of threads down', () => {
  assert.equal(lanes(20, '3', 10), 3)
  assert.equal(lanes(2, '5', 10), 2)
  assert.equal(lanes(20, '0', 10), 1)
  assert.equal(lanes(20, '', 10), 9)
  assert.equal(lanes(20, 'many', 10), 9)
})

const LIST = ['KS-S16P_v237-decrypted.bin', 'KS-S16P_v254-decrypted.bin', 'KS-S16Pt_v255-decrypted.bin']

test('with no setting the long tests run the newest version only: the last file of the list', () => {
  assert.deepEqual(pick(LIST, undefined), [LIST[2]])
  assert.deepEqual(pick(LIST, ''), [LIST[2]])
  assert.deepEqual(pick([], undefined), [])
})

test('KS_VERSIONS=all, which tools/verify.py --full gives, is every file', () => {
  assert.deepEqual(pick(LIST, 'all'), LIST)
})

test('KS_VERSIONS can name versions; with none of them in the list, or with anything else, it is the newest', () => {
  assert.deepEqual(pick(LIST, '254'), [LIST[1]])
  assert.deepEqual(pick(LIST, '237,255'), [LIST[0], LIST[2]])
  assert.deepEqual(pick(LIST, '113'), [LIST[2]])
  assert.deepEqual(pick(LIST, 'every'), [LIST[2]])
})
