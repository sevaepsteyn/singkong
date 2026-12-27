// Check the processor core against single-instruction cases made by the Python reference (sim/fuzz.py): the same instruction with
// the same register values and memory must leave the same registers, flags and memory behind.
// It can check the core's faster way too: the function that translate.js makes from each case, with step() for whatever
// that leaves out.
//
// Command line: node sim/engine/fuzz.js <cases file>

import { Core, build } from './core.js'
import { translate } from './translate.js'

const FLASH = 0x8000000, RAM = 0x20000000, CODE = 0x8001000, WINDOW = 0x4000
const pattern = i => (i * 31 + (i >> 8) * 17 + 5) & 0xFF      // the same fixed pattern as in sim/fuzz.py
const PATTERN = Uint8Array.from({ length: WINDOW }, (_, i) => pattern(i))
const NAMES = [...Array.from({ length: 13 }, (_, i) => 'r' + i), 'sp', 'lr', 'pc', 'flags']
const h = v => (v >>> 0).toString(16).padStart(8, '0')

// Run every case. Returns the differences as text, one for each case that differs. translated: run each case as a
// translated function where there is one; `made` then counts the cases that had one. small: on a Cortex-M0+. A case with null
// for its result must be refused: the core must stop with an error that says so
export function check(cases, translated = false, made = { count: 0 }, small = false) {
  const bus = { read(a) { throw new Error(`read outside memory: ${h(a)}`) }, write(a) { throw new Error(`write outside memory: ${h(a)}`) } }
  const core = new Core(bus, { small }), ram = new Uint8Array(core.ram.buffer), differences = []
  core.load(FLASH, PATTERN)
  for (const [text, code, steps, before, after, memory] of cases) {
    ram.set(PATTERN)
    core.load(CODE, PATTERN.subarray(CODE - FLASH, CODE - FLASH + 16))
    core.load(CODE, Uint8Array.from(code.match(/../g), b => parseInt(b, 16)))
    core.reset(FLASH)
    for (let i = 0; i < 15; i++) core.r[i] = before[i]
    core.r[15] = CODE; core.xpsr = before[15]
    let problem = ''
    try {
      let left = steps
      const found = translated && core.it === 0 ? translate(core.flash, CODE, steps, small) : null
      if (found) { left -= build(found.source)(core, core.r, core.ram, core.flash, steps); made.count++ }
      if (left > 0) core.run(left)
    } catch (e) { problem = e.message }
    if (after === null) problem = /not known|not a multiple/.test(problem) ? '' : `must be refused, but ${problem || 'it ran'}`
    else if (!problem) {
      const mine = [...core.r, (core.xpsr & 0xFE00FC00) >>> 0]
      const wrong = NAMES.filter((_, k) => mine[k] !== after[k] >>> 0).map(n => `${n}: core ${h(mine[NAMES.indexOf(n)])}, reference ${h(after[NAMES.indexOf(n)])}`)
      const changed = []
      for (let i = 0; i < WINDOW; i++) if (ram[i] !== PATTERN[i]) changed.push([RAM + i, ram[i]])
      if (JSON.stringify(changed) !== JSON.stringify(memory)) wrong.push(`memory: core ${JSON.stringify(changed.slice(0, 8))}, reference ${JSON.stringify(memory.slice(0, 8))}`)
      problem = wrong.join('; ')
    }
    if (problem) differences.push(`${text} (${code}), before ${before.map(h).join(' ')}: ${problem}`)
  }
  return differences
}

if (process.argv[1]?.endsWith('fuzz.js')) {
  const { readFileSync } = await import('node:fs')
  const cases = readFileSync(process.argv[2], 'utf8').trim().split('\n').map(line => JSON.parse(line))
  const differences = check(cases), kinds = new Map()
  for (const d of differences) { const kind = d.replace(/^it; /, '').split(' ')[0]; kinds.set(kind, (kinds.get(kind) ?? 0) + 1) }
  console.log(`${cases.length} cases, ${differences.length} differ`)
  console.log([...kinds].sort((a, b) => b[1] - a[1]).map(([k, n]) => `${k}:${n}`).join(' '))
  for (const d of differences.slice(0, Number(process.argv[3] ?? 12))) console.log(d)
}
