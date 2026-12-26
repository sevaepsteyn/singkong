// The live program end to end without a radio: live.mjs runs controller 2.55 in real time, and a stand-in for the Swift
// helper plays the phone over the same pipe. What the stand-in was told to send must be what the controller answers.
// Needs the decrypted controller file of 2.55. Takes about fifteen seconds.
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
  const log = join(mkdtempSync(join(tmpdir(), 'kingsong-live-')), 'sent.json')
  const run = spawnSync(process.execPath, [join(HERE, '../live.mjs'), '--script', '--seconds', '8', '--helper', join(HERE, 'fake-helper.mjs'), '--log', log], { encoding: 'utf8' })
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
  assert.match(run.stderr, /A phone is connected/)
})
