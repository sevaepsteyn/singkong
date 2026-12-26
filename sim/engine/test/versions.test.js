// The helper that runs a job for every controller version: how many worker threads it starts.
import test from 'node:test'
import assert from 'node:assert/strict'
import { lanes } from './versions.js'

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
