// The replay's audit log, without a radio: replay.mjs with a stand-in for the Swift helper, which writes the same event
// lines. Every write of the phone must be in the log, with the recording's answer where there was one, and the summary
// printed by log.mjs must list the update attempt in full. Takes about five seconds.
// Run: node --test sim/bluetooth/test/replay.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { spawnSync } from 'node:child_process'
import { mkdtempSync, readFileSync } from 'node:fs'
import { tmpdir } from 'node:os'
import { join, dirname } from 'node:path'
import { fileURLToPath } from 'node:url'

const HERE = dirname(fileURLToPath(import.meta.url))

test('the replay writes the phone\'s writes, the recording\'s answers and the other events to the audit log', () => {
  const folder = mkdtempSync(join(tmpdir(), 'kingsong-replay-')), auditFile = join(folder, 'audit.jsonl')
  const run = spawnSync(process.execPath, [join(HERE, '../replay.mjs'), '--helper', join(HERE, 'fake-helper.mjs'), '--audit', auditFile, '--name', 'KSN-TEST'], { encoding: 'utf8' })
  assert.equal(run.status, 0, run.stderr.slice(-500))
  const lines = readFileSync(auditFile, 'utf8').trim().split('\n').map(l => JSON.parse(l))
  assert.deepEqual([lines[0].event, lines[0].mode, lines[0].name], ['session', 'replay', 'KSN-TEST'])
  assert.deepEqual(lines.filter(l => !['write', 'session'].includes(l.event)).map(l => l.event).sort(), ['end', 'read', 'subscribed', 'unsubscribed'])
  const writes = lines.filter(l => l.event === 'write')
  assert.deepEqual(writes.map(l => [l.command, l.bridge, l.phone, l.changes]), [['9B', 'replay', 1, null], ['63', 'replay', 1, null], ['70', 'replay', 1, 'update']])
  assert.deepEqual(writes[0].answer.map(a => a.kind), ['BB'])
  assert.equal(writes[1].answer, 'none in 0.5 s')
  assert.ok(writes[0].run > 1 && writes[0].run < 3 && !('wheel' in writes[0]), 'the time is the run\'s: there is no wheel')
  assert.ok(lines.every(l => !/[0-9a-f]{8}-[0-9a-f]{4}-/i.test(JSON.stringify(l))), 'no identifier of a phone is in the log')

  const shown = spawnSync(process.execPath, [join(HERE, '../log.mjs'), auditFile], { encoding: 'utf8' })
  assert.equal(shown.status, 0)
  assert.match(shown.stdout, /1 session/)
  assert.match(shown.stdout, /9B\s+1\s+1 answered/)
  assert.match(shown.stdout, /\[update\] Start a controller update.*70 14 5a 5a/)
})
