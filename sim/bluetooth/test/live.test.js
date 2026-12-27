// The live program end to end without a radio: live.mjs runs controller 2.55 in real time, and a stand-in for the Swift
// helper plays the phone over the same pipe. What the stand-in was told to send must be what the controller answers.
// The audit log must hold every write, and --keep must carry the chip's flash from one run to the next.
// Needs the decrypted controller file of 2.55. Takes about forty seconds.
// Run: node --test sim/bluetooth/test/live.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { spawnSync } from 'node:child_process'
import { mkdtempSync, readFileSync } from 'node:fs'
import { tmpdir } from 'node:os'
import { join, dirname } from 'node:path'
import { fileURLToPath } from 'node:url'
import { files } from '../../engine/test/versions.js'

const HERE = dirname(fileURLToPath(import.meta.url))
const skip = !files.some(f => f.includes('_v255')) && 'needs the decrypted controller file of 2.55'

test('a phone on the pipe gets the model, the serial number and the status messages of a ride, and cannot start an update', { skip }, () => {
  const folder = mkdtempSync(join(tmpdir(), 'kingsong-live-')), log = join(folder, 'sent.json'), auditFile = join(folder, 'audit.jsonl')
  const run = spawnSync(process.execPath, [join(HERE, '../live.mjs'), '--script', '--seconds', '8', '--helper', join(HERE, 'fake-helper.mjs'), '--log', log, '--audit', auditFile], { encoding: 'utf8' })
  assert.equal(run.status, 0, run.stderr.slice(-500))
  const sent = JSON.parse(readFileSync(log)).map(line => { assert.match(line, /^send ([0-9a-f]{2})+$/); return line.slice(5).match(/../g).map(h => parseInt(h, 16)) })
  const kind = n => sent.filter(m => m.length === 20 && m[16] === n)
  assert.equal(String.fromCharCode(...kind(0xBB)[0].slice(2, 14)), 'KS-S16P-0255')
  assert.equal(String.fromCharCode(...kind(0xB3)[0].slice(2, 16), ...kind(0xB3)[0].slice(17)), 'KSSE61SIMULATED00')
  const speeds = kind(0xA9).map(m => (m[4] | m[5] << 8) / 100)
  assert.ok(speeds.length >= 6, `status messages for about six seconds: ${speeds.length}`)
  assert.ok(Math.max(...speeds) > 3, `the scripted rider gets the wheel moving: ${speeds}`)
  assert.ok(sent.every(m => m[0] === 0xAA && m[1] === 0x55), 'nothing of the module talk reaches the phone')
  assert.match(run.stderr, /Not passed on \(held back\): aa55(00){14}70145a5a/, 'the update command was held back and said so')
  assert.match(run.stderr, /Phone 1 is connected/)

  // the audit log: the session, the phone's subscription and read, and each write with what became of it
  const lines = readFileSync(auditFile, 'utf8').trim().split('\n').map(l => JSON.parse(l))
  assert.deepEqual([lines[0].event, lines[0].mode, lines[0].flash, lines.at(-1).event, lines.at(-1).writes], ['session', 'live', 'a new wheel', 'end', 3])
  assert.ok(lines.some(l => l.event === 'subscribed' && l.phone === 1 && l.most === 182) && lines.some(l => l.event === 'read' && l.phone === 1))
  const writes = lines.filter(l => l.event === 'write')
  assert.deepEqual(writes.map(l => [l.command, l.bridge, l.phone]), [['9B', 'passed', 1], ['63', 'passed', 1], ['70', 'held', 1]])
  assert.deepEqual(writes.map(l => Array.isArray(l.answer) ? l.answer.map(a => a.kind) : l.answer), [['BB'], ['B3'], 'not passed on'])
  assert.ok(writes[0].wheel > 3 && writes[0].wheel < 6, `the wheel's time of the write: ${writes[0].wheel}`)
  assert.match(writes[1].answer[0].bytes, /^aa 55 4b 53 53 45 36 31/, 'the answer is in the log, byte for byte')
})

test('--keep carries the chip\'s flash to the next run, and --fresh starts from a new wheel again', { skip }, () => {
  const folder = mkdtempSync(join(tmpdir(), 'kingsong-keep-')), state = join(folder, 'wheel.bin'), auditFile = join(folder, 'audit.jsonl')
  const command = (n, data = []) => 'aa55' + [...data, ...Array(14 - data.length).fill(0), n].map(b => b.toString(16).padStart(2, '0')).join('') + '145a5a'
  // The run's answer to "what is the idle time before power-off" (3F), in seconds
  const idle = (more, writes) => {
    const run = spawnSync(process.execPath, [join(HERE, '../live.mjs'), '--seconds', '6', '--helper', join(HERE, 'fake-helper.mjs'), '--log', join(folder, 'sent.json'), '--audit', auditFile, '--state', state, ...more],
      { encoding: 'utf8', env: { ...process.env, FAKE_WRITES: writes.join(',') } })
    assert.equal(run.status, 0, run.stderr.slice(-500))
    const sent = JSON.parse(readFileSync(join(folder, 'sent.json'))).map(line => line.slice(5).match(/../g).map(h => parseInt(h, 16)))
    const answer = sent.filter(m => m.length === 20 && m[16] === 0x3F).at(-1)
    return answer[4] | answer[5] << 8
  }
  assert.equal(idle(['--keep'], [command(0x3F, [1, 0, 900 & 255, 900 >> 8]), command(0x3F)]), 900, 'set to 900 s in the first run')
  assert.equal(idle(['--keep'], [command(0x3F)]), 900, 'the second run starts from the kept flash')
  assert.equal(idle([], [command(0x3F)]), 600, 'without --keep the run starts from a new wheel: 600 s')
  assert.equal(idle(['--keep', '--fresh'], [command(0x3F)]), 600, '--fresh throws the kept flash away')
  const sessions = readFileSync(auditFile, 'utf8').trim().split('\n').map(l => JSON.parse(l)).filter(l => l.event === 'session')
  assert.deepEqual(sessions.map(l => l.flash), ['a new wheel', 'kept from the last run', 'a new wheel', 'a new wheel'], 'one log file, added to by each run')
})
