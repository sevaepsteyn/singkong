// Speed: turns a whole region of the program, with its loops and the small functions it calls, into the text of one
// JavaScript function. translate.js makes a function of one straight run of instructions, at most 32, that ends at every
// branch taken and at every use of a register of the chip; this goes round loops inside the function, and keeps the
// processor's registers and flags in local variables while it does, which the browser's compiler handles far better.
// The display's chip uses it (displaychip.js): its program spends its time in a few loops. What an instruction does is
// still said in one place for both: the statements come from translate.js, and core.js stays the description that both must
// follow to the letter. test/region.test.js runs KingSong's programs both ways and compares.
//
// The region is every instruction that can be reached from `start` by branches and calls to a fixed address, nearest first,
// up to MOST. It is cut into pieces of at most PIECE instructions. A piece starts by looking whether it still fits in the
// limit, and every piece is a place where the function can be entered: by core.run(), by a branch, or by a return.
// The function has the same arguments and the same answer as translate.js's, and leaves everything as step() would have:
// the count of instructions, registers, flags, the next address, the state of a conditional group.
// It goes on after an instruction that used a register of the chip, unless somebody then asks for attention or flash
// has changed under a function (core.remade): that is when core.run() would have stopped or looked again, too.
// It stops in front of what translate.js does not know, of the idle loop, which has a function of its own there, and of the
// loops of strips.js, also when it began with one.

import { short, wide, idle, CONDITIONS } from './translate.js'
import { loop } from './strips.js'

const FLASH = 0x08000000, FLASH_SIZE = 0x80000, RAM = 0x20000000, RAM_SIZE = 0x20000, FENCE = 6
const MOST = 240                                     // instructions in one region
const PIECE = 8                                      // instructions in one piece, a conditional group apart

const u32 = x => x >>> 0
// The registers named by the low `count` bits of a list
const listed = (bits, count) => { const found = []; for (let i = 0; i < count; i++) if (bits >> i & 1) found.push(i); return found }

// Where does the instruction at pc go, if it is one that this file words itself? Returns null for any other, or
//   { kind: 'if', cond, to }        a branch on a condition
//   { kind: 'zero', reg, not, to }  a branch if a register is 0, or is not
//   { kind: 'go', to, link }        a branch, or a call with its return address in `link`
//   { kind: 'jump', reg, link }     a jump to the address in a register
//   { kind: 'pop', reg, list }      registers from the stack (or from where `reg` points) and a jump to the word after them
//   { kind: 'table' }               a table branch
function branch(pc, hw1, hw2) {
  if (hw1 < 0xE800) {
    if (hw1 >> 12 === 13 && (hw1 >> 8 & 15) < 14) return { kind: 'if', cond: hw1 >> 8 & 15, to: u32(pc + 4 + ((hw1 << 24 >> 24) << 1)) }
    if (hw1 >> 11 === 28) return { kind: 'go', to: u32(pc + 4 + ((hw1 << 21 >> 21) << 1)), link: 0 }
    if ((hw1 & 0xF500) === 0xB100) return { kind: 'zero', reg: hw1 & 7, not: (hw1 & 0x800) !== 0, to: u32(pc + 4 + (hw1 >> 3 & 0x40 | hw1 >> 2 & 0x3E)) }
    if ((hw1 & 0xFF00) === 0x4700 && (hw1 >> 3 & 15) !== 15) return { kind: 'jump', reg: hw1 >> 3 & 15, link: hw1 & 0x80 ? pc + 2 : 0 }
    if ((hw1 & 0xFF00) === 0xBD00) return { kind: 'pop', reg: 13, list: listed(hw1, 8) }
    return null
  }
  if ((hw1 & 0xFFF0) === 0xE8B0 && hw2 & 0x8000 && !(hw2 >> (hw1 & 15) & 1) && (hw1 & 15) !== 15) return { kind: 'pop', reg: hw1 & 15, list: listed(hw2, 15) }
  if ((hw1 & 0xFFF0) === 0xE8D0 && (hw2 & 0xE0) === 0) return { kind: 'table' }
  if ((hw1 & 0xF800) !== 0xF000 || !(hw2 & 0x8000)) return null
  const s = hw1 >> 10 & 1, j1 = hw2 >> 13 & 1, j2 = hw2 >> 11 & 1
  if (hw2 & 0x1000) {
    const offset = (s ? -1 << 24 : 0) | (j1 ^ s ^ 1) << 23 | (j2 ^ s ^ 1) << 22 | (hw1 & 0x3FF) << 12 | (hw2 & 0x7FF) << 1
    return { kind: 'go', to: u32(pc + 4 + offset), link: hw2 & 0x4000 ? pc + 4 : 0 }
  }
  const cond = hw1 >> 6 & 15
  if (hw2 & 0x4000 || cond >= 14) return null
  return { kind: 'if', cond, to: u32(pc + 4 + ((s ? -1 << 20 : 0) | j2 << 19 | j1 << 18 | (hw1 & 0x3F) << 12 | (hw2 & 0x7FF) << 1)) }
}

// The words of a region for "the core's count is this at the instruction at work" and "leave here if you must": see translate.js
const WORDS = {
  careful: at => `c.steps = s + done + ${at.k};`,
  leave: at => at.table ? '' : `if (c.attention || c.remade !== e) { ${at.it ? `c.it = ${at.it}; ` : ''}done += ${at.k}; p = ${at.next}; break main; }`,
}

// Translate the region around `start`. flash: the core's flash, a DataView. fenced, glass: the core has a fence for writes, for
// reads. warm(address): has the program come to this
// instruction often enough to take it in? Code that seldom runs makes the function long, and makes the browser's compiler start
// again when it does run. Returns null if the instruction at `start` cannot be translated, or { source, used, entries, inside }: the text of
// the function's body; the addresses in flash it was made from (each stands for itself and the three bytes after it); the
// places where it can be entered, as [address, the limit it needs at least]; and the instructions between those places
export function region(flash, start, { fenced = false, glass = false, most = MOST, warm = null } = {}) {
  const used = []
  const half = pc => flash.getUint16(pc - FLASH, true)
  // What stands at pc: { next, count: instructions, goes: what branch() says, text(k): the statements when `k` instructions of
  // the piece have run after this one }, or null if this file leaves it to others
  const known = new Map()
  const at = (pc, next, k, it, set, note) => ({ pc, next, k, it, set, flash, used: note, direct: false, small: false, fenced, glass, back: 0, region: WORDS })
  const look = pc => {
    const o = pc - FLASH
    if (o < 0 || o > FLASH_SIZE - 40) return null
    const hw = half(pc), long = hw >= 0xE800, second = long ? half(pc + 2) : 0, next = pc + (long ? 4 : 2)
    const goes = branch(pc, hw, second)
    if (goes && goes.kind !== 'table') return { next, count: 1, goes }
    if (!long && (hw & 0xFF0F) !== 0xBF00 && (hw & 0xFF00) === 0xBF00) return group(pc, hw & 0xFF)
    const text = (k, note) => { const one = { ...at(pc, next, k, 0, true, note), table: goes !== null }, said = long ? wide(one, hw, second) : short(one, hw); return said && said.text }
    return text(1, []) === null ? null : { next, count: 1, goes, text }
  }
  // A conditional group, with the instruction that starts it: all of it or nothing. A branch can only be its last instruction,
  // and is then what branch() says with `when`, the condition it is made on
  const group = (pc, first) => {
    const texts = []
    let it = first, next = pc + 2
    while (it) {
      const cond = it >> 4, then = it & 7 ? it & 0xE0 | it << 1 & 0x1F : 0, here = next, hw = half(here), long = hw >= 0xE800, second = long ? half(here + 2) : 0, n = texts.length + 1
      if ((hw & 0xFF00) === 0xBF00) return null
      next = here + (long ? 4 : 2)
      const goes = branch(here, hw, second)
      if (goes) return then === 0 && cond < 14 && (goes.kind === 'jump' || goes.kind === 'pop' || (goes.kind === 'go' && !goes.link)) ? { next, count: texts.length + 2, goes: { ...goes, when: cond }, text: said(texts) } : null
      const after = next
      const text = (k, note) => {
        const one = at(here, after, k + n, then, false, note), said = long ? wide(one, hw, second) : short(one, hw)
        return said && !said.ends ? cond >= 14 ? said.text : `if (${CONDITIONS[cond]}) { ${said.text} }` : null
      }
      if (text(1, []) === null) return null
      texts.push(text); it = then
    }
    return { next, count: texts.length + 1, goes: null, text: said(texts) }
  }
  // The statements of a group: every one of its instructions' in turn
  const said = texts => (k, note) => texts.map(t => t(k, note)).join('\n')

  // Find the region: nearest first. `heads` are the addresses that something jumps to
  const heads = new Set([start]), waiting = [start]
  let total = 0
  while (waiting.length && total < most) {
    for (let pc = waiting.shift(); total < most && !known.has(pc);) {
      if (warm !== null && pc !== start && !warm(pc)) break
      if (idle(flash, pc) || (pc !== start && loop(flash, pc))) break
      const found = look(pc)
      if (found === null) break
      known.set(pc, found); total += found.count
      const { goes } = found, head = to => { heads.add(to); if (!known.has(to)) waiting.push(to) }
      if (goes) {
        if (goes.link) head(goes.link)
        if (goes.to !== undefined) head(goes.to)
        if (goes.kind !== 'if' && goes.kind !== 'zero' && goes.when === undefined) break
      }
      pc = found.next
    }
  }
  if (!known.has(start)) return null

  // Cut it into pieces, by address
  const pieces = []
  let piece = null
  for (const pc of [...known.keys()].sort((x, y) => x - y)) {
    const found = known.get(pc)
    if (piece === null || heads.has(pc) || pc !== piece.next || piece.count + found.count > PIECE) { piece = { pc, id: pieces.length + 1, count: 0, list: [], next: 0 }; pieces.push(piece) }
    piece.list.push(pc); piece.count += found.count; piece.next = found.next
  }
  const ids = new Map(pieces.map(({ pc, id }) => [pc, id]))
  // The text that finds the piece that starts at p, by halves: compilers that have no time yet would try a list one by one
  const find = (from, to) => {
    if (to - from === 1) return `if (p === ${pieces[from].pc}) { b = ${pieces[from].id}; continue main; } break main;`
    const middle = (from + to) >> 1
    return `if (p < ${pieces[middle].pc}) { ${find(from, middle)} } else { ${find(middle, to)} }`
  }
  const alone = loop(flash, start) !== null
  const go = to => ids.has(to) && !(alone && to === start) ? `b = ${ids.get(to)}; continue main;` : `p = ${to}; break main;`
  // Jump to the address in x: a special value ends a handler, else look for the piece it starts
  const jump = 'if (x >>> 28 === 15 && c.ipsr !== 0) { ends = true; break main; } p = x & -2; b = 0; continue main;'

  let body = ''
  pieces.forEach(({ pc, id, count, list, next }, i) => {
    body += `case ${id}: if (limit - done < ${count}) { p = ${pc}; break main; }\n`
    let k = 0, open = true
    for (const here of list) {
      const { count: n, goes, text } = known.get(here)
      used.push(here)
      if (n > 1) for (let a = here; a < known.get(here).next; a += 2) used.push(a)
      k += n
      if (text) body += text(n > 1 ? k - n + 1 : k, used) + '\n'
      if (!goes) continue
      const link = goes.link ? `r[14] = ${u32(goes.link | 1)}; ` : ''
      if (goes.when !== undefined) body += `if (${CONDITIONS[goes.when]}) {\n`
      switch (goes.kind) {
        case 'if': body += `if (${CONDITIONS[goes.cond]}) { done += ${k}; ${go(goes.to)} }\n`; break
        case 'zero': body += `if (r[${goes.reg}] ${goes.not ? '!==' : '==='} 0) { done += ${k}; ${go(goes.to)} }\n`; break
        case 'go': body += `${link}done += ${k}; ${go(goes.to)}\n`; open = false; break
        case 'jump': body += `x = r[${goes.reg}]; ${link}done += ${k}; ${jump}\n`; open = false; break
        case 'table': body += `done += ${k}; b = 0; continue main;\n`; open = false; break
        case 'pop': {
          const { reg, list: registers } = goes, plus = j => j ? ` + ${4 * j}` : '', words = registers.length + 1
          const loads = one => registers.map((r, j) => `r[${r}] = ${one(j)};`).join(' ') + ` x = ${one(registers.length)};`
          const clear = glass ? ` && g[o >>> ${FENCE}] === 0 && g[(o + ${4 * words - 1}) >>> ${FENCE}] === 0` : ''
          body += `a = r[${reg}]; o = (a - ${RAM}) >>> 0; if (o < ${RAM_SIZE - 4 * words + 1}${clear}) { ${loads(j => `ram.getUint32(o${plus(j)}, true)`)} } ` +
            `else { c.steps = s + done + ${k}; ${loads(j => `c.read32(a${plus(j)})`)} } r[${reg}] = a + ${4 * words}; done += ${k}; ` +
            // a stack in the chip's registers cannot be, but if somebody asked for attention the function must end here
            `if (c.attention) { if (x >>> 28 === 15 && c.ipsr !== 0) ends = true; else p = x & -2; break main; } ${jump}\n`
          open = false
        }
      }
      if (goes.when !== undefined) { body += '}\n'; open = true }
    }
    if (open) { body += `done += ${count};`; body += pieces[i + 1]?.pc === next ? '\n' : ` ${go(next)}\n` }
  })

  // Registers and flags as local variables: whole numbers with a sign, which is what the browser's compiler likes best
  const read = text => text.replace(/\br\[(\d+)\]/g, '(r$1 >>> 0)')
  body = body.replace(/\br\[15\] = /g, 'p = ')
  body = body.replace(/\br\[(\d+)\] = ([^;]*);/g, (_, n, value) => `R${n} = (${read(value)}) | 0;`)
  body = read(body).replace(/\(r(\d+) >>> 0\)/g, '(R$1 >>> 0)')
  body = body.replace(/\bc\.n\b/g, 'N').replace(/\bc\.z\b/g, 'Z').replace(/\bc\.c\b/g, 'C').replace(/\bc\.v\b/g, 'V')
  // Carry out of an addition without a number above 32 bits
  body = body.replace(/u = x \+ y \+ 0; w = u >>> 0;(.*?)C = u > 4294967295 \? 1 : 0;/g, 'w = x + y >>> 0;$1C = w < x ? 1 : 0;')
    .replace(/u = x \+ y \+ 1; w = u >>> 0;(.*?)C = u > 4294967295 \? 1 : 0;/g, 'w = x + y + 1 >>> 0;$1C = w <= x ? 1 : 0;')
  // A shift by a register, as the core's: the result in w, the bit shifted out last in k
  body = body.replace(/w = c\.shift\(([^;]*?), (\d), ([^;]*?) & 255\);/g, (_, value, type, by) => `x = ${value}; y = ${by} & 255; ` + [
    'if (y === 0) { w = x; k = C; } else if (y < 32) { w = (x << y) >>> 0; k = x >>> (32 - y) & 1; } else { w = 0; k = y === 32 ? x & 1 : 0; }',
    'if (y === 0) { w = x; k = C; } else if (y < 32) { w = x >>> y; k = x >>> (y - 1) & 1; } else { w = 0; k = y === 32 ? x >>> 31 : 0; }',
    'if (y === 0) { w = x; k = C; } else if (y < 32) { w = (x >> y) >>> 0; k = x >> (y - 1) & 1; } else { w = (x >> 31) >>> 0; k = x >>> 31; }',
    'if (y === 0) { w = x; k = C; } else { y &= 31; w = y ? (x >>> y | x << (32 - y)) >>> 0 : x; k = w >>> 31; }'][type]).replace(/\bc\.carry\b/g, 'k')

  const registers = [...new Set([...body.matchAll(/\bR(\d+)\b/g)].map(m => Number(m[1])))].sort((x, y) => x - y)
  const source = `'use strict'; const s = c.steps, e = c.remade${fenced ? ', f = c.fence' : ''}${glass ? ', g = c.glass' : ''}; ` +
    `let a = 0, o = 0, x = 0, y = 0, u = 0, w = 0, k = 0, done = 0, b = 0, p = r[15] | 0, ends = false, N = c.n, Z = c.z, C = c.c, V = c.v;\n` +
    registers.map(n => `let R${n} = r[${n}] | 0;`).join(' ') +
    `\nmain: for (;;) { switch (b) {\ncase 0: ${find(0, pieces.length)}\n${body}} break; }\n` +
    registers.map(n => `r[${n}] = R${n};`).join(' ') +
    `\nc.n = N; c.z = Z; c.c = C; c.v = V; r[15] = p; c.steps = s + done; if (ends) c.jump(x); return done;\n`
  return { source, used, entries: pieces.map(({ pc, count }) => [pc, count]), inside: [...known.keys()].filter(pc => !ids.has(pc)) }
}
