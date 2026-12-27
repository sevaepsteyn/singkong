// run.sh's help: what it prints for no command, for "help", and for a removed or unknown word. None of these builds
// anything or starts the radio. Run: node --test sim/bluetooth/test/run.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { spawnSync } from 'node:child_process'
import { join, dirname } from 'node:path'
import { fileURLToPath } from 'node:url'

const script = join(dirname(fileURLToPath(import.meta.url)), '../run.sh')
const run = (...words) => spawnSync('sh', [script, ...words], { encoding: 'utf8' })

test('no command and "help" print the help: every command, and which one is for the page and which for the terminal', () => {
  for (const got of [run(), run('help'), run('--help')]) {
    assert.deepEqual([got.status, got.stderr], [0, ''])
    for (const word of ['page', 'live', 'log', 'build', 'test', 'help']) assert.match(got.stdout, new RegExp(`run\\.sh ${word} `))
    assert.match(got.stdout, /run\.sh page .*3D page.*key/); assert.match(got.stdout, /run\.sh live .*terminal/); assert.match(got.stdout, /only one/)
    assert.doesNotMatch(got.stdout, /run\.sh start/)
  }
})

test('"start" says it is gone and names page and live; another unknown word is named; both fail and print the help', () => {
  const start = run('start'), other = run('pgae', '--port', '1')
  assert.deepEqual([start.status, start.stdout, other.status, other.stdout], [2, '', 2, ''])
  assert.match(start.stderr, /^"start" is gone.*"page".*"live"/); assert.match(other.stderr, /^"pgae" is not a command/)
  for (const got of [start, other]) assert.match(got.stderr, /run\.sh page /)
})
