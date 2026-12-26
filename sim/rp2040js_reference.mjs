// A second opinion on the simulator's interrupt rules: the same small programs on rp2040js, another processor model written by
// other people (Uri Shaked's Raspberry Pi Pico emulator, MIT licence, sources.md [33]). Unicorn cannot give one: it has no
// interrupt rules. This script writes the programs here, runs them on rp2040js, and prints what rp2040js did after every
// instruction. sim/engine/test/rp2040js.test.js then asks our machine for the same, with no need for rp2040js.
//
// rp2040js is a Cortex-M0+, a smaller relative of our Cortex-M3. The programs use only what both have: the short instructions,
// four levels of priority, one mask register. So this says nothing about the M3's own rules: priority grouping, the BASEPRI and
// FAULTMASK registers, sixteen levels, conditional groups cut by an interrupt, faults.
//
// To make the file again (rp2040js is not kept in this repository; `npm pack rp2040js@1.4.3` and unpack it):
//   node sim/rp2040js_reference.mjs path/to/package > sim/engine/test/rp2040js.json

import { pathToFileURL } from 'node:url'
import { resolve } from 'node:path'

const TABLE = 0x20000000, CODE = 0x200000C0, MAIN_STACK = 0x20004000, WATCHED = 0x20002000     // all in RAM, which both chips have here
const ISER = 0xE000E100, ICER = 0xE000E180, ISPR = 0xE000E200, ICPR = 0xE000E280, IPR6 = 0xE000E418, IPR7 = 0xE000E41C
const ICSR = 0xE000ED04, SHPR2 = 0xE000ED1C, SHPR3 = 0xE000ED20
const PENDSV = 1 << 28, PENDST = 1 << 26
const MSP = 8, PSP = 9, PRIMASK = 16, CONTROL = 20
const SP = 13, LR = 14
// rp2040js keeps a request for interrupts 0 to 25 until the Pico's own hardware drops it, so the programs use 26 to 31
const bit = irq => 2 ** irq

// A very small assembler for the short (ARMv6-M) instructions these programs need
class Program {
  halves = []; labels = {}; jumps = []; loads = []
  raw = []                                           // addresses of instructions that leave a whole chip register in a processor register
  get here() { return CODE + this.halves.length * 2 }
  put(...halves) { this.halves.push(...halves); return this }
  label(name) { this.labels[name] = this.here; return this }
  movs(d, imm) { return this.put(0x2000 | d << 8 | imm) }
  cmp(n, imm) { return this.put(0x2800 | n << 8 | imm) }
  adds(d, imm) { return this.put(0x3000 | d << 8 | imm) }
  subs(d, imm) { return this.put(0x3800 | d << 8 | imm) }
  add(d, n, m) { return this.put(0x1800 | m << 6 | n << 3 | d) }
  lsls(d, m, imm) { return this.put(imm << 6 | m << 3 | d) }
  lsrs(d, m, imm) { return this.put(0x0800 | imm << 6 | m << 3 | d) }
  ldr(t, n, offset = 0) { return this.put(n === SP ? 0x9800 | t << 8 | offset / 4 : 0x6800 | offset / 4 << 6 | n << 3 | t) }
  str(t, n, offset = 0) { return this.put(n === SP ? 0x9000 | t << 8 | offset / 4 : 0x6000 | offset / 4 << 6 | n << 3 | t) }
  ldrb(t, n, offset = 0) { return this.put(0x7800 | offset << 6 | n << 3 | t) }
  mov(d, m) { return this.put(0x4600 | d >> 3 << 7 | m << 3 | d & 7) }
  bx(m) { return this.put(0x4700 | m << 3) }
  push(list, lr = 0) { return this.put(0xB400 | lr << 8 | list) }
  pop(list, pc = 0) { return this.put(0xBC00 | pc << 8 | list) }
  cpsid() { return this.put(0xB672) }
  cpsie() { return this.put(0xB662) }
  svc(n) { return this.put(0xDF00 | n) }
  addsp(bytes) { return this.put(0xB000 | bytes / 4) }
  subsp(bytes) { return this.put(0xB080 | bytes / 4) }
  msr(register, n) { return this.put(0xF380 | n, 0x8800 | register) }
  mrs(d, register) { return this.put(0xF3EF, 0x8000 | d << 8 | register) }
  b(label) { this.jumps.push([this.halves.length, label, 0x7FF]); return this.put(0xE000) }
  bne(label) { this.jumps.push([this.halves.length, label, 0xFF]); return this.put(0xD100) }
  bmi(label) { this.jumps.push([this.halves.length, label, 0xFF]); return this.put(0xD400) }
  // Load any 32-bit value, or the address of a label, from a list of constants placed after the code
  li(d, value) { this.loads.push([this.halves.length, value]); return this.put(0x4800 | d << 8) }
  // Write a value to a register of the chip. Uses r0 and r1
  poke(address, value) { return this.li(0, address).li(1, value).str(1, 0) }
  // Read one field of the interrupt state register into d: the handler now running, or the next one waiting. Uses r0.
  // The register's other fields are not the same on the two chips, so the steps that still hold them are not compared
  active(d) { this.li(0, ICSR).raw.push(this.here); return this.ldr(d, 0).lsls(d, d, 23).lsrs(d, d, 23) }
  // (for `waiting` that is three steps: the last shift still leaves another field in the carry flag, and the compare clears it)
  waiting(d) { this.li(0, ICSR).raw.push(this.here, this.here + 2, this.here + 4); return this.ldr(d, 0).lsls(d, d, 11).lsrs(d, d, 23).cmp(0, 0) }
  // Add a digit to the record of which handlers ran, kept in r4
  mark(digit) { return this.lsls(4, 4, 4).adds(4, digit) }
  // The end of every program: a jump to itself
  end() { return this.label('end').b('end') }

  // The bytes to load at TABLE: the table of handlers, the code, then the constants
  bytes() {
    this.label('trap').b('trap')                                   // any interrupt without a handler stops here
    if (this.halves.length & 1) this.put(0)
    const halves = [...this.halves], pool = this.here
    for (const [at, label, mask] of this.jumps) halves[at] |= (this.labels[label] - (CODE + at * 2 + 4)) >> 1 & mask
    this.loads.forEach(([at, value], i) => {
      halves[at] |= (pool + i * 4 - ((CODE + at * 2 + 4) & ~3)) / 4
      const word = typeof value === 'string' ? this.labels[value] | 1 : value
      halves.push(word & 0xFFFF, word >>> 16)
    })
    const out = new Uint8Array(CODE - TABLE + halves.length * 2), view = new DataView(out.buffer)
    view.setUint32(0, MAIN_STACK, true); view.setUint32(4, CODE | 1, true)
    for (let n = 2; n < 48; n++) view.setUint32(n * 4, (this.labels['h' + n] ?? this.labels.trap) | 1, true)
    halves.forEach((half, i) => view.setUint16(CODE - TABLE + i * 2, half, true))
    return out
  }
}

// The programs. Handlers are labelled h<number>: h11 supervisor call, h14 task switch (PendSV), h15 tick, h42 to h47 the chip's
// interrupts 26 to 31. Each leaves its story in r4 to r7 and on the stack; every step is compared anyway.
const CASES = {
  'one interrupt: the saved registers and flags come back': p => p
    .poke(ISER, bit(26)).movs(2, 0x22).movs(3, 0x33).mov(12, 3).movs(4, 0).cmp(4, 0)
    .poke(ISPR, bit(26)).adds(5, 1).end()
    .label('h42').adds(4, 1).movs(2, 0).movs(3, 0).mov(12, 2).mov(6, LR).bx(LR),

  'a stack that is not on a multiple of 8 is padded, and put back': p => p
    .poke(ISER, bit(26)).subsp(4).poke(ISPR, bit(26)).addsp(4).adds(5, 1).end()
    .label('h42').ldr(6, SP, 28).mov(5, SP).push(0x10, 1).adds(4, 1).pop(0x10, 1),

  'a more urgent interrupt breaks into a handler; a less urgent one waits': p => p
    .poke(IPR6, 0x80400000).poke(IPR7, 0x000000C0).poke(ISER, bit(26) + bit(27) + bit(28))
    .poke(ISPR, bit(27)).adds(5, 1).end()
    .label('h43').mark(1).poke(ISPR, bit(28)).mark(2).poke(ISPR, bit(26)).mark(3).active(7).bx(LR)
    .label('h42').mark(4).mov(6, LR).active(5).bx(LR)
    .label('h44').mark(5).mov(5, LR).bx(LR),

  'of equally urgent requests, the lowest number goes first': p => p
    .poke(IPR6, 0x80800000).poke(IPR7, 0x80808080).poke(SHPR3, 0x80800000).poke(ISER, 0xFC000000)
    .cpsid().poke(ISPR, bit(29) + bit(27) + bit(28)).poke(ICSR, PENDSV + PENDST).waiting(6).cpsie().adds(5, 1).end()
    .label('h14').mark(1).bx(LR).label('h15').mark(2).bx(LR)
    .label('h43').mark(3).bx(LR).label('h44').mark(4).bx(LR).label('h45').mark(5).bx(LR),

  'an equally urgent request does not break in, and a handler can ask for itself again': p => p
    .poke(IPR6, 0x40400000).poke(ISER, bit(26) + bit(27)).poke(ISPR, bit(26)).adds(5, 1).end()
    .label('h42').mark(1).cmp(4, 1).bne('again').poke(ISPR, bit(26) + bit(27)).waiting(6).label('again').bx(LR)
    .label('h43').mark(2).waiting(7).bx(LR),

  'a request for an interrupt that is switched off waits, and can be withdrawn': p => p
    .poke(ISPR, bit(26)).adds(5, 1).li(0, ISPR).ldr(6, 0)
    .poke(ICPR, bit(26)).li(0, ISPR).ldr(3, 0).mov(8, 3)
    .poke(ISPR, bit(26)).poke(ISER, bit(26)).adds(5, 1)
    .poke(ICER, bit(26)).poke(ISPR, bit(26)).adds(5, 1).li(0, ISER).ldr(3, 0).mov(9, 3).end()
    .label('h42').mark(1).bx(LR),

  'the mask holds interrupts back, and a handler that sets it leaves it set': p => p
    .poke(ISER, bit(26)).cpsid().poke(ISPR, bit(26)).adds(5, 1).mrs(6, PRIMASK).cpsie()
    .movs(2, 1).msr(PRIMASK, 2).poke(ISPR, bit(26)).adds(5, 1).movs(2, 0).msr(PRIMASK, 2)
    .movs(7, 1).poke(ISPR, bit(26)).mrs(6, PRIMASK).poke(ISPR, bit(26)).adds(5, 1).cpsie().adds(5, 1).end()
    .label('h42').mark(1).cmp(7, 1).bne('leave').cpsid().movs(7, 0).label('leave').bx(LR),

  'on the process stack: registers saved there, the handler on the main stack': p => p
    .poke(ISER, bit(26)).li(0, 0x20003000).msr(PSP, 0).movs(0, 2).msr(CONTROL, 0).subsp(4)
    .poke(ISPR, bit(26)).mrs(3, CONTROL).addsp(4).adds(5, 1).end()
    .label('h42').mrs(5, PSP).mrs(6, MSP).mov(7, LR).movs(0, 2).msr(CONTROL, 0).mrs(4, CONTROL).push(0x80, 1).pop(0x80, 1),

  'a supervisor call, from either stack; the handler finds its number': p => p
    .svc(5).adds(5, 1).li(0, 0x20003000).msr(PSP, 0).movs(0, 2).msr(CONTROL, 0).svc(9).adds(5, 1).end()
    .label('h11').mov(6, LR).mov(0, LR).lsls(0, 0, 29).bmi('process').mrs(0, MSP).b('found')
    .label('process').mrs(0, PSP).label('found').ldr(1, 0, 24).subs(1, 2).ldrb(2, 1).mark(0).add(4, 4, 2).bx(LR),

  'a task switch: the handler returns to a frame it did not come from': p => p
    .li(0, 0x20002800).li(1, 0x11).str(1, 0, 0).li(1, 0x22).str(1, 0, 4).li(1, 0x33).str(1, 0, 8).li(1, 0x44).str(1, 0, 12)
    .li(1, 0xCC).str(1, 0, 16).li(1, 0xEE).str(1, 0, 20).li(1, 'second').subs(1, 1).str(1, 0, 24).li(1, 0x61000200).str(1, 0, 28)
    .poke(SHPR3, 0x00C00000).li(0, 0x20003000).msr(PSP, 0).movs(0, 2).msr(CONTROL, 0)
    .poke(ICSR, PENDSV).label('first').b('first')
    .label('second').adds(5, 1).mrs(6, PSP).mrs(7, CONTROL).end()
    .label('h14').mrs(0, PSP).mov(8, 0).li(0, 0x20002800).msr(PSP, 0).bx(LR),

  'three handlers deep, with the processor\'s own interrupts': p => p
    .poke(SHPR2, 0x80000000).poke(SHPR3, 0x40C00000).poke(ISER, bit(26)).svc(1).adds(5, 1).end()
    .label('h11').mark(1).poke(ICSR, PENDSV).mark(2).poke(ICSR, PENDST).mark(3).bx(LR)
    .label('h15').mark(4).poke(ISPR, bit(26)).mark(5).bx(LR)
    .label('h42').mark(6).mov(6, LR).active(7).waiting(3).mov(8, 3).bx(LR)
    .label('h14').mark(7).mov(5, LR).active(3).mov(9, 3).bx(LR),
}

// What is compared after each instruction: r0 to r12, the stack pointer, the link register, the address of the next
// instruction, the four flags, the handler number, the mask, the control register and both stack pointers
function state(core) {
  const registers = [...core.registers]
  registers[15] &= ~1                                // rp2040js keeps the low bit of a handler's address until the next instruction
  return [...registers, core.APSR >>> 28, core.IPSR, core.PM ? 1 : 0, (core.SPSEL ? 2 : 0) | (core.nPRIV ? 1 : 0), core.SPmain >>> 0, core.SPprocess >>> 0]
}

// Run one program on rp2040js. A step whose state cannot be compared is recorded as null. There are two kinds: the steps in
// `raw`, and the step of a supervisor call: rp2040js starts its handler one instruction later than our machine does (and than
// the chip does), so the state in between is skipped.
function record(RP2040, bytes, end, raw) {
  const chip = new RP2040(), core = chip.core
  chip.sram.set(bytes, TABLE - 0x20000000)
  core.VTOR = TABLE; core.bankedSP = 0; core.reset()
  const steps = [], read16 = chip.readUint16.bind(chip)
  let fetched = null                                 // the address of the instruction a step ran: the first thing it reads
  chip.readUint16 = address => { fetched ??= address; return read16(address) }
  for (let atEnd = 0; atEnd < 3 && steps.length < 2000;) {
    fetched = null
    chip.step()
    steps.push(core.pendingSVCall || raw.includes(fetched) ? null : state(core))
    if (core.PC === end && !core.interruptsUpdated) atEnd++
  }
  const memory = []
  for (let a = WATCHED; a < MAIN_STACK; a += 4) { const word = chip.readUint32(a); if (word) memory.push([a, word >>> 0]) }
  return { steps, memory, enabled: chip.readUint32(ISER) >>> 0, pending: chip.readUint32(ISPR) >>> 0 }
}

const folder = process.argv[2]
if (!folder) { console.error('usage: node sim/rp2040js_reference.mjs path/to/unpacked/rp2040js/package'); process.exit(2) }
const { RP2040 } = await import(pathToFileURL(resolve(folder, 'dist/esm/index.js')).href)
const lines = Object.entries(CASES).map(([name, write]) => {
  const program = new Program()
  write(program)
  const bytes = program.bytes()
  return JSON.stringify({ name, program: Buffer.from(bytes).toString('hex'), ...record(RP2040, bytes, program.labels.end, program.raw) })
})
console.log('[\n' + lines.join(',\n') + '\n]')
