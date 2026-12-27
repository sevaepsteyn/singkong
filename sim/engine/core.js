// The processor core: an ARM Cortex-M3 (ARMv7-M, Thumb-2 instructions), one instruction at a time.
// It follows the ARMv7-M Architecture Reference Manual's description of each instruction, written from memory of it and then
// checked against Unicorn step by step on KingSong's own programs (lockstep.js). It has only what such a program needs:
// no floating point, no DSP instructions, no faults. An instruction it does not know stops the run with an error.
//
// Memory: flash and RAM live here. Every other address goes to the bus: bus.read(address, size) and bus.write(address, size, value),
// with size 1, 2 or 4 bytes. Flash can be written like RAM, unless a flash guard is set: the chip's flash rules belong to the
// flash controller, not the core.
// Interrupts: the core does not decide when one comes. Something outside calls enter(number) between two instructions.
// To let that happen at the right moment, run() stops early when `attention` is set. The core sets it itself when the
// program changes an interrupt mask, and tells `watch` about every handler that starts or ends.
// The battery's chip has a smaller processor, a Cortex-M0+. With { small: true } the core refuses what that one does not have:
// other instructions (small.js), and loads and stores at an address that is not a multiple of their size. Both would be a fault
// there; here they stop the run with an error.
// Speed: step() runs one instruction and is the description of the processor. run() does the same work faster where it can:
// code in flash that has been run a few times is turned into JavaScript functions, each for a run of instructions
// (translate.js), and those are called instead. Both ways give the same result; `translating = false` leaves only step().
// With `regions` a function takes in whole loops and the functions they call (region.js): the display's chip has that.

import { translate, idle } from './translate.js'
import { region } from './region.js'
import { loop, quick } from './strips.js'
import { small as known } from './small.js'

const FLASH = 0x08000000, FLASH_SIZE = 0x80000, RAM = 0x20000000, RAM_SIZE = 0x20000
const FENCE = 6                                      // a fence over RAM is in pieces of 64 bytes, as in translate.js: an imported number would be looked up at every use
const HALVES = FLASH_SIZE >> 1                       // places in flash where an instruction can start
const HOT = 3000                                        // an address is translated when run() comes to it this many times
const NEVER = 65535                                    // the count of an address whose instruction is left to step()
const made = new Map()                               // text of a function -> the function: cores with the same program share them

// Make the function for a translated run of instructions, or null where the browser does not allow making functions from text
export function build(source) {
  let built = made.get(source)
  if (built === undefined) {
    try { built = new Function('c', 'r', 'ram', 'flash', 'limit', source) } catch (e) { if (e instanceof SyntaxError) throw e; built = null }
    made.set(source, built)
  }
  return built
}

export class Core {
  r = new Uint32Array(16)        // r0-r12, stack pointer (the one in use), link register, address of the next instruction
  n = 0; z = 0; c = 0; v = 0; q = 0    // flags: negative, zero, carry, overflow, saturated
  it = 0                         // state of a group of conditional instructions (IT block); 0 outside one
  ipsr = 0                       // number of the handler that is running; 0 in normal code
  primask = 0; faultmask = 0; basepri = 0
  control = 0                    // bit 1: normal code uses the process stack
  vtor = 0                       // address of the table of handlers
  steps = 0                      // instructions run so far
  #other = 0                     // the stack pointer that is not in use: process stack while on the main stack, and the reverse
  #carry = 0                     // carry out of the last shift
  attention = false              // set by anyone who changes what interrupt may come next: run() then stops after the instruction
  flashGuard = null              // if set, every write to flash by the program goes to flashGuard(address, size, value) instead
  watch = null                   // told when a handler starts and ends: watch.entered(number) and watch.returned(number)
  wait = null                    // if set, called at a "wait for interrupt" instruction: the machine may put the processor to sleep
  // A fence over RAM, for a part that works ahead of the clock on what it will read from RAM (feed.js): one byte for each
  // 64 bytes of RAM, not 0 where a write must first be told to fenced(offset in RAM, bytes). Every write to RAM is looked at, the translated
  // ones too. It must be set before the program runs, and the array must stay the same one. null: no fence, as on the controller
  fence = null
  fenced = null
  // free(offset, bytes, steps): may all these bytes be written, by instructions up to the one numbered `steps`, without telling fenced()?
  free = null
  // The same for reads, for a part that puts off a write into RAM until somebody looks: a read of a marked piece first calls looked(offset, bytes)
  glass = null
  looked = null
  masked = null                  // asked when the program has changed an interrupt mask: true if run() must stop for it. Not set: it must
  #marked = -1                   // address marked by an exclusive load, or -1: an exclusive store works only on a marked address
  translating = true             // run() may use translated functions; false makes it use step() only
  regions = false                // translate whole regions (region.js) and not only straight runs
  remade = 0                     // how often every translation was forgotten because flash changed
  hot = HOT                      // run() must come to an address this many times before it is translated
  translated = 0                 // how many functions were made or found for this core's program
  #blocks = new Array(HALVES).fill(null)             // the function that starts at each place in flash
  #sizes = new Uint8Array(HALVES)                    // the fewest instructions that function must be allowed; 0 where there is none
  #heat = new Uint16Array(HALVES)                     // how often run() came to each place that has no function yet
  #inside = new Uint8Array(HALVES)                   // 1 for each place in the middle of a region: step() goes on from there to the next place to enter
  #covered = new Uint8Array(FLASH_SIZE >> 8)         // 256-byte pieces of flash that a function or a refusal was made from

  // small: a Cortex-M0+ and not a Cortex-M3
  constructor(bus, { small = false } = {}) {
    this.steps = 0.5; this.steps = 0                 // a hint for the browser's compiler: this number grows past 32 bits (clock.js)

    this.bus = bus; this.small = small
    this.flash = new DataView(new ArrayBuffer(FLASH_SIZE)); this.ram = new DataView(new ArrayBuffer(RAM_SIZE))
    new Uint8Array(this.flash.buffer).fill(0xFF)
  }

  // Copy bytes into flash or RAM from outside the program: no flash guard is asked
  load(address, bytes) {
    const guard = this.flashGuard
    this.flashGuard = null
    for (let i = 0; i < bytes.length; i++) this.write8(address + i, bytes[i])
    this.flashGuard = guard
  }

  // Start as after power-on, with the program whose table of handlers is at this address
  reset(table) {
    this.r.fill(0); this.n = this.z = this.c = this.v = this.q = this.it = this.ipsr = this.primask = this.faultmask = this.basepri = this.control = 0
    this.#other = 0; this.#marked = -1; this.steps = 0; this.vtor = table
    this.r[13] = this.read32(table); this.r[15] = this.read32(table + 4) & ~1
  }

  // Everything the processor holds, RAM included but not flash, as a copy: for restore()
  state() {
    return { r: this.r.slice(), ram: new Uint8Array(this.ram.buffer).slice(), other: this.#other, marked: this.#marked,
      flags: [this.n, this.z, this.c, this.v, this.q], it: this.it, ipsr: this.ipsr, masks: [this.primask, this.faultmask, this.basepri],
      control: this.control, vtor: this.vtor, steps: this.steps, attention: this.attention }
  }

  // Put back what state() gave
  restore(state) {
    this.r.set(state.r); new Uint8Array(this.ram.buffer).set(state.ram)
    this.#other = state.other; this.#marked = state.marked;
    [this.n, this.z, this.c, this.v, this.q] = state.flags; [this.primask, this.faultmask, this.basepri] = state.masks
    this.it = state.it; this.ipsr = state.ipsr; this.control = state.control; this.vtor = state.vtor; this.steps = state.steps; this.attention = state.attention
  }

  // ---- memory -------------------------------------------------------------------------------------------------------

  read8(a) {
    a >>>= 0
    let o = (a - RAM) >>> 0; if (o < RAM_SIZE) { if (this.glass !== null && this.glass[o >>> FENCE] !== 0) this.looked(o, 1); return this.ram.getUint8(o) }
    o = (a - FLASH) >>> 0; if (o < FLASH_SIZE) return this.flash.getUint8(o)
    return this.bus.read(a, 1) & 0xFF
  }

  read16(a) {
    a >>>= 0
    if (a & 1 && this.small) this.unaligned(a, 2)
    let o = (a - RAM) >>> 0; if (o < RAM_SIZE - 1) { if (this.glass !== null && (this.glass[o >>> FENCE] | this.glass[(o + 1) >>> FENCE]) !== 0) this.looked(o, 2); return this.ram.getUint16(o, true) }
    o = (a - FLASH) >>> 0; if (o < FLASH_SIZE - 1) return this.flash.getUint16(o, true)
    return this.bus.read(a, 2) & 0xFFFF
  }

  read32(a) {
    a >>>= 0
    if (a & 3 && this.small) this.unaligned(a, 4)
    let o = (a - RAM) >>> 0; if (o < RAM_SIZE - 3) { if (this.glass !== null && (this.glass[o >>> FENCE] | this.glass[(o + 3) >>> FENCE]) !== 0) this.looked(o, 4); return this.ram.getUint32(o, true) }
    o = (a - FLASH) >>> 0; if (o < FLASH_SIZE - 3) return this.flash.getUint32(o, true)
    return this.bus.read(a, 4) >>> 0
  }

  write8(a, v) {
    a >>>= 0
    let o = (a - RAM) >>> 0; if (o < RAM_SIZE) { if (this.fence !== null && this.fence[o >>> FENCE] !== 0) this.fenced(o, 1); return this.ram.setUint8(o, v) }
    o = (a - FLASH) >>> 0
    if (o < FLASH_SIZE) { if (this.flashGuard) return this.flashGuard(a, 1, v & 0xFF); this.flash.setUint8(o, v); return this.#changed(o, o) }
    this.bus.write(a, 1, v & 0xFF)
  }

  write16(a, v) {
    a >>>= 0
    if (a & 1 && this.small) this.unaligned(a, 2)
    let o = (a - RAM) >>> 0; if (o < RAM_SIZE - 1) { if (this.fence !== null && (this.fence[o >>> FENCE] | this.fence[(o + 1) >>> FENCE]) !== 0) this.fenced(o, 2); return this.ram.setUint16(o, v, true) }
    o = (a - FLASH) >>> 0
    if (o < FLASH_SIZE - 1) { if (this.flashGuard) return this.flashGuard(a, 2, v & 0xFFFF); this.flash.setUint16(o, v, true); return this.#changed(o, o + 1) }
    this.bus.write(a, 2, v & 0xFFFF)
  }

  write32(a, v) {
    a >>>= 0
    if (a & 3 && this.small) this.unaligned(a, 4)
    let o = (a - RAM) >>> 0; if (o < RAM_SIZE - 3) { if (this.fence !== null && (this.fence[o >>> FENCE] | this.fence[(o + 3) >>> FENCE]) !== 0) this.fenced(o, 4); return this.ram.setUint32(o, v, true) }
    o = (a - FLASH) >>> 0
    if (o < FLASH_SIZE - 3) { if (this.flashGuard) return this.flashGuard(a, 4, v >>> 0); this.flash.setUint32(o, v, true); return this.#changed(o, o + 3) }
    this.bus.write(a, 4, v >>> 0)
  }

  // The small processor used an address that it cannot: a fault there. Translated functions call this too
  unaligned(a, size) { throw new Error(`address ${a.toString(16).padStart(8, '0')} is not a multiple of ${size}`) }

  // Flash was written from offset `first` to `last`: if anything was translated from there, forget every translation
  #changed(first, last) {
    if (!this.#covered[first >>> 8] && !this.#covered[last >>> 8]) return
    this.remade++
    this.#sizes.fill(0); this.#heat.fill(0); this.#covered.fill(0); this.#inside.fill(0); this.#blocks.fill(null)
  }

  // ---- status, stacks, interrupts -----------------------------------------------------------------------------------

  // The program status register: flags, the conditional-group state, the Thumb bit and the handler number
  get xpsr() {
    return (this.n << 31 | this.z << 30 | this.c << 29 | this.v << 28 | this.q << 27 | (this.it & 3) << 25 | 1 << 24 | (this.it >> 2) << 10 | this.ipsr) >>> 0
  }

  set xpsr(x) {
    this.#setFlags(x)
    this.it = (x >>> 25 & 3) | (x >>> 10 & 0x3F) << 2
    this.ipsr = x & 0x1FF
  }

  get msp() { return this.control & 2 ? this.#other : this.r[13] }
  get psp() { return this.control & 2 ? this.r[13] : this.#other }

  // Choose the stack in use: 1 for the process stack, 0 for the main stack
  #useProcessStack(yes) {
    if (((this.control >> 1) & 1) === yes) return
    const t = this.r[13]; this.r[13] = this.#other; this.#other = t
    this.control = this.control & ~2 | yes << 1
  }

  // Start a handler now, between two instructions: save eight registers on the stack in use, switch to the main stack, and jump
  // to the handler's address from the table. The handler returns by jumping to the special value left in the link register
  enter(number) {
    const r = this.r, ram = this.ram
    let sp = r[13], flags = this.xpsr
    if (sp & 4) { sp -= 4; flags |= 1 << 9 }        // keep the stack on a multiple of 8, and say so in the saved flags
    sp -= 32
    const o = sp - RAM
    if (o >= 0 && o <= RAM_SIZE - 32 && (this.fence === null || (this.fence[o >>> FENCE] | this.fence[o + 31 >>> FENCE]) === 0)) {      // the usual case: plain RAM
      ram.setUint32(o, r[0], true); ram.setUint32(o + 4, r[1], true); ram.setUint32(o + 8, r[2], true); ram.setUint32(o + 12, r[3], true)
      ram.setUint32(o + 16, r[12], true); ram.setUint32(o + 20, r[14], true); ram.setUint32(o + 24, r[15], true); ram.setUint32(o + 28, flags, true)
    } else {
      for (let i = 0; i < 4; i++) this.write32(sp + 4 * i, r[i])
      this.write32(sp + 16, r[12]); this.write32(sp + 20, r[14]); this.write32(sp + 24, r[15]); this.write32(sp + 28, flags)
    }
    r[13] = sp
    r[14] = this.ipsr ? 0xFFFFFFF1 : this.control & 2 ? 0xFFFFFFFD : 0xFFFFFFF9
    this.#useProcessStack(0)
    this.ipsr = number; this.it = 0; this.#marked = -1
    r[15] = this.read32(this.vtor + 4 * number) & ~1
    this.watch?.entered(number)
  }

  // Return from a handler: the special value names the stack, and the eight registers come back from it
  #leave(value) {
    const r = this.r, number = this.ipsr
    this.#useProcessStack(value & 4 ? 1 : 0)
    const sp = r[13]
    const o = sp - RAM, ram = this.ram
    let flags
    if (o >= 0 && o <= RAM_SIZE - 32 && (o & 3) === 0 && (this.glass === null || (this.glass[o >>> FENCE] | this.glass[o + 31 >>> FENCE]) === 0)) {
      r[0] = ram.getUint32(o, true); r[1] = ram.getUint32(o + 4, true); r[2] = ram.getUint32(o + 8, true); r[3] = ram.getUint32(o + 12, true)
      r[12] = ram.getUint32(o + 16, true); r[14] = ram.getUint32(o + 20, true); r[15] = ram.getUint32(o + 24, true) & ~1
      flags = ram.getUint32(o + 28, true)
    } else {
      for (let i = 0; i < 4; i++) r[i] = this.read32(sp + 4 * i)
      r[12] = this.read32(sp + 16); r[14] = this.read32(sp + 20); r[15] = this.read32(sp + 24) & ~1
      flags = this.read32(sp + 28)
    }
    r[13] = sp + 32 + (flags >>> 9 & 1) * 4
    this.xpsr = flags
    this.watch?.returned(number)
  }

  #setFlags(x) { this.n = x >>> 31; this.z = x >>> 30 & 1; this.c = x >>> 29 & 1; this.v = x >>> 28 & 1; this.q = x >>> 27 & 1 }

  // Jump to a loaded or exchanged address. In a handler, an address that starts with F is the special return value
  #jump(value) {
    if (this.ipsr !== 0 && value >>> 28 === 0xF) this.#leave(value)
    else this.r[15] = value & ~1
  }

  // The same, for translated functions
  jump(value) { this.#jump(value) }

  // For translated functions: a shift as the core does it, with the bit shifted out last left in `carry`; and a
  // 32 x 32 -> 64 bit multiplication, with the high half left in `high`
  carry = 0; high = 0
  shift(value, type, amount) { const result = this.#shift(value, type, amount); this.carry = this.#carry; return result }
  multiply(a, b) { const low = this.#multiply(a, b); this.high = this.#high; return low }

  // The program changed an interrupt mask: ask for attention, unless whoever decides about interrupts says there is no need
  #masks() { if (this.masked === null || this.masked()) this.attention = true }

  // ---- arithmetic ---------------------------------------------------------------------------------------------------

  // Does this condition hold with the current flags?
  #holds(cond) {
    let yes
    switch (cond >> 1) {
      case 0: yes = this.z; break
      case 1: yes = this.c; break
      case 2: yes = this.n; break
      case 3: yes = this.v; break
      case 4: yes = this.c && !this.z; break
      case 5: yes = this.n === this.v; break
      case 6: yes = this.n === this.v && !this.z; break
      default: return true
    }
    return cond & 1 ? !yes : !!yes
  }

  // a + b + carry. With set, the four flags follow the result
  #add(a, b, carry, set) {
    const sum = (a >>> 0) + (b >>> 0) + carry, res = sum >>> 0
    if (set) { this.n = res >>> 31; this.z = res === 0 ? 1 : 0; this.c = sum > 0xFFFFFFFF ? 1 : 0; this.v = (~(a ^ b) & (a ^ res)) >>> 31 }
    return res
  }

  // Negative and zero flags from a result
  #nz(res) { this.n = res >>> 31; this.z = (res >>> 0) === 0 ? 1 : 0 }

  // Shift a value. type: 0 left, 1 right, 2 right keeping the sign, 3 rotate right, 4 rotate right by one through carry.
  // The bit shifted out last is left in #carry; with amount 0 that is the carry flag
  #shift(value, type, amount) {
    this.#carry = this.c
    if (type === 4) { this.#carry = value & 1; return (this.c << 31 | value >>> 1) >>> 0 }
    if (amount === 0) return value >>> 0
    switch (type) {
      case 0:
        if (amount > 32) { this.#carry = 0; return 0 }
        if (amount === 32) { this.#carry = value & 1; return 0 }
        this.#carry = value >>> (32 - amount) & 1; return (value << amount) >>> 0
      case 1:
        if (amount > 32) { this.#carry = 0; return 0 }
        if (amount === 32) { this.#carry = value >>> 31; return 0 }
        this.#carry = value >>> (amount - 1) & 1; return value >>> amount
      case 2:
        if (amount >= 32) { this.#carry = value >>> 31; return (value >> 31) >>> 0 }
        this.#carry = value >> (amount - 1) & 1; return (value >> amount) >>> 0
      default: {
        const by = amount & 31, res = by ? (value >>> by | value << (32 - by)) >>> 0 : value >>> 0
        this.#carry = res >>> 31; return res
      }
    }
  }

  // A shift by a fixed amount as instructions write it: right shifts by 0 mean 32, and rotate by 0 means "through carry"
  #shiftBy(value, type, imm5) {
    if (imm5 === 0) return type === 0 ? this.#shift(value, 0, 0) : type === 3 ? this.#shift(value, 4, 1) : this.#shift(value, type, 32)
    return this.#shift(value, type, imm5)
  }

  // The twelve-bit "modified immediate" of the 32-bit instructions; may change #carry
  #expand(imm12) {
    this.#carry = this.c
    const b = imm12 & 0xFF
    if (imm12 >> 10 === 0) {
      switch (imm12 >> 8) {
        case 0: return b
        case 1: return (b << 16 | b) >>> 0
        case 2: return (b << 24 | b << 8) >>> 0
        default: return (b << 24 | b << 16 | b << 8 | b) >>> 0
      }
    }
    const value = 0x80 | (imm12 & 0x7F), by = imm12 >> 7, res = (value >>> by | value << (32 - by)) >>> 0
    this.#carry = res >>> 31
    return res
  }

  // The data-processing instructions of the 32-bit set. op as in the instruction; a, b: the operands; rd: where the result goes,
  // or -1 for the compare forms that only set flags
  #process(op, set, a, b, rd) {
    let res
    switch (op) {
      case 0: res = a & b; break
      case 1: res = a & ~b; break
      case 2: res = a | b; break
      case 3: res = a | ~b; break
      case 4: res = a ^ b; break
      case 8: res = this.#add(a, b, 0, set); break
      case 10: res = this.#add(a, b, this.c, set); break
      case 11: res = this.#add(a, ~b, this.c, set); break
      case 13: res = this.#add(a, ~b, 1, set); break
      case 14: res = this.#add(b, ~a, 1, set); break
      default: return false
    }
    if (set && op < 8) { this.#nz(res); this.c = this.#carry }
    if (rd >= 0) { if (rd === 15) this.r[15] = res & ~1; else this.r[rd] = res }
    return true
  }

  // Unsigned 32 x 32 -> 64 bits: returns the low half and leaves the high half in #high
  #high = 0
  #multiply(a, b) {
    const al = a & 0xFFFF, ah = a >>> 16, bl = b & 0xFFFF, bh = b >>> 16
    const ll = al * bl, lh = al * bh, hl = ah * bl, hh = ah * bh
    const mid = (ll >>> 16) + (lh & 0xFFFF) + (hl & 0xFFFF)
    this.#high = (hh + (lh >>> 16) + (hl >>> 16) + (mid >>> 16)) >>> 0
    return ((mid & 0xFFFF) << 16 | ll & 0xFFFF) >>> 0
  }

  #unknown(pc, hw1, hw2) {
    const text = hw2 === undefined ? hw1.toString(16).padStart(4, '0') : hw1.toString(16).padStart(4, '0') + ' ' + hw2.toString(16).padStart(4, '0')
    throw new Error(`instruction not known: ${text} at ${pc.toString(16).padStart(8, '0')}`)
  }

  // ---- one instruction ----------------------------------------------------------------------------------------------

  // Run this many instructions, or fewer if something asks for attention. Returns how many were run
  run(count) {
    let i = 0
    if (!this.translating || this.attention) {
      while (i < count) { this.step(); i++; if (this.attention) break }
      return i
    }
    const r = this.r, sizes = this.#sizes, blocks = this.#blocks, ram = this.ram, flash = this.flash
    while (i < count) {
      if (this.it === 0) {                            // a translated function starts outside a conditional group
        const place = (r[15] - FLASH) >>> 1
        if (place < HALVES) {
          const size = sizes[place]
          if (size !== 0) {
            if (size <= count - i) { i += blocks[place](this, r, ram, flash, count - i); if (this.attention) break; continue }
          } else if (this.#warm(place)) continue
        }
      }
      this.step(); i++
      if (this.attention) break
    }
    return i
  }

  // run() came to a place in flash that has no function. After a few times, make one. Returns true if there is one now
  #warm(place) {
    const heat = this.#heat[place]
    if (heat === NEVER) return false
    if (heat + 1 < this.hot) { this.#heat[place] = heat + 1; return false }
    if (this.#inside[place] !== 0) { this.#heat[place] = NEVER; return false }
    if (this.regions && !this.small && this.#region(place)) return true
    const found = translate(this.flash, FLASH + place * 2, undefined, this.small, this.fence !== null, this.regions || this.fence === null, this.glass !== null), built = found && build(found.source)
    this.#covered[place >>> 7] = 1; this.#covered[(place * 2 + 3) >>> 8] = 1
    if (!built) { this.#heat[place] = NEVER; return false }
    for (const address of found.used) { this.#covered[(address - FLASH) >>> 8] = 1; this.#covered[(address - FLASH + 3) >>> 8] = 1 }
    this.#blocks[place] = built; this.#sizes[place] = found.fits; this.translated++
    return true
  }

  // Did run() come to this address often, seen from the times it takes for a translation? For region.js
  #known = address => { const at = (address - FLASH) >>> 1; return this.#sizes[at] !== 0 || this.#inside[at] !== 0 || this.#heat[at] >= this.hot >> 5 }

  // Make the function for the whole region around a place, and note every place where it can be entered. Returns false if there is none
  #region(place) {
    const start = FLASH + place * 2
    if (idle(this.flash, start)) return false                // the idle loop has a quicker function of its own (translate.js)
    const found = region(this.flash, start, { fenced: this.fence !== null, glass: this.glass !== null, warm: this.#known }), built = found && build(found.source)
    if (!built) return false
    for (const address of found.used) { this.#covered[(address - FLASH) >>> 8] = 1; this.#covered[(address - FLASH + 3) >>> 8] = 1 }
    for (const address of found.inside) this.#inside[(address - FLASH) >>> 1] = 1
    for (const [address, fits] of found.entries) {
      const at = (address - FLASH) >>> 1
      if (this.#sizes[at] === 0 || at === place) { this.#blocks[at] = built; this.#sizes[at] = fits }
    }
    const strips = loop(this.flash, start)
    if (strips) this.#blocks[place] = quick(strips, this.flash, start, built)
    this.translated++
    return true
  }

  // Run one instruction
  step() {
    const r = this.r, pc = r[15], hw = this.read16(pc), wide = hw >= 0xE800
    if (this.small && !known(hw, wide ? this.read16(pc + 2) : 0)) this.#unknown(pc, hw, wide ? this.read16(pc + 2) : undefined)
    this.steps++
    r[15] = pc + (wide ? 4 : 2)
    const inGroup = this.it !== 0
    if (inGroup) {
      const cond = this.it >> 4
      this.it = this.it & 7 ? this.it & 0xE0 | this.it << 1 & 0x1F : 0
      if (!this.#holds(cond)) return
    }
    if (wide) return this.#wide(pc, hw, this.read16(pc + 2))
    const set = !inGroup                              // the short arithmetic instructions leave the flags alone inside a group

    switch (hw >> 11) {
      case 0: case 1: case 2: {                       // shift by a fixed amount
        const res = this.#shiftBy(r[hw >> 3 & 7], hw >> 11, hw >> 6 & 31)
        r[hw & 7] = res
        if (set) { this.#nz(res); this.c = this.#carry }
        return
      }
      case 3: {                                       // add or subtract a register or a small number
        const a = r[hw >> 3 & 7], b = hw & 0x400 ? hw >> 6 & 7 : r[hw >> 6 & 7]
        r[hw & 7] = hw & 0x200 ? this.#add(a, ~b, 1, set) : this.#add(a, b, 0, set)
        return
      }
      case 4: r[hw >> 8 & 7] = hw & 0xFF; if (set) this.#nz(hw & 0xFF); return
      case 5: this.#add(r[hw >> 8 & 7], ~(hw & 0xFF), 1, true); return
      case 6: r[hw >> 8 & 7] = this.#add(r[hw >> 8 & 7], hw & 0xFF, 0, set); return
      case 7: r[hw >> 8 & 7] = this.#add(r[hw >> 8 & 7], ~(hw & 0xFF), 1, set); return
      case 8:
        if (hw & 0x400) return this.#high16(pc, hw)
        return this.#alu16(hw, set)
      case 9: r[hw >> 8 & 7] = this.read32(((pc + 4) & ~3) + ((hw & 0xFF) << 2)); return     // load a constant stored after the code
      case 10: case 11: {                             // load or store with a register as the offset
        const a = r[hw >> 3 & 7] + r[hw >> 6 & 7], t = hw & 7
        switch (hw >> 9 & 7) {
          case 0: this.write32(a, r[t]); return
          case 1: this.write16(a, r[t]); return
          case 2: this.write8(a, r[t]); return
          case 3: r[t] = this.read8(a) << 24 >> 24; return
          case 4: r[t] = this.read32(a); return
          case 5: r[t] = this.read16(a); return
          case 6: r[t] = this.read8(a); return
          default: r[t] = this.read16(a) << 16 >> 16; return
        }
      }
      case 12: this.write32(r[hw >> 3 & 7] + (hw >> 6 & 31) * 4, r[hw & 7]); return
      case 13: r[hw & 7] = this.read32(r[hw >> 3 & 7] + (hw >> 6 & 31) * 4); return
      case 14: this.write8(r[hw >> 3 & 7] + (hw >> 6 & 31), r[hw & 7]); return
      case 15: r[hw & 7] = this.read8(r[hw >> 3 & 7] + (hw >> 6 & 31)); return
      case 16: this.write16(r[hw >> 3 & 7] + (hw >> 6 & 31) * 2, r[hw & 7]); return
      case 17: r[hw & 7] = this.read16(r[hw >> 3 & 7] + (hw >> 6 & 31) * 2); return
      case 18: this.write32(r[13] + (hw & 0xFF) * 4, r[hw >> 8 & 7]); return
      case 19: r[hw >> 8 & 7] = this.read32(r[13] + (hw & 0xFF) * 4); return
      case 20: r[hw >> 8 & 7] = ((pc + 4) & ~3) + (hw & 0xFF) * 4; return
      case 21: r[hw >> 8 & 7] = r[13] + (hw & 0xFF) * 4; return
      case 22: case 23: return this.#misc16(pc, hw)
      case 24: {                                      // store several registers
        const n = hw >> 8 & 7
        let a = r[n]
        for (let i = 0; i < 8; i++) if (hw >> i & 1) { this.write32(a, r[i]); a += 4 }
        r[n] = a
        return
      }
      case 25: {                                      // load several registers
        const n = hw >> 8 & 7
        let a = r[n]
        for (let i = 0; i < 8; i++) if (hw >> i & 1) { r[i] = this.read32(a); a += 4 }
        if (!(hw >> n & 1)) r[n] = a
        return
      }
      case 26: case 27: {                             // conditional branch, or supervisor call
        const cond = hw >> 8 & 15
        if (cond === 15) return this.enter(11)
        if (cond === 14) this.#unknown(pc, hw)
        if (this.#holds(cond)) r[15] = pc + 4 + ((hw << 24 >> 24) << 1)
        return
      }
      case 28: r[15] = pc + 4 + ((hw << 21 >> 21) << 1); return
    }
    this.#unknown(pc, hw)
  }

  // The sixteen register-to-register operations of the short set
  #alu16(hw, set) {
    const r = this.r, d = hw & 7, a = r[d], b = r[hw >> 3 & 7]
    let res
    switch (hw >> 6 & 15) {
      case 0: res = a & b; break
      case 1: res = a ^ b; break
      case 2: res = this.#shift(a, 0, b & 0xFF); if (set) this.c = this.#carry; break
      case 3: res = this.#shift(a, 1, b & 0xFF); if (set) this.c = this.#carry; break
      case 4: res = this.#shift(a, 2, b & 0xFF); if (set) this.c = this.#carry; break
      case 5: r[d] = this.#add(a, b, this.c, set); return
      case 6: r[d] = this.#add(a, ~b, this.c, set); return
      case 7: res = this.#shift(a, 3, b & 0xFF); if (set) this.c = this.#carry; break
      case 8: this.#nz(a & b); return
      case 9: r[d] = this.#add(~b, 0, 1, set); return
      case 10: this.#add(a, ~b, 1, true); return
      case 11: this.#add(a, b, 0, true); return
      case 12: res = a | b; break
      case 13: res = Math.imul(a, b) >>> 0; break
      case 14: res = a & ~b; break
      default: res = ~b >>> 0
    }
    r[d] = res
    if (set) this.#nz(res)
  }

  // Add, compare and move with any of the sixteen registers; jump to a register
  #high16(pc, hw) {
    const r = this.r, m = hw >> 3 & 15, d = hw & 7 | hw >> 4 & 8
    const b = m === 15 ? pc + 4 : r[m]
    switch (hw >> 8 & 3) {
      case 0: { const res = (d === 15 ? pc + 4 : r[d]) + b; if (d === 15) r[15] = res & ~1; else r[d] = res; return }
      case 1: this.#add(r[d], ~b, 1, true); return
      case 2: if (d === 15) r[15] = b & ~1; else r[d] = b; return
      default:
        if (hw & 0x80) r[14] = (pc + 2) | 1
        this.#jump(b)
    }
  }

  // The rest of the short set: stack, extend, compare-and-branch, interrupt masks, byte swaps, conditional groups
  #misc16(pc, hw) {
    const r = this.r
    switch (hw >> 8 & 15) {
      case 0: r[13] += hw & 0x80 ? -(hw & 0x7F) * 4 : (hw & 0x7F) * 4; return
      case 1: case 3: case 9: case 11:
        if ((r[hw & 7] === 0) !== !!(hw & 0x800)) r[15] = pc + 4 + ((hw >> 3 & 0x40) | (hw >> 2 & 0x3E))
        return
      case 2: {
        const m = r[hw >> 3 & 7]
        r[hw & 7] = [m << 16 >> 16, m << 24 >> 24, m & 0xFFFF, m & 0xFF][hw >> 6 & 3]
        return
      }
      case 4: case 5: {                               // push
        let count = hw >> 8 & 1
        for (let i = 0; i < 8; i++) count += hw >> i & 1
        let a = r[13] - 4 * count
        r[13] = a
        for (let i = 0; i < 8; i++) if (hw >> i & 1) { this.write32(a, r[i]); a += 4 }
        if (hw & 0x100) this.write32(a, r[14])
        return
      }
      case 6:
        if ((hw & 0xFFE8) !== 0xB660) break
        if (hw & 2) this.primask = hw >> 4 & 1
        if (hw & 1) this.faultmask = hw >> 4 & 1
        this.#masks()
        return
      case 10: {
        const m = r[hw >> 3 & 7], d = hw & 7
        switch (hw >> 6 & 3) {
          case 0: r[d] = m << 24 | (m & 0xFF00) << 8 | m >>> 8 & 0xFF00 | m >>> 24; return
          case 1: r[d] = (m & 0xFF00FF) << 8 | m >>> 8 & 0xFF00FF; return
          case 3: r[d] = ((m & 0xFF) << 8 | m >>> 8 & 0xFF) << 16 >> 16; return
        }
        break
      }
      case 12: case 13: {                             // pop
        let a = r[13]
        for (let i = 0; i < 8; i++) if (hw >> i & 1) { r[i] = this.read32(a); a += 4 }
        if (hw & 0x100) { const target = this.read32(a); r[13] = a + 4; this.#jump(target) } else r[13] = a
        return
      }
      case 15:
        if (hw & 15) this.it = hw & 0xFF              // start of a conditional group
        else if (hw === 0xBF30 && this.wait) this.wait()   // wait for interrupt
        return                                        // otherwise a hint, such as "nothing"
    }
    this.#unknown(pc, hw)
  }

  // The 32-bit instructions
  #wide(pc, hw1, hw2) {
    const r = this.r, n = hw1 & 15, rn = n === 15 ? pc + 4 : r[n], d = hw2 >> 8 & 15, m = hw2 & 15

    if ((hw1 & 0xFE40) === 0xE800) {                  // load or store several registers
      let count = 0
      for (let i = 0; i < 16; i++) count += hw2 >> i & 1
      const down = (hw1 >> 7 & 3) === 2
      if (!down && (hw1 >> 7 & 3) !== 1) this.#unknown(pc, hw1, hw2)
      let a = down ? rn - 4 * count : rn
      const after = down ? a : rn + 4 * count
      if (hw1 & 0x10) {
        let target = -1
        for (let i = 0; i < 15; i++) if (hw2 >> i & 1) { r[i] = this.read32(a); a += 4 }
        if (hw2 & 0x8000) target = this.read32(a)
        if (hw1 & 0x20 && !(hw2 >> n & 1)) r[n] = after
        if (target !== -1) this.#jump(target)
      } else {
        for (let i = 0; i < 15; i++) if (hw2 >> i & 1) { this.write32(a, r[i]); a += 4 }
        if (hw1 & 0x20) r[n] = after
      }
      return
    }

    if ((hw1 & 0xFE40) === 0xE840) {                  // two registers at once, exclusive access, table branch
      const t = hw2 >> 12, load = hw1 & 0x10
      if (!(hw1 & 0x120)) {
        if (!(hw1 & 0x80)) {                          // exclusive load and store of a word
          const a = (rn + (hw2 & 0xFF) * 4) >>> 0
          if (load) { r[t] = this.read32(a); this.#marked = a }
          else { const ok = this.#marked === a; if (ok) this.write32(a, r[t]); r[d] = ok ? 0 : 1; this.#marked = -1 }
          return
        }
        const kind = hw2 >> 4 & 15
        if (load && kind === 0) { r[15] = pc + 4 + 2 * this.read8(rn + r[m]); return }
        if (load && kind === 1) { r[15] = pc + 4 + 2 * this.read16(rn + r[m] * 2); return }
        if (kind === 4 || kind === 5) {               // exclusive load and store of a byte or halfword
          const a = rn >>> 0, ok = this.#marked === a
          if (load) { r[t] = kind === 4 ? this.read8(a) : this.read16(a); this.#marked = a; return }
          if (ok) { if (kind === 4) this.write8(a, r[t]); else this.write16(a, r[t]) }
          r[m] = ok ? 0 : 1; this.#marked = -1
          return
        }
        this.#unknown(pc, hw1, hw2)
      }
      const base = n === 15 ? (pc + 4) & ~3 : rn, moved = hw1 & 0x80 ? base + (hw2 & 0xFF) * 4 : base - (hw2 & 0xFF) * 4
      const a = hw1 & 0x100 ? moved : base
      if (load) { r[t] = this.read32(a); r[d] = this.read32(a + 4); if (hw1 & 0x20) r[n] = moved }
      else { this.write32(a, r[t]); this.write32(a + 4, r[d]); if (hw1 & 0x20) r[n] = moved }
      return
    }

    if ((hw1 & 0xFE00) === 0xEA00) {                  // data processing with a shifted register
      const op = hw1 >> 5 & 15, set = hw1 >> 4 & 1
      const b = this.#shiftBy(r[m], hw2 >> 4 & 3, (hw2 >> 12 & 7) << 2 | hw2 >> 6 & 3)
      const a = n === 15 && (op === 2 || op === 3) ? 0 : rn
      const compare = d === 15 && set && (op === 0 || op === 4 || op === 8 || op === 13)
      if (!this.#process(op, set, a, b, compare ? -1 : d)) this.#unknown(pc, hw1, hw2)
      return
    }

    if ((hw1 & 0xF800) === 0xF000) {
      if (!(hw2 & 0x8000)) {
        const imm12 = (hw1 >> 10 & 1) << 11 | (hw2 >> 12 & 7) << 8 | hw2 & 0xFF
        if (!(hw1 & 0x200)) {                         // data processing with a constant
          const op = hw1 >> 5 & 15, set = hw1 >> 4 & 1, b = this.#expand(imm12)
          const a = n === 15 && (op === 2 || op === 3) ? 0 : rn
          const compare = d === 15 && set && (op === 0 || op === 4 || op === 8 || op === 13)
          if (!this.#process(op, set, a, b, compare ? -1 : d)) this.#unknown(pc, hw1, hw2)
          return
        }
        const lsb = (hw2 >> 12 & 7) << 2 | hw2 >> 6 & 3, width = (hw2 & 31) + 1
        switch (hw1 >> 4 & 31) {
          case 0: r[d] = (n === 15 ? (pc + 4) & ~3 : rn) + imm12; return
          case 10: r[d] = (n === 15 ? (pc + 4) & ~3 : rn) - imm12; return
          case 4: r[d] = n << 12 | imm12; return
          case 12: r[d] = r[d] & 0xFFFF | (n << 12 | imm12) << 16; return
          case 16: case 18: case 24: case 26: {       // saturate, signed or unsigned
            const x = (hw1 & 0x20 ? this.#shift(rn, 2, lsb) : this.#shift(rn, 0, lsb)) | 0, unsigned = hw1 & 0x80
            const bits = unsigned ? hw2 & 31 : width, high = unsigned ? 2 ** bits - 1 : 2 ** (bits - 1) - 1, low = unsigned ? 0 : -(2 ** (bits - 1))
            const res = x > high ? high : x < low ? low : x
            if (res !== x) this.q = 1
            r[d] = res
            return
          }
          case 20: r[d] = rn << (32 - lsb - width) >> (32 - width); return
          case 28: r[d] = width === 32 ? rn >>> lsb : rn >>> lsb & (2 ** width - 1); return
          case 22: {                                  // insert or clear a field of bits
            const size = width - lsb, mask = size === 32 ? 0xFFFFFFFF : ((2 ** size - 1) << lsb) >>> 0
            r[d] = r[d] & ~mask | (n === 15 ? 0 : rn << lsb & mask)
            return
          }
        }
        this.#unknown(pc, hw1, hw2)
      }
      const s = hw1 >> 10 & 1, j1 = hw2 >> 13 & 1, j2 = hw2 >> 11 & 1
      if (hw2 & 0x1000) {                             // branch, or call with the return address in the link register
        const offset = (s ? -1 << 24 : 0) | (j1 ^ s ^ 1) << 23 | (j2 ^ s ^ 1) << 22 | (hw1 & 0x3FF) << 12 | (hw2 & 0x7FF) << 1
        if (hw2 & 0x4000) r[14] = (pc + 4) | 1
        r[15] = pc + 4 + offset
        return
      }
      if (hw2 & 0x4000) this.#unknown(pc, hw1, hw2)
      const cond = hw1 >> 6 & 15
      if (cond < 14) {                                // conditional branch
        if (this.#holds(cond)) r[15] = pc + 4 + ((s ? -1 << 20 : 0) | j2 << 19 | j1 << 18 | (hw1 & 0x3F) << 12 | (hw2 & 0x7FF) << 1)
        return
      }
      return this.#system(pc, hw1, hw2)
    }

    if ((hw1 & 0xFE00) === 0xF800) return this.#single(pc, hw1, hw2)

    if ((hw1 & 0xFF80) === 0xFA00) {
      if (!(hw2 & 0xF0)) {                            // shift by a register
        const res = this.#shift(rn, hw1 >> 5 & 3, r[m] & 0xFF)
        r[d] = res
        if (hw1 & 0x10) { this.#nz(res); this.c = this.#carry }
        return
      }
      if (hw2 & 0x80) {                               // extend a byte or halfword, and perhaps add
        const by = (hw2 >> 4 & 3) * 8, x = by ? r[m] >>> by | r[m] << (32 - by) : r[m]
        let res
        switch (hw1 >> 4 & 7) {
          case 0: res = x << 16 >> 16; break
          case 1: res = x & 0xFFFF; break
          case 4: res = x << 24 >> 24; break
          case 5: res = x & 0xFF; break
          default: this.#unknown(pc, hw1, hw2)
        }
        r[d] = n === 15 ? res : rn + res
        return
      }
    }

    if ((hw1 & 0xFFC0) === 0xFA80 && (hw2 & 0xC0) === 0x80) {    // byte swaps, bit reverse, count leading zeros
      const x = r[m]
      switch ((hw1 >> 4 & 3) << 2 | hw2 >> 4 & 3) {
        case 4: r[d] = x << 24 | (x & 0xFF00) << 8 | x >>> 8 & 0xFF00 | x >>> 24; return
        case 5: r[d] = (x & 0xFF00FF) << 8 | x >>> 8 & 0xFF00FF; return
        case 6: { let res = 0; for (let i = 0; i < 32; i++) res |= (x >>> i & 1) << (31 - i); r[d] = res; return }
        case 7: r[d] = ((x & 0xFF) << 8 | x >>> 8 & 0xFF) << 16 >> 16; return
        case 12: r[d] = Math.clz32(x); return
      }
    }

    if ((hw1 & 0xFFF0) === 0xFB00) {                  // multiply, with add or subtract
      const product = Math.imul(rn, r[m]), a = hw2 >> 12
      if ((hw2 & 0xF0) === 0) { r[d] = a === 15 ? product : r[a] + product; return }
      if ((hw2 & 0xF0) === 0x10) { r[d] = r[a] - product; return }
    }

    if ((hw1 & 0xFF80) === 0xFB80) {                  // long multiply and divide
      const b = r[m], low = hw2 >> 12
      switch (hw1 >> 4 & 7) {
        case 1: if ((hw2 & 0xF0) === 0xF0) { r[d] = b === 0 ? 0 : (rn | 0) / (b | 0); return } break
        case 3: if ((hw2 & 0xF0) === 0xF0) { r[d] = b === 0 ? 0 : (rn >>> 0) / b; return } break
        case 0: case 2: case 4: case 6:
          if (hw2 & 0xF0) break
          let lo = this.#multiply(rn >>> 0, b), hi = this.#high
          if (!(hw1 & 0x20)) hi = (hi - (rn >>> 31 ? b : 0) - (b >>> 31 ? rn >>> 0 : 0)) >>> 0     // signed
          if (hw1 & 0x40) { const sum = lo + r[low]; lo = sum >>> 0; hi = (hi + r[d] + (sum > 0xFFFFFFFF ? 1 : 0)) >>> 0 }
          r[low] = lo; r[d] = hi
          return
      }
    }
    this.#unknown(pc, hw1, hw2)
  }

  // Load or store one byte, halfword or word, in the 32-bit forms
  #single(pc, hw1, hw2) {
    const r = this.r, n = hw1 & 15, t = hw2 >> 12, size = hw1 >> 5 & 3, load = hw1 & 0x10, stored = r[t]
    let a
    if (n === 15) a = ((pc + 4) & ~3) + (hw1 & 0x80 ? hw2 & 0xFFF : -(hw2 & 0xFFF))
    else if (hw1 & 0x80) a = r[n] + (hw2 & 0xFFF)
    else if (hw2 & 0x800) {
      const moved = hw2 & 0x200 ? r[n] + (hw2 & 0xFF) : r[n] - (hw2 & 0xFF)
      a = hw2 & 0x400 ? moved : r[n]
      if (hw2 & 0x100) r[n] = moved
    } else if (!(hw2 & 0xFC0)) a = r[n] + (r[hw2 & 15] << (hw2 >> 4 & 3))
    else this.#unknown(pc, hw1, hw2)
    if (size === 3 || (!load && (hw1 & 0x100 || n === 15))) this.#unknown(pc, hw1, hw2)
    if (!load) {
      if (size === 0) this.write8(a, stored); else if (size === 1) this.write16(a, stored); else this.write32(a, stored)
      return
    }
    if (size === 2) { const x = this.read32(a); if (t === 15) this.#jump(x); else r[t] = x; return }
    if (t === 15) return                              // a hint to fetch memory early: nothing to do
    const signed = hw1 & 0x100
    if (size === 0) { const x = this.read8(a); r[t] = signed ? x << 24 >> 24 : x } else { const x = this.read16(a); r[t] = signed ? x << 16 >> 16 : x }
  }

  // Reading and writing the special registers, and the barrier and hint instructions
  #system(pc, hw1, hw2) {
    const r = this.r, which = hw2 & 0xFF
    if ((hw1 & 0xFFF0) === 0xF380) {                  // write a special register
      const x = r[hw1 & 15]
      if (which < 4) { if (hw2 & 0x800) this.#setFlags(x) }
      else if (which === 8) { if (this.control & 2) this.#other = x & ~3; else r[13] = x & ~3 }
      else if (which === 9) { if (this.control & 2) r[13] = x & ~3; else this.#other = x & ~3 }
      else if (which === 16) this.primask = x & 1
      else if (which === 17) this.basepri = x & 0xFF
      else if (which === 18) { if ((x & 0xFF) !== 0 && ((x & 0xFF) < this.basepri || this.basepri === 0)) this.basepri = x & 0xFF }
      else if (which === 19) this.faultmask = x & 1
      else if (which === 20) { if (this.ipsr === 0) this.#useProcessStack(x >> 1 & 1); this.control = this.control & 2 | x & 1 }
      else this.#unknown(pc, hw1, hw2)
      if (which >= 16) this.#masks()
      return
    }
    if (hw1 === 0xF3EF) {                             // read a special register
      const d = hw2 >> 8 & 15
      if (which < 8) r[d] = (which & 1 ? this.ipsr : 0) | (which & 4 ? 0 : this.xpsr & 0xF8000000)
      else if (which === 8) r[d] = this.msp
      else if (which === 9) r[d] = this.psp
      else if (which === 16) r[d] = this.primask
      else if (which === 17 || which === 18) r[d] = this.basepri
      else if (which === 19) r[d] = this.faultmask
      else if (which === 20) r[d] = this.control
      else this.#unknown(pc, hw1, hw2)
      return
    }
    if (hw1 === 0xF3BF || hw1 === 0xF3AF) return      // barriers and hints: nothing to do
    this.#unknown(pc, hw1, hw2)
  }
}
