// Speed: turns a run of the program's instructions into the text of one JavaScript function that does the same as the
// processor core (core.js) does one instruction at a time. The core runs such a function where it has one and its own
// step() everywhere else, so nothing here has to know every instruction: translate() stops in front of the first one it
// does not know. core.js is the description of what each instruction does; this file must follow it to the letter, and
// test/translate.test.js runs KingSong's programs both ways and compares.
//
// The function gets the core (c), its registers (r), the two memories (ram, flash) and the most instructions it may run
// (limit), and returns how many it ran. It ends early, after a whole instruction, when the instruction used an address
// outside flash and RAM, or wrote to flash: a part of the chip may then have asked for
// attention or changed the program. It leaves the count of instructions, the address of the next one and the state of a
// conditional group as step() would have.
// A function follows a branch or a call to a fixed address, and a return to the call it followed, so it is not one
// stretch of the program. Where it goes on like that, and every few instructions, it first looks whether the next piece
// still fits in the limit. Constants that an instruction loads from flash are read here, once. The core is told every
// address that was read (`used`) and throws the function away when flash changes there.

import { small as known } from './small.js'

const FLASH = 0x08000000, FLASH_SIZE = 0x80000, RAM = 0x20000000, RAM_SIZE = 0x20000
export const FENCE = 6                             // a fence over RAM is in pieces of 64 bytes: see core.js
const LONGEST = 32                                   // the most instructions in one function
const PIECE = 4                                      // the most instructions before it looks at the limit again

// Each condition as the core's holds() works it out, from the flags
export const CONDITIONS = ['c.z !== 0', 'c.z === 0', 'c.c !== 0', 'c.c === 0', 'c.n !== 0', 'c.n === 0', 'c.v !== 0', 'c.v === 0',
  '(c.c !== 0 && c.z === 0)', '(c.c === 0 || c.z !== 0)', 'c.n === c.v', 'c.n !== c.v', '(c.n === c.v && c.z === 0)', '(c.n !== c.v || c.z !== 0)']

const u32 = x => x >>> 0

// For the small processor (core.js): stop with an error if the address in a is not a multiple of the size
const aligned = (at, size) => at.small && size > 1 ? `if (a & ${size - 1}) { ${careful(at)} c.unaligned(a, ${size}); } ` : ''

// End the function here: this instruction was number at.k in it. The next address must be in r[15] already.
// A region (region.js, at.region) has its own words for these two: it goes on after a register was used, unless it must not
const leave = at => at.region ? at.region.leave(at) : `c.steps = s + ${at.k};${at.it ? ` c.it = ${at.it};` : ''} return ${at.k};`

// Before anything that may reach the bus: the core's count and next address as step() has them at that moment
const careful = at => at.region ? at.region.careful(at) : `c.steps = s + ${at.k}; r[15] = ${at.next};`

// After a change to an interrupt mask, as the core's masks(): leave with a call for attention unless there is no need
const masks = at => `if (c.masked === null || c.masked()) { c.attention = true; r[15] = ${at.next}; ${leave(at)} }`

// Jump to the address in x, as the core's jump(): in a handler, an address that starts with F is the special return value
const JUMP = 'if (c.ipsr !== 0 && x >>> 28 === 15) c.jump(x); else r[15] = x & -2;'

// The end of an instruction that jumps to the address in x. If the function followed a call here (at.back is where that
// call returns to), it leaves only when x is some other address, and goes on from there otherwise
const jumped = at => at.back ? `if (x !== ${u32(at.back | 1)}) { ${JUMP} ${leave(at)} }` : `${JUMP} ${leave(at)}`
const after = at => at.back ? { goes: at.back, returned: true } : { ends: true }

// Negative and zero flags from the result in w
const NZ = 'c.n = w >>> 31; c.z = w === 0 ? 1 : 0;'

// a + b + carry as the core's add(): a and b are expressions that give whole numbers from 0 to 2^32 - 1
function add(a, b, carry, set, to) {
  if (!set) return to ? `${to} = ${a} + ${b} + ${carry};` : ''
  return `x = ${a}; y = ${b}; u = x + y + ${carry}; w = u >>> 0; c.n = w >>> 31; c.z = w === 0 ? 1 : 0; c.c = u > 4294967295 ? 1 : 0; ` +
    `c.v = (~(x ^ y) & (x ^ w)) >>> 31;${to ? ` ${to} = w;` : ''}`
}

// The inverse of an operand, for subtracting by adding
const not = b => typeof b === 'number' ? u32(~b) : `((~${b}) >>> 0)`

// A shift by a fixed amount as the core's shiftBy(): leaves the result in w and, if asked, the bit shifted out last in k
function shift(value, type, by, carry) {
  const start = `x = ${value}; `, out = text => carry ? ` k = ${text};` : ''
  if (by === 0) {
    if (type === 0) return start + 'w = x;' + out('c.c')
    if (type === 3) return start + 'w = (c.c << 31 | x >>> 1) >>> 0;' + out('x & 1')
    return start + (type === 1 ? 'w = 0;' : 'w = (x >> 31) >>> 0;') + out('x >>> 31')
  }
  switch (type) {
    case 0: return start + `w = (x << ${by}) >>> 0;` + out(`x >>> ${32 - by} & 1`)
    case 1: return start + `w = x >>> ${by};` + out(`x >>> ${by - 1} & 1`)
    case 2: return start + `w = (x >> ${by}) >>> 0;` + out(`x >> ${by - 1} & 1`)
    default: return start + `w = (x >>> ${by} | x << ${32 - by}) >>> 0;` + out('w >>> 31')
  }
}

// How to read `size` bytes at offset o of a memory, and how the core reads them at address a
const got = (size, signed) => size === 4 ? 'getUint32(o, true)' : size === 2 ? (signed ? 'getInt16(o, true)' : 'getUint16(o, true)') : signed ? 'getInt8(o)' : 'getUint8(o)'
const asked = (size, signed) => size === 4 ? 'c.read32(a)' : size === 2 ? (signed ? 'c.read16(a) << 16 >> 16' : 'c.read16(a)') : signed ? 'c.read8(a) << 24 >> 24' : 'c.read8(a)'

// Load from an address: RAM straight from its memory, anything else through the core; if that was not flash, leave.
// give(value) is the statement that uses what was read; `then` follows it on every path
function load(at, size, signed, address, give, then = '') {
  return `a = (${address}) >>> 0; ${aligned(at, size)}o = (a - ${RAM}) >>> 0; if (o < ${RAM_SIZE - size + 1}${at.glass ? ` && g[o >>> ${FENCE}] === 0` : ''}) { ${give('ram.' + got(size, signed))} ${then} } ` +
    `else { ${careful(at)} ${give(asked(size, signed))} ${then} if ((a - ${FLASH}) >>> 0 >= ${FLASH_SIZE - size + 1}) { ${leave(at)} } }`
}

// Store to an address: RAM straight into its memory, anything else through the core, and then leave. On a core with a
// fence (core.js), a store into a fenced piece of RAM goes through the core too, which tells the fence's owner first
function store(at, size, address, value) {
  const put = size === 4 ? `setUint32(o, ${value}, true)` : size === 2 ? `setUint16(o, ${value}, true)` : `setUint8(o, ${value})`
  return `a = (${address}) >>> 0; ${aligned(at, size)}o = (a - ${RAM}) >>> 0; if (o < ${RAM_SIZE - size + 1}${at.fenced ? ` && f[o >>> ${FENCE}] === 0` : ''}) ram.${put}; ` +
    `else { ${careful(at)} c.write${size * 8}(a, ${value}); ${leave(at)} }`
}

// Load words from the address in a, one after the other, into these registers; with `jump` the word after them is jumped
// to. `then` (which may use a) runs after the loads and before the jump. Outside RAM the words come through the core,
// and the function leaves unless all of them were in flash
function loadWords(at, registers, jump, then = '') {
  const total = registers.length + (jump ? 1 : 0), plus = j => j ? ` + ${4 * j}` : ''
  const fast = registers.map((n, j) => `r[${n}] = ram.getUint32(o${plus(j)}, true);`).join(' ') + (jump ? ` x = ram.getUint32(o${plus(registers.length)}, true);` : '')
  const slow = registers.map((n, j) => `r[${n}] = c.read32(a${plus(j)});`).join(' ') + (jump ? ` x = c.read32(a${plus(registers.length)});` : '')
  const open = at.glass ? ` && g[o >>> ${FENCE}] === 0 && g[(o + ${4 * total - 1}) >>> ${FENCE}] === 0` : ''
  return `${aligned(at, 4)}o = (a - ${RAM}) >>> 0; if (o < ${RAM_SIZE - 4 * total + 1}${open}) { ${fast} ${then} ${jump ? jumped(at) : ''} } ` +
    `else { ${careful(at)} ${slow} ${then} ` + (jump ? `${JUMP} ${leave(at)} }` : `if ((a - ${FLASH}) >>> 0 >= ${FLASH_SIZE - 4 * total + 1}) { ${leave(at)} } }`)
}

// Store these registers as words from the address in a on. `then` (which may use a) runs after the stores
function storeWords(at, registers, then = '') {
  const plus = j => j ? ` + ${4 * j}` : ''
  // At most 16 words, 64 bytes: they lie in one piece of the fence or in two neighbours
  const open = at.fenced ? ` && f[o >>> ${FENCE}] === 0 && f[(o + ${4 * registers.length - 1}) >>> ${FENCE}] === 0` : ''
  return `${aligned(at, 4)}o = (a - ${RAM}) >>> 0; if (o < ${RAM_SIZE - 4 * registers.length + 1}${open}) { ${registers.map((n, j) => `ram.setUint32(o${plus(j)}, r[${n}], true);`).join(' ')} ${then} } ` +
    `else { ${careful(at)} ${registers.map((n, j) => `c.write32(a${plus(j)}, r[${n}]);`).join(' ')} ${then} ${leave(at)} }`
}

// The registers named by the low `count` bits of a list
function listed(bits, count) { const found = []; for (let i = 0; i < count; i++) if (bits >> i & 1) found.push(i); return found }

// The data-processing instructions of the 32-bit set, as the core's process(): a is an expression or a number, b is in w
// (or is the number b). The carry of a logic instruction is the expression `carry`, or null to leave the flag alone
function process(op, set, a, b, carry, to) {
  const result = to === null ? '' : ` ${to} = w;`
  if (op < 8) {
    const second = typeof b === 'number' ? b : 'w', inverse = typeof b === 'number' ? ~b : '~w'
    const text = [`${a} & ${second}`, `${a} & ${inverse}`, `${a} | ${second}`, `${a} | ${inverse}`, `${a} ^ ${second}`][op]
    if (!text) return null
    return `w = ${text};` + (set ? ` ${NZ}` + (carry === null ? '' : ` c.c = ${carry};`) : '') + result
  }
  const second = typeof b === 'number' ? u32(b) : 'w'
  switch (op) {
    case 8: return add(a, second, 0, set, 'w') + result
    case 10: return add(a, second, 'c.c', set, 'w') + result
    case 11: return add(a, not(second), 'c.c', set, 'w') + result
    case 13: return add(a, not(second), 1, set, 'w') + result
    case 14: return add(second, not(a), 1, set, 'w') + result
  }
  return null
}

// One 16-bit instruction. at: pc, next (the address after it), k (its number in the function), it (the state of the
// conditional group after it), set (it sets the flags: it is outside a group), flash, used. Returns { text } with the
// statements, and ends: true if nothing follows it; or null for an instruction that is left to step()
export function short(at, hw) {
  const { pc, set } = at, low = hw & 7, mid = hw >> 3 & 7, high = hw >> 8 & 7, byte = hw & 0xFF, five = hw >> 6 & 31
  switch (hw >> 11) {
    case 0: case 1: case 2:
      return { text: shift(`r[${mid}]`, hw >> 11, five, set) + ` r[${low}] = w;` + (set ? ` ${NZ} c.c = k;` : '') }
    case 3: {
      const b = hw & 0x400 ? hw >> 6 & 7 : `r[${hw >> 6 & 7}]`
      return { text: hw & 0x200 ? add(`r[${mid}]`, not(b), 1, set, `r[${low}]`) : add(`r[${mid}]`, b, 0, set, `r[${low}]`) }
    }
    case 4: return { text: `r[${high}] = ${byte};` + (set ? ` c.n = 0; c.z = ${byte === 0 ? 1 : 0};` : '') }
    case 5: return { text: add(`r[${high}]`, not(byte), 1, true, null) }
    case 6: return { text: add(`r[${high}]`, byte, 0, set, `r[${high}]`) }
    case 7: return { text: add(`r[${high}]`, not(byte), 1, set, `r[${high}]`) }
    case 8: return hw & 0x400 ? high16(at, hw) : alu16(at, hw)
    case 9: {                                         // load a constant stored after the code
      const address = ((pc + 4) & ~3) + (byte << 2), o = address - FLASH
      if (o < 0 || o > FLASH_SIZE - 4) return null
      at.used.push(address)
      return { text: `r[${high}] = ${at.flash.getUint32(o, true)};` }
    }
    case 10: case 11: {                               // load or store with a register as the offset
      const address = `r[${mid}] + r[${hw >> 6 & 7}]`, to = v => `r[${low}] = ${v};`
      switch (hw >> 9 & 7) {
        case 0: return { text: store(at, 4, address, `r[${low}]`) }
        case 1: return { text: store(at, 2, address, `r[${low}]`) }
        case 2: return { text: store(at, 1, address, `r[${low}]`) }
        case 3: return { text: load(at, 1, true, address, to) }
        case 4: return { text: load(at, 4, false, address, to) }
        case 5: return { text: load(at, 2, false, address, to) }
        case 6: return { text: load(at, 1, false, address, to) }
        default: return { text: load(at, 2, true, address, to) }
      }
    }
    case 12: return { text: store(at, 4, `r[${mid}] + ${five * 4}`, `r[${low}]`) }
    case 13: return { text: load(at, 4, false, `r[${mid}] + ${five * 4}`, v => `r[${low}] = ${v};`) }
    case 14: return { text: store(at, 1, `r[${mid}] + ${five}`, `r[${low}]`) }
    case 15: return { text: load(at, 1, false, `r[${mid}] + ${five}`, v => `r[${low}] = ${v};`) }
    case 16: return { text: store(at, 2, `r[${mid}] + ${five * 2}`, `r[${low}]`) }
    case 17: return { text: load(at, 2, false, `r[${mid}] + ${five * 2}`, v => `r[${low}] = ${v};`) }
    case 18: return { text: store(at, 4, `r[13] + ${byte * 4}`, `r[${high}]`) }
    case 19: return { text: load(at, 4, false, `r[13] + ${byte * 4}`, v => `r[${high}] = ${v};`) }
    case 20: return { text: `r[${high}] = ${u32(((pc + 4) & ~3) + byte * 4)};` }
    case 21: return { text: `r[${high}] = r[13] + ${byte * 4};` }
    case 22: case 23: return misc16(at, hw)
    case 24: {                                        // store several registers
      const registers = listed(hw, 8)
      if (!registers.length) return null
      return { text: `a = r[${high}]; ` + storeWords(at, registers, `r[${high}] = a + ${4 * registers.length};`) }
    }
    case 25: {                                        // load several registers
      const registers = listed(hw, 8)
      if (!registers.length) return null
      return { text: `a = r[${high}]; ` + loadWords(at, registers, false, hw >> high & 1 ? '' : `r[${high}] = a + ${4 * registers.length};`) }
    }
    case 26: case 27: {                               // conditional branch
      const cond = hw >> 8 & 15
      if (cond >= 14) return null                     // the supervisor call is left to step()
      return { text: `if (${CONDITIONS[cond]}) { r[15] = ${u32(pc + 4 + ((hw << 24 >> 24) << 1))}; ${leave(at)} }` }
    }
    case 28: return at.it ? null : branch(at, u32(pc + 4 + ((hw << 21 >> 21) << 1)), 0)
  }
  return null
}

// A branch to a fixed address, or with `link` a call that leaves this return address in the link register. Outside a
// conditional group the function goes on at the target
function branch(at, target, link) {
  const text = link ? `r[14] = ${u32(link | 1)}; ` : ''
  if (at.direct) return link ? { text, goes: target, calls: link } : { text, goes: target }
  return { text: `${text}r[15] = ${target}; ${leave(at)}`, ends: true }
}

// The sixteen register-to-register operations of the short set
function alu16(at, hw) {
  const { set } = at, d = `r[${hw & 7}]`, b = `r[${hw >> 3 & 7}]`, logic = text => ({ text: `w = ${text}; ${d} = w;` + (set ? ` ${NZ}` : '') })
  const shifted = type => ({ text: `w = c.shift(${d}, ${type}, ${b} & 255); ${d} = w;` + (set ? ` ${NZ} c.c = c.carry;` : '') })
  switch (hw >> 6 & 15) {
    case 2: return shifted(0)
    case 3: return shifted(1)
    case 4: return shifted(2)
    case 7: return shifted(3)
    case 0: return logic(`${d} & ${b}`)
    case 1: return logic(`${d} ^ ${b}`)
    case 5: return { text: add(d, b, 'c.c', set, d) }
    case 6: return { text: add(d, not(b), 'c.c', set, d) }
    case 8: return { text: `w = ${d} & ${b}; ${NZ}` }
    case 9: return { text: add(not(b), 0, 1, set, d) }
    case 10: return { text: add(d, not(b), 1, true, null) }
    case 11: return { text: add(d, b, 0, true, null) }
    case 12: return logic(`${d} | ${b}`)
    case 13: return logic(`Math.imul(${d}, ${b}) >>> 0`)
    case 14: return logic(`${d} & ~${b}`)
    case 15: return logic(`~${b} >>> 0`)
  }
  return null
}

// Add, compare and move with any of the sixteen registers; jump to a register
function high16(at, hw) {
  const { pc } = at, m = hw >> 3 & 15, d = hw & 7 | hw >> 4 & 8, b = m === 15 ? u32(pc + 4) : `r[${m}]`
  const op = hw >> 8 & 3
  if (op === 3) {
    if (at.it) return null
    if (hw & 0x80) return { text: `x = ${b}; r[14] = ${u32((pc + 2) | 1)}; ${JUMP} ${leave(at)}`, ends: true }
    return { text: `x = ${b}; ${jumped(at)}`, ...after(at) }
  }
  if (d === 15) return null
  if (op === 0) return { text: `r[${d}] = r[${d}] + ${b};` }
  if (op === 1) return { text: add(`r[${d}]`, not(b), 1, true, null) }
  return { text: `r[${d}] = ${b};` }
}

// The rest of the short set: stack, extend, compare-and-branch, byte swap. Interrupt masks are left to step()
function misc16(at, hw) {
  const { pc } = at, low = hw & 7, mid = hw >> 3 & 7
  switch (hw >> 8 & 15) {
    case 0: return { text: `r[13] = r[13] ${hw & 0x80 ? '-' : '+'} ${(hw & 0x7F) * 4};` }
    case 1: case 3: case 9: case 11:
      return { text: `if (r[${low}] ${hw & 0x800 ? '!==' : '==='} 0) { r[15] = ${u32(pc + 4 + ((hw >> 3 & 0x40) | (hw >> 2 & 0x3E)))}; ${leave(at)} }` }
    case 2:
      return { text: `r[${low}] = r[${mid}] ${['<< 16 >> 16', '<< 24 >> 24', '& 65535', '& 255'][hw >> 6 & 3]};` }
    case 4: case 5: {                                 // push
      const registers = listed(hw, 8)
      if (hw & 0x100) registers.push(14)
      if (!registers.length) return null
      return { text: `a = (r[13] - ${4 * registers.length}) >>> 0; r[13] = a; ` + storeWords(at, registers) }
    }
    case 10: {
      const m = `r[${mid}]`
      switch (hw >> 6 & 3) {
        case 0: return { text: `x = ${m}; r[${low}] = x << 24 | (x & 0xFF00) << 8 | x >>> 8 & 0xFF00 | x >>> 24;` }
        case 1: return { text: `x = ${m}; r[${low}] = (x & 0xFF00FF) << 8 | x >>> 8 & 0xFF00FF;` }
        case 3: return { text: `x = ${m}; r[${low}] = ((x & 0xFF) << 8 | x >>> 8 & 0xFF) << 16 >> 16;` }
      }
      return null
    }
    case 12: case 13: {                               // pop
      const registers = listed(hw, 8), jump = !!(hw & 0x100)
      if (!registers.length && !jump) return null
      if (jump && at.it) return null
      return { text: 'a = r[13]; ' + loadWords(at, registers, jump, `r[13] = a + ${4 * (registers.length + (jump ? 1 : 0))};`), ...(jump ? after(at) : {}) }
    }
    case 6:                                           // interrupt masks
      if ((hw & 0xFFE8) !== 0xB660 || !at.set) return null
      return { text: `${hw & 2 ? `c.primask = ${hw >> 4 & 1}; ` : ''}${hw & 1 ? `c.faultmask = ${hw >> 4 & 1}; ` : ''}${masks(at)}` }
    case 15: return hw & 15 || hw === 0xBF30 ? null : { text: '' }     // a hint, such as "nothing"; "wait for interrupt" is left to step()
  }
  return null
}

// The twelve-bit "modified immediate" as the core's expand(): [value, carry out or -1 if the carry flag stays]
function expand(imm12) {
  const b = imm12 & 0xFF
  if (imm12 >> 10 === 0) return [[b, (b << 16 | b) >>> 0, (b << 24 | b << 8) >>> 0, (b << 24 | b << 16 | b << 8 | b) >>> 0][imm12 >> 8], -1]
  const value = 0x80 | (imm12 & 0x7F), by = imm12 >> 7, res = (value >>> by | value << (32 - by)) >>> 0
  return [res, res >>> 31]
}

// One 32-bit instruction: as short()
export function wide(at, hw1, hw2) {
  const { pc } = at, n = hw1 & 15, d = hw2 >> 8 & 15, m = hw2 & 15, rn = n === 15 ? u32(pc + 4) : `r[${n}]`

  if ((hw1 & 0xFE40) === 0xE800) {                    // load or store several registers
    const down = (hw1 >> 7 & 3) === 2, registers = listed(hw2, 15), jump = !!(hw2 & 0x8000), count = registers.length + (jump ? 1 : 0)
    if ((!down && (hw1 >> 7 & 3) !== 1) || n === 15 || !registers.length) return null
    const start = down ? `a = (r[${n}] - ${4 * count}) >>> 0; ` : `a = r[${n}]; `, moved = down ? 'a' : `a + ${4 * count}`
    if (hw1 & 0x10) {
      if (jump && at.it) return null
      return { text: start + loadWords(at, registers, jump, hw1 & 0x20 && !(hw2 >> n & 1) ? `r[${n}] = ${moved};` : ''), ...(jump ? after(at) : {}) }
    }
    if (jump) return null
    return { text: start + storeWords(at, registers, hw1 & 0x20 ? `r[${n}] = ${moved};` : '') }
  }

  if ((hw1 & 0xFE40) === 0xE840) {                    // two registers at once, table branch. Exclusive access is left to step()
    const t = hw2 >> 12, loading = hw1 & 0x10
    if (!(hw1 & 0x120)) {
      const kind = hw2 >> 4 & 15
      if (!(hw1 & 0x80) || !loading || kind > 1 || m === 15 || at.it) return null
      const text = kind === 0 ? load(at, 1, false, `${rn} + r[${m}]`, v => `r[15] = ${u32(pc + 4)} + 2 * ${v};`)
        : load(at, 2, false, `${rn} + r[${m}] * 2`, v => `r[15] = ${u32(pc + 4)} + 2 * ${v};`)
      return { text: `${text} ${leave(at)}`, ends: true }
    }
    if (t === 15 || d === 15 || (n === 15 && hw1 & 0x20)) return null
    const base = n === 15 ? u32((pc + 4) & ~3) : `r[${n}]`
    const start = `y = (${base} ${hw1 & 0x80 ? '+' : '-'} ${(hw2 & 0xFF) * 4}) >>> 0; a = ${hw1 & 0x100 ? 'y' : base}; `
    const then = hw1 & 0x20 ? `r[${n}] = y;` : ''
    return { text: start + (loading ? loadWords(at, [t, d], false, then) : storeWords(at, [t, d], then)) }
  }

  if ((hw1 & 0xFE00) === 0xEA00) {                    // data processing with a shifted register
    const op = hw1 >> 5 & 15, set = hw1 >> 4 & 1, compare = d === 15 && set && (op === 0 || op === 4 || op === 8 || op === 13)
    if (m === 15 || (d === 15 && !compare)) return null
    const a = n === 15 && (op === 2 || op === 3) ? 0 : rn
    const rest = process(op, set, a, 'w', 'k', compare ? null : `r[${d}]`)
    if (rest === null) return null
    return { text: shift(`r[${m}]`, hw2 >> 4 & 3, (hw2 >> 12 & 7) << 2 | hw2 >> 6 & 3, set && op < 8) + ' ' + rest }
  }

  if ((hw1 & 0xF800) === 0xF000) {
    if (!(hw2 & 0x8000)) {
      const imm12 = (hw1 >> 10 & 1) << 11 | (hw2 >> 12 & 7) << 8 | hw2 & 0xFF
      if (!(hw1 & 0x200)) {                           // data processing with a constant
        const op = hw1 >> 5 & 15, set = hw1 >> 4 & 1, [b, carry] = expand(imm12)
        const compare = d === 15 && set && (op === 0 || op === 4 || op === 8 || op === 13)
        if (d === 15 && !compare) return null
        const a = n === 15 && (op === 2 || op === 3) ? 0 : rn
        const text = process(op, set, a, b, carry < 0 ? null : carry, compare ? null : `r[${d}]`)
        return text === null ? null : { text }
      }
      if (d === 15) return null
      const lsb = (hw2 >> 12 & 7) << 2 | hw2 >> 6 & 3, width = (hw2 & 31) + 1, base = n === 15 ? u32((pc + 4) & ~3) : rn
      switch (hw1 >> 4 & 31) {
        case 0: return { text: `r[${d}] = ${base} + ${imm12};` }
        case 10: return { text: `r[${d}] = ${base} - ${imm12};` }
        case 4: return { text: `r[${d}] = ${n << 12 | imm12};` }
        case 12: return { text: `r[${d}] = r[${d}] & 65535 | ${(n << 12 | imm12) << 16};` }
        case 20: return { text: `r[${d}] = ${rn} << ${32 - lsb - width} >> ${32 - width};` }
        case 28: return { text: width === 32 ? `r[${d}] = ${rn} >>> ${lsb};` : `r[${d}] = ${rn} >>> ${lsb} & ${2 ** width - 1};` }
        case 22: {                                    // insert or clear a field of bits
          const size = width - lsb
          if (size < 1) return null
          const mask = size === 32 ? 0xFFFFFFFF : ((2 ** size - 1) << lsb) >>> 0
          return { text: `r[${d}] = r[${d}] & ${~mask} | ${n === 15 ? 0 : `(${rn} << ${lsb} & ${mask | 0})`};` }
        }
      }
      return null                                     // saturating is left to step()
    }
    const s = hw1 >> 10 & 1, j1 = hw2 >> 13 & 1, j2 = hw2 >> 11 & 1
    if (hw2 & 0x1000) {                               // branch, or call with the return address in the link register
      if (at.it) return null
      const offset = (s ? -1 << 24 : 0) | (j1 ^ s ^ 1) << 23 | (j2 ^ s ^ 1) << 22 | (hw1 & 0x3FF) << 12 | (hw2 & 0x7FF) << 1
      return branch(at, u32(pc + 4 + offset), hw2 & 0x4000 ? pc + 4 : 0)
    }
    const cond = hw1 >> 6 & 15
    if (hw2 & 0x4000) return null
    if (cond >= 14) return special(at, hw1, hw2)
    const target = pc + 4 + ((s ? -1 << 20 : 0) | j2 << 19 | j1 << 18 | (hw1 & 0x3F) << 12 | (hw2 & 0x7FF) << 1)
    return { text: `if (${CONDITIONS[cond]}) { r[15] = ${u32(target)}; ${leave(at)} }` }
  }

  if ((hw1 & 0xFE00) === 0xF800) return single(at, hw1, hw2)

  if ((hw1 & 0xFF80) === 0xFA00) {
    if (d === 15 || m === 15) return null
    if (!(hw2 & 0xF0)) return { text: `w = c.shift(${rn}, ${hw1 >> 5 & 3}, r[${m}] & 255); r[${d}] = w;` + (hw1 & 0x10 ? ` ${NZ} c.c = c.carry;` : '') }
    if (!(hw2 & 0x80)) return null
    const by = (hw2 >> 4 & 3) * 8, kind = ['<< 16 >> 16', '& 65535', null, null, '<< 24 >> 24', '& 255'][hw1 >> 4 & 7]
    if (!kind) return null
    return { text: `x = ${by ? `r[${m}] >>> ${by} | r[${m}] << ${32 - by}` : `r[${m}]`}; r[${d}] = ${n === 15 ? '' : `${rn} + `}(x ${kind});` }
  }

  if ((hw1 & 0xFFC0) === 0xFA80 && (hw2 & 0xC0) === 0x80) {      // count leading zeros. The byte swaps are left to step()
    if (((hw1 >> 4 & 3) << 2 | hw2 >> 4 & 3) !== 12 || d === 15 || m === 15) return null
    return { text: `r[${d}] = Math.clz32(r[${m}]);` }
  }

  if ((hw1 & 0xFFF0) === 0xFB00) {                    // multiply, with add or subtract
    const a = hw2 >> 12
    if (n === 15 || m === 15 || d === 15) return null
    if ((hw2 & 0xF0) === 0) return { text: `r[${d}] = ${a === 15 ? '' : `r[${a}] + `}Math.imul(r[${n}], r[${m}]);` }
    if ((hw2 & 0xF0) === 0x10 && a !== 15) return { text: `r[${d}] = r[${a}] - Math.imul(r[${n}], r[${m}]);` }
    return null
  }

  if ((hw1 & 0xFF80) === 0xFB80 && !(hw2 & 0xF0) && !(hw1 & 0x10)) {       // long multiply
    const low = hw2 >> 12
    if (n === 15 || m === 15 || d === 15 || low === 15) return null
    return { text: `x = r[${n}]; y = r[${m}]; w = c.multiply(x, y); u = c.high;` +
      (hw1 & 0x20 ? '' : ' u = (u - (x >>> 31 ? y : 0) - (y >>> 31 ? x : 0)) >>> 0;') +
      (hw1 & 0x40 ? ` k = w + r[${low}]; w = k >>> 0; u = (u + r[${d}] + (k > 4294967295 ? 1 : 0)) >>> 0;` : '') + ` r[${low}] = w; r[${d}] = u;` }
  }

  if ((hw1 & 0xFF80) === 0xFB80 && (hw2 & 0xF0) === 0xF0) {      // divide
    if (n === 15 || m === 15 || d === 15) return null
    if ((hw1 >> 4 & 7) === 1) return { text: `y = r[${m}]; r[${d}] = y === 0 ? 0 : (r[${n}] | 0) / (y | 0);` }
    if ((hw1 >> 4 & 7) === 3) return { text: `y = r[${m}]; r[${d}] = y === 0 ? 0 : r[${n}] / y;` }
  }
  return null
}

// Reading and writing the interrupt masks. The other special registers are left to step()
function special(at, hw1, hw2) {
  const which = hw2 & 0xFF
  if (hw1 === 0xF3EF) {
    const d = hw2 >> 8 & 15
    if (d === 15 || which < 16 || which > 19) return null
    return { text: `r[${d}] = c.${['primask', 'basepri', 'basepri', 'faultmask'][which - 16]};` }
  }
  if ((hw1 & 0xFFF0) !== 0xF380 || at.it || (hw1 & 15) === 15) return null
  const x = `r[${hw1 & 15}]`, end = ' ' + masks(at)
  switch (which) {
    case 16: return { text: `c.primask = ${x} & 1;` + end }
    case 17: return { text: `c.basepri = ${x} & 255;` + end }
    case 18: return { text: `x = ${x} & 255; if (x !== 0 && (x < c.basepri || c.basepri === 0)) c.basepri = x;` + end }
    case 19: return { text: `c.faultmask = ${x} & 1;` + end }
  }
  return null
}

// Load or store one byte, halfword or word, in the 32-bit forms
function single(at, hw1, hw2) {
  const { pc } = at, n = hw1 & 15, t = hw2 >> 12, size = hw1 >> 5 & 3, loading = hw1 & 0x10, bytes = [1, 2, 4][size]
  if (size === 3 || t === 15 || (!loading && (hw1 & 0x100 || n === 15))) return null
  let start = '', address, value = `r[${t}]`
  if (n === 15) {
    const literal = ((pc + 4) & ~3) + (hw1 & 0x80 ? hw2 & 0xFFF : -(hw2 & 0xFFF)), o = literal - FLASH
    if (size === 2 && o >= 0 && o <= FLASH_SIZE - 4) { at.used.push(literal); return { text: `r[${t}] = ${at.flash.getUint32(o, true)};` } }
    address = String(u32(literal))
  } else if (hw1 & 0x80) address = `r[${n}] + ${hw2 & 0xFFF}`
  else if (hw2 & 0x800) {                             // the stored value and the address are taken before the base register moves
    start = `u = r[${t}]; y = (r[${n}] ${hw2 & 0x200 ? '+' : '-'} ${hw2 & 0xFF}) >>> 0; a = ${hw2 & 0x400 ? 'y' : `r[${n}]`};${hw2 & 0x100 ? ` r[${n}] = y;` : ''} `
    address = 'a'; value = 'u'
  } else if (!(hw2 & 0xFC0) && (hw2 & 15) !== 15) address = `r[${n}] + (r[${hw2 & 15}] << ${hw2 >> 4 & 3})`
  else return null
  if (!loading) return { text: start + store(at, bytes, address, value) }
  return { text: start + load(at, bytes, size < 2 && !!(hw1 & 0x100), address, v => `r[${t}] = ${v};`) }
}

// The idle loop of KingSong's controller programs: what the processor does when no task has work, half of all its
// instructions. Is this the first of these 13 instructions, in just this order?
//        bl A         A: mrs r0,primask / cpsid i / bx lr
//        ldr c,[b,#n] / adds c,#1 / str c,[b,#n]
//        bl B         B: msr primask,r0 / bx lr
//        bl C         C: bx lr
//        b the start
// One time round it adds 1 to a word in RAM and does nothing else that lasts: r0 is the interrupt mask, which is put
// back; c is the word, and the flags follow from adding 1 to it; the link register is the address after the last call.
// None of these depends on the round before. So many rounds in a row are one round and a bigger number, as long as nothing
// comes in between; and between two clock events nothing can, because no instruction here uses a register of the chip.
// Returns the registers, the offset and what else rounds() needs, or null
export const ROUND = 13                              // instructions in one time round
export function idle(flash, start) {
  const at = address => { const o = address - FLASH; return o >= 0 && o <= FLASH_SIZE - 2 ? flash.getUint16(o, true) : 0 }
  // Where the call at this address goes, or 0 if it is none
  const call = pc => {
    const hw1 = at(pc), hw2 = at(pc + 2)
    if ((hw1 & 0xF800) !== 0xF000 || (hw2 & 0xD000) !== 0xD000) return 0
    const s = hw1 >> 10 & 1, j1 = hw2 >> 13 & 1, j2 = hw2 >> 11 & 1
    return pc + 4 + ((s ? -1 << 24 : 0) | (j1 ^ s ^ 1) << 23 | (j2 ^ s ^ 1) << 22 | (hw1 & 0x3FF) << 12 | (hw2 & 0x7FF) << 1)
  }
  const load = at(start + 4), add = at(start + 6), store = at(start + 8), count = load & 7, base = load >> 3 & 7, back = at(start + 18)
  if ((load & 0xF800) !== 0x6800 || add !== (0x1C40 | count << 3 | count) || store !== (load & 0x7FF | 0x6000)) return null
  if (count === 0 || base === 0 || count === base || (back & 0xF800) !== 0xE000 || start + 22 + ((back << 21 >> 21) << 1) !== start) return null
  const off = call(start), on = call(start + 10), hook = call(start + 14)
  if (!off || !on || !hook) return null
  if (at(off) !== 0xF3EF || at(off + 2) !== 0x8010 || at(off + 4) !== 0xB672 || at(off + 6) !== 0x4770) return null
  if (at(on) !== 0xF380 || at(on + 2) !== 0x8810 || at(on + 4) !== 0x4770 || at(hook) !== 0x4770) return null
  return { count, base, offset: (load >> 6 & 31) * 4, link: u32(start + 18 | 1), used: [start, start + 4, start + 8, start + 12, start + 16, off, off + 4, on, on + 4, hook] }
}

// The text that takes as many rounds of the idle loop in one go as the limit allows, at the start of the loop's function.
// The core's masked() says whether anything waits or the clock's next event has changed: then the loop runs as it is
function rounds(found, start, fenced, glass) {
  const { count, base, offset, link } = found
  const clear = (fenced ? ` && f[o >>> ${FENCE}] === 0` : '') + (glass ? ` && g[o >>> ${FENCE}] === 0` : '')
  return `if (limit >= ${2 * ROUND} && c.masked !== null && !c.masked()) {
o = r[${base}] + ${offset - RAM}; if (o >= 0 && o < ${RAM_SIZE - 3} && (o & 3) === 0${clear}) {
k = limit / ${ROUND} | 0; x = (ram.getUint32(o, true) + k - 1) >>> 0; ${add('x', 1, 0, true, `r[${count}]`)}
ram.setUint32(o, w, true); r[0] = c.primask; r[14] = ${link}; r[15] = ${start}; k *= ${ROUND}; c.steps = s + k; return k; } }
`
}

// Translate the instructions from `start` on. flash: the core's flash, a DataView. Returns null if the first one is not
// known, or { source, fits, used }: the text of the function's body, the limit it needs at least, and the addresses in
// flash that it was made from (each stands for itself and the three bytes after it). longest: the most instructions to
// take, for tests that want a function of one instruction. fenced, glass: the core has a fence for writes, for reads. skips: take
// the idle loop in one go: the controller, and the display unless it is kept to the old way to compare (displaychip.js)
export function translate(flash, start, longest = LONGEST, small = false, fenced = false, skips = !fenced, glass = false) {
  const used = [], pieces = [], returns = []
  let pc = start, it = 0, count = 0, body = '', ended = false, since = 0
  const waits = small || !skips || longest < LONGEST ? null : idle(flash, start)
  // Close the piece of the function that ends here, at the instruction about to be translated
  const cut = () => { pieces.push({ body, pc, k: count }); body = ''; since = 0 }
  while (count < longest && !ended) {
    const o = pc - FLASH
    if (o < 0 || o > FLASH_SIZE - 4) break
    const hw = flash.getUint16(o, true), long = hw >= 0xE800, next = pc + (long ? 4 : 2), grouped = it !== 0
    if (small && !known(hw, long ? flash.getUint16(o + 2, true) : 0)) break
    if (since >= PIECE && !grouped) cut()
    if (!long && (hw & 0xFF0F) !== 0xBF00 && (hw & 0xFF00) === 0xBF00) {             // the start of a conditional group
      if (grouped) break
      used.push(pc); it = hw & 0xFF; count++; since++; pc = next
      continue
    }
    let cond = 15, then = 0
    if (grouped) { cond = it >> 4; then = it & 7 ? it & 0xE0 | it << 1 & 0x1F : 0 }
    const direct = cond >= 14                         // not conditional: the function can go on wherever this instruction goes
    const at = { pc, next, k: count + 1, it: then, set: !grouped, flash, used, direct, small, fenced, glass, back: direct && returns.length ? returns.at(-1) : 0 }
    const one = long ? wide(at, hw, flash.getUint16(o + 2, true)) : short(at, hw)
    if (one === null) break
    used.push(pc); it = then; count++; since++; pc = next
    if (!direct) { body += `if (${CONDITIONS[cond]}) { ${one.text} }\n`; continue }
    body += one.text + '\n'; ended = !!one.ends
    if (one.calls) returns.push(one.calls)
    if (one.returned) returns.pop()
    if (one.goes !== undefined) {
      pc = one.goes
      if (longest === LONGEST && !small && skips && !grouped && idle(flash, pc)) break       // the loop has a function of its own, which is quicker
    }
  }
  if (count === 0) return null
  if (!ended) body += `r[15] = ${pc}; c.steps = s + ${count};${it ? ` c.it = ${it};` : ''} return ${count};\n`
  // Each piece but the first starts by looking whether the limit lets it run to its end
  let source = '', fits = count
  for (let j = pieces.length - 1; j >= 0; j--) {
    const piece = pieces[j], end = j + 1 < pieces.length ? pieces[j + 1].k : count
    source = `${piece.body}if (limit < ${end}) { r[15] = ${piece.pc}; c.steps = s + ${piece.k}; return ${piece.k}; }\n` + source
    fits = piece.k
  }
  if (waits) used.push(...waits.used)
  return { source: `'use strict'; const s = c.steps${fenced ? ', f = c.fence' : ''}${glass ? ', g = c.glass' : ''}; let a = 0, o = 0, x = 0, y = 0, u = 0, w = 0, k = 0;\n${waits ? rounds(waits, start, fenced, glass) : ''}${source}${body}`, fits, used }
}
