// The processor core against Unicorn, one instruction at a time: up to 300 random cases of every kind of instruction a Cortex-M3 has.
// The cases are made by sim/fuzz.py, so this needs the Python environment. No firmware is needed.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { execFileSync } from 'node:child_process'
import { existsSync, mkdtempSync, readFileSync, rmSync } from 'node:fs'
import { tmpdir } from 'node:os'
import { join, dirname } from 'node:path'
import { fileURLToPath } from 'node:url'
import { check } from '../fuzz.js'

const ROOT = join(dirname(fileURLToPath(import.meta.url)), '../../..'), PYTHON = join(ROOT, '.venv/bin/python')
const before = [5, 7, ...Array(11).fill(0), 0x20002000, 0, 0]
const after = [12, 7, ...Array(11).fill(0), 0x20002000, 0, 0x8001002, 0]

test('a case that the core gets right gives no difference', () => {
  assert.deepEqual(check([['adds r0, r0, r1', '4018', 1, before, after, []]]), [])
})

test('a wrong register, flag or memory byte is reported with the instruction', () => {
  const wrong = check([
    ['adds r0, r0, r1', '4018', 1, before, after.with(0, 13), []],
    ['adds r0, r0, r1', '4018', 1, before, after.with(16, 0x40000000), []],
    ['adds r0, r0, r1', '4018', 1, before, after, [[0x20002000, 1]]],
  ])
  assert.equal(wrong.length, 3)
  assert.match(wrong[0], /^adds r0, r0, r1 \(4018\).*r0: core 0000000c, reference 0000000d/)
  assert.match(wrong[1], /flags: core 00000000, reference 40000000/)
  assert.match(wrong[2], /memory: core \[\], reference \[\[536879104,1\]\]/)
})

test('an instruction the core does not know is reported, not thrown', () => {
  assert.match(check([['made up', 'ffffffff', 1, before, after, []]])[0], /not known/)
})

test('a case that must be refused is reported if the core runs it', () => {
  assert.match(check([['cbz r0, 4', '00b1', 1, before, null]])[0], /must be refused, but it ran/)
  assert.deepEqual(check([['cbz r0, 4', '00b1', 1, before, null]], false, undefined, true), [])
})

test('as a Cortex-M0+ the core runs every kind of instruction in ARM\'s list as Unicorn does, and refuses the rest and unaligned addresses', { skip: !existsSync(PYTHON) && 'needs .venv' }, () => {
  const folder = mkdtempSync(join(tmpdir(), 'fuzz-')), file = join(folder, 'cases.jsonl')
  try {
    execFileSync(PYTHON, ['-m', 'sim.fuzz', '300', '2', file, 'm0plus'], { cwd: ROOT })
    const cases = readFileSync(file, 'utf8').trim().split('\n').map(line => JSON.parse(line)), runs = cases.filter(c => c[4] !== null)
    const kinds = new Set(runs.map(c => c[0].split(' ')[0]))
    assert.ok(runs.length > 12_000 && kinds.size >= 55 && cases.length - runs.length > 15_000, `${runs.length} that run, of ${kinds.size} kinds; ${cases.length - runs.length} refused`)
    assert.deepEqual(check(cases, false, undefined, true).slice(0, 5), [])
    const made = { count: 0 }
    assert.deepEqual(check(cases, true, made, true).slice(0, 5), [])
    assert.ok(made.count > 10_000, `only ${made.count} cases were translated`)
  } finally { rmSync(folder, { recursive: true }) }
})

test('every kind of Cortex-M3 instruction gives the same result as Unicorn, in step() and translated', { skip: !existsSync(PYTHON) && 'needs .venv' }, () => {
  const folder = mkdtempSync(join(tmpdir(), 'fuzz-')), file = join(folder, 'cases.jsonl')
  try {
    execFileSync(PYTHON, ['-m', 'sim.fuzz', '300', '1', file], { cwd: ROOT })
    const cases = readFileSync(file, 'utf8').trim().split('\n').map(line => JSON.parse(line))
    const kinds = new Set(cases.map(c => c[0].replace(/^it; /, '').split(' ')[0].replace(/\.w$/, '')))
    assert.ok(cases.length > 29_000 && kinds.size >= 110, `${cases.length} cases of ${kinds.size} kinds`)
    assert.deepEqual(check(cases).slice(0, 5), [])
    // and the same cases through the functions that translate.js makes of them
    const made = { count: 0 }
    assert.deepEqual(check(cases, true, made).slice(0, 5), [])
    assert.ok(made.count > 20_000, `only ${made.count} cases were translated`)
  } finally { rmSync(folder, { recursive: true }) }
})
