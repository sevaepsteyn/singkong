// Lock-step check of the processor core against a reference run recorded by the Python probe (sim/trace.py).
// The core gets the same program. Register values and interrupts come from the recording, in order. The core must show the same
// processor state at every recorded point, and make the same register reads and writes. The first difference stops the check.
//
// Command line: node sim/engine/lockstep.js <program file> <trace file>

import { Core } from './core.js'

const NAMES = [...Array.from({ length: 13 }, (_, i) => 'r' + i), 'sp', 'lr', 'pc', 'flags']
const RAM = 0x20000000, RAM_BITS = 0x22000000, RAM_BITS_END = 0x22400000, VTOR = 0xE000ED08
const h = v => (v >>> 0).toString(16).padStart(8, '0')

// One entry of the recording as text
function show(e) {
  if (!e) return 'nothing more'
  switch (e[0]) {
    case 'r': return `read ${h(e[1])} (${e[2]} bytes), giving ${h(e[3])}`
    case 'w': return `write ${h(e[3])} to ${h(e[1])} (${e[2]} bytes)`
    case 'x': return `interrupt ${e[2]} at instruction ${e[1]}`
    case 'c': return `state at instruction ${e[1]}`
    case 'm': return `memory changed from outside at ${h(e[1])}${e.length > 3 ? ` before instruction ${e[3]}` : ''}`
    default: return `end at instruction ${e[1]}`
  }
}

// Repeat the recorded run. Returns counts of what was checked, or throws at the first difference.
// For the battery's chip: small: the core is a Cortex-M0+. below: bytes at the start of flash, under the program. plain: a
// second piece of flash as [address, size], which the recording does not list the uses of, as for the rest of memory
export function replay(image, base, events, { small = false, below = null, plain = null } = {}) {
  let i = 0, agreed = 0
  const counts = { steps: 0, states: 0, uses: 0, interrupts: 0 }
  const fail = text => { throw new Error(`${text}\nat instruction ${core.steps}, pc ${h(core.r[15])}; last state that agreed: instruction ${agreed}`) }

  // Memory that an effect changed behind the program's back comes first: apply it
  // One that carries an instruction count is not tied to a register use: the main loop below applies it at that count
  const outside = () => { for (; i < events.length && events[i][0] === 'm' && events[i].length === 3; i++) core.load(events[i][1], Uint8Array.from(events[i][2].match(/../g) ?? [], b => parseInt(b, 16))) }

  const second = plain && new DataView(new Uint8Array(plain[1]).fill(0xFF).buffer), inside = address => second !== null && address >= plain[0] && address < plain[0] + plain[1]

  const bus = {
    read(address, size) {
      if (inside(address)) { const o = address - plain[0]; return size === 4 ? second.getUint32(o, true) : size === 2 ? second.getUint16(o, true) : second.getUint8(o) }
      outside()
      const e = events[i]
      if (!e || e[0] !== 'r' || e[1] !== address || e[2] !== size) fail(`core read ${h(address)} (${size} bytes); reference has: ${show(e)}`)
      i++; counts.uses++
      return e[3]
    },
    write(address, size, value) {
      if (inside(address)) { const o = address - plain[0]; if (size === 4) second.setUint32(o, value, true); else if (size === 2) second.setUint16(o, value, true); else second.setUint8(o, value); return }
      outside()
      const e = events[i]
      if (!e || e[0] !== 'w' || e[1] !== address || e[2] !== size) fail(`core wrote ${h(value)} to ${h(address)} (${size} bytes); reference has: ${show(e)}`)
      if (e[3] !== value) fail(`core wrote ${h(value)} to ${h(address)}; reference wrote ${h(e[3])}`)
      i++; counts.uses++
      if (address === VTOR) core.vtor = value
      if (!small && address >= RAM_BITS && address < RAM_BITS_END) {      // a bit-band address: one bit of a word in RAM
        const word = RAM + ((address - RAM_BITS) >>> 5 & ~3), bit = (address - RAM_BITS) >>> 2 & 31
        core.write32(word, core.read32(word) & ~(1 << bit) | (value & 1) << bit)
      }
    },
  }
  const core = new Core(bus, { small })
  if (below) core.load(0x08000000, below)
  core.load(base, image); core.reset(base)
  if (events[0]?.[0] === 'c' && events[0][1] === 0) core.xpsr = events[0][2][16]      // a real chip does not define the flags at reset

  // The instruction count of the next state, interrupt or end in the recording: the core may not run past it
  const mark = from => { for (let k = from; k < events.length; k++) { const e = events[k]; if (e[0] === 'c' || e[0] === 'x' || e[0] === 'end') return e[1]; if (e[0] === 'm' && e.length > 3) return e[3] } return Infinity }

  while (i < events.length) {
    const e = events[i], kind = e[0]
    if (kind === 'm' && e.length > 3) {                      // memory changed from outside before a given instruction
      if (core.steps < e[3]) { core.step(); continue }
      core.load(e[1], Uint8Array.from(e[2].match(/../g) ?? [], b => parseInt(b, 16))); i++
      continue
    }
    if (kind === 'r' || kind === 'w' || kind === 'm') {
      if (core.steps >= mark(i)) fail(`reference has: ${show(e)}; core did not do that`)
      core.step()
      continue
    }
    if (core.steps < e[1]) { core.step(); continue }
    if (core.steps > e[1]) fail(`core is past: ${show(e)}`)
    i++
    if (kind === 'x') { core.enter(e[2]); counts.interrupts++ }
    else if (kind === 'c') {
      const mine = [...core.r.slice(0, 15), core.r[15], core.xpsr]
      const differ = NAMES.filter((_, k) => mine[k] !== e[2][k] >>> 0).map(name => `${name}: core ${h(mine[NAMES.indexOf(name)])}, reference ${h(e[2][NAMES.indexOf(name)])}`)
      if (differ.length) fail('state differs: ' + differ.join('; '))
      agreed = e[1]; counts.states++
    } else { counts.steps = core.steps; break }
  }
  return counts
}

if (process.argv[1]?.endsWith('lockstep.js')) {
  const { readFileSync } = await import('node:fs')
  const events = readFileSync(process.argv[3], 'utf8').trim().split('\n').map(line => JSON.parse(line))
  const started = performance.now(), result = replay(readFileSync(process.argv[2]), 0x8008000, events)
  console.log(JSON.stringify(result), `in ${((performance.now() - started) / 1000).toFixed(1)} s`)
}
