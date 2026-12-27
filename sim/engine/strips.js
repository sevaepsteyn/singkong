// Speed: the two loops in which KingSong's display program turns the light strips' colours into pulse lengths, in one go.
// They are more than a third of the program's instructions (docs/simulator.md, "What the display's chip costs"). For each
// LED, each of its three bytes and each of its eight bits, highest first, they write 66 for a 1 and 22 for a 0:
//   'three'  strips 2 to 4 together: 42 instructions a bit, three bytes written side by side (1.13: 080095c6 to 08009673)
//   'one'    strip 1: 17 instructions a bit, one byte written (1.13: 080096a4 to 08009703)
// The code is the same to the byte in all 11 display files, at other addresses. loop() knows it by a check sum over all of
// the loop's instructions, so any other code is left alone.
//
// This is not a shortcut in what happens: each write is made as the program would make it, and where a part of the chip
// wants to know of a write first (core.fence) it is told, at the time of that very instruction. After any whole number of
// bits the registers, the flags and the count of instructions are what step() would have left; test/region.test.js compares.
// What the loop reads must lie in RAM, away from what it writes; and its registers must agree with each other: else nothing is done.

const FLASH = 0x08000000, FLASH_SIZE = 0x80000, RAM = 0x20000000, RAM_SIZE = 0x20000, FENCE = 6
const LEDS = 80, ONE = 66, ZERO = 22
// top: from the start of the loop's code to the place where a bit begins. size: bytes of code. first: the instruction at
// `top`. sum: the check sum. round: instructions for a bit. byte, led: instructions more when a byte, or an LED, is done
const LOOPS = [
  { kind: 'three', top: 0x18, size: 0xAE, first: 0x9B00, sum: 0x1EE03408, round: 42, byte: 7, led: 15 },
  { kind: 'one', top: 0x14, size: 0x60, first: 0xF1C0, sum: 0xB648AFF1, round: 17, byte: 7, led: 15 },
]

// A check sum over the instructions from `start` on (FNV-1a over halfwords)
export function sum(flash, start, size) {
  let h = 0x811C9DC5
  for (let o = 0; o < size; o += 2) h = Math.imul(h ^ flash.getUint16(start - FLASH + o, true), 0x01000193)
  return h >>> 0
}

// Four pulses side by side as one word, for the four bits of a number from 0 to 15, highest bit first
const FOUR = Uint32Array.from({ length: 16 }, (_, n) => [3, 2, 1, 0].reduce((word, bit, i) => word + (n >> bit & 1 ? ONE : ZERO) * 2 ** (8 * i), 0))
// The same for strips 2 to 4, whose pulses take turns: what a number adds to each of three words, for the first strip in
// each three bytes; the second strip's is one byte further on, the third's two. Pulses that are not its own are 0
const TURNS = [0, 1, 2].map(turn => Uint32Array.from({ length: 48 }, (_, i) => {
  let word = 0
  for (let bit = 0; bit < 4; bit++) { const at = 3 * bit + turn; if (at >> 2 === i % 3) word += ((i / 3 | 0) >> 3 - bit & 1 ? ONE : ZERO) * 2 ** (8 * (at & 3)) }
  return word
}))
const [FIRST, SECOND, THIRD] = TURNS

// Does one of the two loops begin a bit at this address? Returns its entry of LOOPS, or null
export function loop(flash, pc) {
  const o = pc - FLASH
  if (o < 0x20 || o > FLASH_SIZE - 0x100) return null
  const first = flash.getUint16(o, true)
  for (const found of LOOPS) if (first === found.first && sum(flash, pc - found.top, found.size) === found.sum) return found
  return null
}

// The function for that place, with the arguments and the answer of a translated one (core.js): it does as many bits as fit
// in the limit, and lets `rest`, the ordinary translation of the same place, go on from there
export function quick(found, flash, pc, rest) {
  const { round } = found, three = found.kind === 'three', width = three ? 3 : 1
  // Where the pulses go: strips 2 to 4 have the address in a constant after the code, read by the 14th instruction
  const literal = three ? flash.getUint32((pc + 0x2C + 4 & ~3) + (flash.getUint16(pc + 0x2C - FLASH, true) & 0xFF) * 4 - FLASH, true) : 0
  // The writes of a bit are these instructions of its round
  const writes = three ? [16, 27, 40] : [15]
  return (c, r, ram, code, limit) => {
    const from = [0, 0, 0], led0 = r[2], byte0 = r[1], bit0 = r[0]
    let base = 0
    if (limit < round || led0 >= LEDS || byte0 > 2 || bit0 > 7) return rest(c, r, ram, code, limit)
    const place = 3 * led0 + byte0
    if (three) {
      const stack = r[13] - RAM
      if (r[14] !== 1 || r[11] !== 24 * led0 || r[10] !== 3 * led0 || r[9] !== 8 * place || r[4] !== place) return rest(c, r, ram, code, limit)
      if (stack < 0 || stack > RAM_SIZE - 12 || (c.glass !== null && (c.glass[stack >>> FENCE] | c.glass[stack + 11 >>> FENCE]) !== 0)) return rest(c, r, ram, code, limit)
      for (let i = 0; i < 3; i++) from[i] = ram.getUint32(stack + 4 * i, true) - RAM
      base = literal + 0x258 - RAM
      if (stack < base + LEDS * 72 && base < stack + 12) return rest(c, r, ram, code, limit)
    } else {
      if (r[10] !== 1 || r[7] !== 24 * led0 || r[6] !== 3 * led0 || r[5] !== 8 * place || r[4] !== place) return rest(c, r, ram, code, limit)
      from[0] = r[11] - RAM; base = r[9] + 0xC8 - RAM
    }
    const end = base + LEDS * 24 * width
    if (base < 0 || end > RAM_SIZE) return rest(c, r, ram, code, limit)
    for (let i = 0; i < width; i++) {
      const first = from[i], last = first + LEDS * 3
      if (first < 0 || last > RAM_SIZE || (first < end && base < last)) return rest(c, r, ram, code, limit)
      if (c.glass !== null) for (let o = first + place >>> FENCE; o <= last - 1 >>> FENCE; o++) if (c.glass[o] !== 0) return rest(c, r, ram, code, limit)
    }

    const s = c.steps, f = c.fence, [from1, from2, from3] = from
    let led = led0, byte = byte0, bit = bit0, at = place, done = 0, x = 0, y = 0, z = 0, to = base + (8 * at + bit) * width, turned = false
    while (limit - done >= round) {
      x = ram.getUint8(from1 + at)
      if (three) { y = ram.getUint8(from2 + at); z = ram.getUint8(from3 + at) }
      // The bits of this byte that fit
      let n = 8 - bit
      if (limit - done < n * round) n = (limit - done) / round | 0
      // A byte's last bit is done together with the step to the next byte, or left; the very last one is left
      const more = byte < 2 ? found.byte : found.led
      if (n === 8 - bit && (at === LEDS * 3 - 1 || limit - done < n * round + more)) n--
      if (n === 0) break
      // At most 24 bytes, so they lie in two pieces of the fence. Behind the fence it is asked once for all of them
      const clear = f === null || (f[to >>> FENCE] | f[to + n * width - 1 >>> FENCE]) === 0 || (c.free !== null && c.free(to, n * width, s + done + n * round))
      if (n === 8 && clear) {                                  // a whole byte: its pulses as words
        if (three) {
          const a = 3 * (x >> 4), b = 3 * (y >> 4), d = 3 * (z >> 4), e = 3 * (x & 15), g = 3 * (y & 15), h = 3 * (z & 15)
          ram.setUint32(to, FIRST[a] | SECOND[b] | THIRD[d], true); ram.setUint32(to + 4, FIRST[a + 1] | SECOND[b + 1] | THIRD[d + 1], true); ram.setUint32(to + 8, FIRST[a + 2] | SECOND[b + 2] | THIRD[d + 2], true)
          ram.setUint32(to + 12, FIRST[e] | SECOND[g] | THIRD[h], true); ram.setUint32(to + 16, FIRST[e + 1] | SECOND[g + 1] | THIRD[h + 1], true); ram.setUint32(to + 20, FIRST[e + 2] | SECOND[g + 2] | THIRD[h + 2], true)
        } else { ram.setUint32(to, FOUR[x >> 4], true); ram.setUint32(to + 4, FOUR[x & 15], true) }
        bit = 8; to += 8 * width; done += 8 * round
      } else for (const last = bit + n; bit < last; bit++) {
        const v = x >> 7 - bit & 1 ? ONE : ZERO
        if (clear) {
          ram.setUint8(to, v)
          if (three) { ram.setUint8(to + 1, y >> 7 - bit & 1 ? ONE : ZERO); ram.setUint8(to + 2, z >> 7 - bit & 1 ? ONE : ZERO) }
        } else {
          c.steps = s + done + writes[0]; c.write8(to + RAM, v)
          if (three) { c.steps = s + done + writes[1]; c.write8(to + 1 + RAM, y >> 7 - bit & 1 ? ONE : ZERO); c.steps = s + done + writes[2]; c.write8(to + 2 + RAM, z >> 7 - bit & 1 ? ONE : ZERO) }
        }
        to += width; done += round
      }
      turned = false
      if (bit < 8) continue
      done += more; bit = 0; at++; turned = true
      if (byte < 2) byte++; else { byte = 0; led++ }
    }
    if (done === 0) return rest(c, r, ram, code, limit)

    // The registers as the last bit left them; `gone` is that bit, `x`, `y`, `z` its bytes
    const gone = turned ? 7 : bit - 1, was = turned ? at - 1 : at, one = (v, on) => v >> 7 - gone & 1 ? on : 0, none = (v, on) => v >> 7 - gone & 1 ? 0 : on
    if (three) {
      r[3] = one(z, ONE) + none(z, ZERO); r[5] = literal + 3 * (8 * was + gone); r[6] = one(z, ONE); r[7] = none(z, 3)
      r[8] = none(y, 3); r[12] = one(y, ONE); r[11] = 24 * led; r[10] = 3 * led; r[9] = 8 * at
    } else {
      r[3] = one(x, ONE) + none(x, ZERO); r[8] = 8 * was + gone; r[12] = r[9] + 8 * was + gone
      r[7] = 24 * led; r[6] = 3 * led; r[5] = 8 * at
    }
    r[4] = at; r[2] = led; r[1] = byte; r[0] = bit
    // The flags: after a bit those of "compare the bit's number with 8"; after a byte those of the instructions that begin the next
    c.n = turned ? 0 : 1; c.z = turned && three ? 1 : 0; c.c = 0; c.v = 0
    c.steps = s + done
    return done
  }
}
