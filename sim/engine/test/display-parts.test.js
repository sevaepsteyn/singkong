// The chip parts joined as KingSong's display program sets them up, without the program: a timer whose compare values come
// from memory by transfers (the light strips), and an SPI slave whose bytes go to and from memory by transfers (the link
// to the controller). The settings are the ones the display programs write, as the boot probe logged them
// (docs/display/reference.md, "Chip wiring"); which request goes to which transfer channel is from the chip's manual
// (RM0008 Rev 21, table 78). Expected values are worked out by hand. No firmware is needed.
// Run: node --test sim/engine/test/display-parts.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Clock } from '../clock.js'
import { Bus } from '../bus.js'
import { Timer } from '../timer.js'
import { Transfers } from '../transfer.js'
import { Spi } from '../spi.js'
import { StripDecoder } from '../leds.js'

const RAM = 0x20000000, TIM1 = 0x40012C00, SPI2 = 0x40003800, DMA = 0x40020000
const CHANNEL = n => DMA + 0x08 + 20 * (n - 1)
const NS = 1e9 / 64e6                                       // one cycle of the display's 64 MHz clock, in nanoseconds

// A bus with 64 KB of plain memory, a transfer controller, and a list of the interrupts asked for
function setup() {
  const clock = new Clock(), bus = new Bus(), bytes = new Uint8Array(0x10000), view = new DataView(bytes.buffer), asked = []
  bus.memory = {
    read8: a => bytes[a - RAM], read16: a => view.getUint16(a - RAM, true), read32: a => view.getUint32(a - RAM, true),
    write8: (a, v) => { bytes[a - RAM] = v }, write16: (a, v) => view.setUint16(a - RAM, v, true), write32: (a, v) => view.setUint32(a - RAM, v, true),
  }
  const system = { request: n => asked.push([clock.now, n]) }
  const dma = new Transfers({ system, bus, irqs: [11, 12, 13, 14, 15, 16, 17] })
  bus.add(DMA, 0x400, dma)
  const set = (address, value, size = 4) => bus.write(address, size, value), get = (address, size = 4) => bus.read(address, size)
  // Set a transfer channel up and switch it on, in the order the display program does
  const channel = (n, control, count, register, memory) => { set(CHANNEL(n) + 4, count); set(CHANNEL(n) + 8, register); set(CHANNEL(n) + 12, memory); set(CHANNEL(n), control) }
  return { clock, bus, bytes, asked, system, dma, set, get, channel }
}

test('strips: three compare values a round come from memory, one round late, and decode to the colours put there', () => {
  const t = setup(), timer = new Timer({ clock: t.clock, system: t.system, update: 25 })
  t.bus.add(TIM1, 0x400, timer)
  timer.ask = event => { if (event === 1) t.dma.request(2) }               // table 78: timer 1 channel 1 asks transfer channel 2
  // Three strips of two LEDs. In memory: 200 rounds of zeros, then one value for each strip in turn for each bit, then one
  // round of zeros: the display's layout, with 2 LEDs for its 80
  const colours = [[0x80, 0x01, 0xFF, 0x12, 0x34, 0x56], [0, 0xFF, 0, 0xFF, 0, 0xFF], [0xAA, 0x55, 0xC3, 0x3C, 0x0F, 0xF0]]
  const BUFFER = RAM + 0x27C8, ROUNDS = 200 + 48 + 1
  for (let bit = 0; bit < 48; bit++) for (let s = 0; s < 3; s++) t.bytes[0x27C8 + (200 + bit) * 3 + s] = colours[s][bit >> 3] >> (7 - bit % 8) & 1 ? 66 : 22
  // The timer: 89 counts a round, channels 2 to 4 as buffered PWM outputs, 3 transfers a burst from register 14 (compare 2),
  // a transfer asked at each match of channel 1, whose compare value stays 0
  t.set(TIM1 + 0x2C, 88, 2); t.set(TIM1 + 0x18, 0x6868, 2); t.set(TIM1 + 0x1C, 0x6868, 2); t.set(TIM1 + 0x20, 0x3333, 2)
  t.set(TIM1 + 0x44, 0xAD00, 2); t.set(TIM1 + 0x48, 0x20E, 2); t.set(TIM1 + 0x0C, 0x200, 2)
  t.channel(2, 0x1B3, ROUNDS * 3, TIM1 + 0x4C, BUFFER)       // from memory, bytes to halves, round and round, interrupt when done
  const strips = [0, 1, 2].map(() => new StripDecoder({ leds: 2 })), sent = []
  timer.updated = () => { strips.forEach((s, k) => s.period(timer.compare(2 + k), 89, NS)); sent.push(timer.compare(2)) }
  t.set(TIM1, 0x81, 2)
  t.clock.advance(89 * (ROUNDS + 202))                       // one whole round of memory, and the zeros that start the next
  assert.deepEqual(strips.map(s => [...s.shown]), colours)
  assert.deepEqual(strips.map(s => s.frames), [1, 1, 1])
  // The value fetched at the first match (cycle 89) is used from the second update on: 201 zero periods come before the first bit
  assert.deepEqual([sent.slice(0, 201).every(v => v === 0), sent[201], sent[202]], [true, 66, 22])
  // The channel has gone once round its 747 values at the 249th match, and says so with interrupt 12
  assert.deepEqual(t.asked.filter(a => a[1] === 12), [[89 * ROUNDS, 12], [89 * ROUNDS * 2, 12]].filter(a => a[0] <= t.clock.now))
  assert.equal(t.get(CHANNEL(2) + 4), 747 - 202 * 3)        // and is 202 rounds into its second time round
  assert.ok(timer.drives(2) && timer.drives(3) && timer.drives(4))
})

test('link: 21 bytes come in and 21 go out by transfers; the "done" interrupt comes after the last; then it is set up again', () => {
  const t = setup(), spi = new Spi({ clock: t.clock, system: t.system, irq: 36, scale: 2 })
  t.bus.add(SPI2, 0x400, spi)
  spi.ask = what => t.dma.request(what === 'rx' ? 4 : 5)                  // table 78: SPI2 receive is channel 4, send is 5
  t.dma.enabled = n => { if (n === 4 || n === 5) spi.serve() }
  const IN = RAM + 0x1AA9, OUT = RAM + 0xF8
  const message = Array.from({ length: 21 }, (_, k) => 0xA0 + k), reply = Array.from({ length: 21 }, (_, k) => 0x40 + k)
  reply.forEach((b, k) => { t.bytes[0xF8 + k] = b })
  t.set(SPI2 + 4, 3, 2); t.set(SPI2, 0x43, 2); spi.selected = true
  t.channel(4, 0x83, 21, SPI2 + 0x0C, IN); t.channel(5, 0x91, 21, SPI2 + 0x0C, OUT)
  const got = message.map(b => spi.clocked(b))
  assert.deepEqual([got, [...t.bytes.slice(0x1AA9, 0x1AA9 + 21)]], [reply, message])
  assert.deepEqual([t.asked, spi.underruns, t.get(CHANNEL(4) + 4), t.get(CHANNEL(5) + 4)], [[[0, 14]], 0, 0, 0])
  assert.equal(t.get(DMA) & 0x22000, 0x22000)               // both channels are done
  // A 22nd byte finds nothing to send and nobody to take it
  assert.deepEqual([spi.clocked(0xEE), spi.underruns, t.bytes[0x1AA9 + 21]], [0, 1, 0])
  // The display's handler then switches both channels off, the SPI off and on, gives the counts again and switches on
  t.set(CHANNEL(4), 0x82); t.set(CHANNEL(5), 0x90); t.set(SPI2, 0x03, 2); t.get(SPI2 + 0x0C, 2)
  t.bytes[0xF8] = 0x99
  t.set(CHANNEL(4) + 4, 21); t.set(CHANNEL(5) + 4, 21); t.set(DMA + 4, 0x20000); t.set(CHANNEL(4), 0x83); t.set(CHANNEL(5), 0x91); t.set(SPI2, 0x43, 2)
  assert.deepEqual([spi.clocked(0x01), spi.clocked(0x02), t.bytes[0x1AA9], t.bytes[0x1AAA]], [0x99, 0x41, 0x01, 0x02])
})

test('link: while the select pin is high the display neither hears the controller nor answers', () => {
  const t = setup(), spi = new Spi({ clock: t.clock, system: t.system, irq: 36, scale: 2 })
  t.bus.add(SPI2, 0x400, spi)
  spi.ask = what => t.dma.request(what === 'rx' ? 4 : 5)
  t.set(SPI2 + 4, 3, 2); t.set(SPI2, 0x43, 2)
  t.channel(4, 0x83, 21, SPI2 + 0x0C, RAM + 0x1AA9)
  assert.deepEqual([spi.clocked(0x55), t.bytes[0x1AA9], t.get(CHANNEL(4) + 4)], [null, 0, 21])
})
