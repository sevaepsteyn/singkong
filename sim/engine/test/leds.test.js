// Tests for the LED driver chips and the light strips on the display's pins (leds.js).
// Expected values: worked out by hand from the TM1629A datasheet (V1.1) and the WS2812B datasheet (V5), and, for KingSong's
// display program 1.13, taken from display-boot.json: a recording made in the Unicorn emulator (python -m sim.display_boot).
// There the screen is checked against the program's own copy of it, and the strips against the program's own memory for
// them: neither was made by a decoder. No firmware is needed.
// Run: node --test sim/engine/test/leds.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { LedDriver, Screen, StripDecoder, QUARTERS } from '../leds.js'

const boot = JSON.parse(readFileSync(new URL('./display-boot.json', import.meta.url)))
const bytes = text => Uint8Array.from(atob(text), c => c.charCodeAt(0))
const hex = data => Array.from(data, b => b.toString(16).padStart(2, '0')).join('')

// Put bytes on a driver's wires as the datasheet draws it: select low, then for each bit (lowest first) clock low, data,
// clock high; select high at the end unless `open`
function send(chip, data, open = false) {
  chip.select(0)
  for (const byte of data) for (let k = 0; k < 8; k++) { chip.clock(0); chip.data(byte >> k & 1); chip.clock(1) }
  if (!open) chip.select(1)
}

test('driver: data setting, address and 16 bytes, then display control, as the datasheet orders them', () => {
  const chip = new LedDriver(), picture = Array.from({ length: 16 }, (_, k) => 0x10 * k + 15 - k)
  send(chip, [0x40]); send(chip, [0xC0, ...picture]); send(chip, [0x8A])
  assert.deepEqual([...chip.memory], picture)
  assert.deepEqual([chip.on, chip.brightness, chip.duty(), chip.ignored], [true, 2, 4 / 16, 0])
})

test('driver: the eight brightness steps are 1, 2, 4, 10, 11, 12, 13 and 14 sixteenths, and off is nothing', () => {
  const chip = new LedDriver(), seen = []
  for (let b = 0; b < 8; b++) { send(chip, [0x88 | b]); seen.push(chip.duty() * 16) }
  assert.deepEqual(seen, [1, 2, 4, 10, 11, 12, 13, 14])
  send(chip, [0x87])
  assert.deepEqual([chip.on, chip.brightness, chip.duty()], [false, 7, 0])
})

test('driver: a bit is taken only when the clock rises, with the level the data wire has then', () => {
  const chip = new LedDriver()
  chip.select(0)
  for (const bit of [0, 0, 0, 0, 0, 0, 1, 1]) { chip.clock(0); chip.data(bit ^ 1); chip.data(bit); chip.clock(1); chip.data(bit ^ 1) }   // C0
  for (let k = 0; k < 8; k++) { chip.clock(0); chip.data(0xA5 >> k & 1); chip.clock(1); chip.clock(1) }
  assert.equal(chip.memory[0], 0xA5)
})

test('driver: the clock is ignored while select is high', () => {
  const chip = new LedDriver()
  for (const byte of [0xC0, 0xFF]) for (let k = 0; k < 8; k++) { chip.clock(0); chip.data(byte >> k & 1); chip.clock(1) }
  assert.deepEqual([...chip.memory], new Array(16).fill(0))
})

test('driver: select going high in the middle of a byte throws that byte away and keeps the ones before', () => {
  const chip = new LedDriver()
  send(chip, [0xC2, 0x11, 0x22], true)
  for (let k = 0; k < 5; k++) { chip.clock(0); chip.data(1); chip.clock(1) }       // five bits of a third byte
  chip.select(1)
  assert.deepEqual([...chip.memory.slice(2, 5)], [0x11, 0x22, 0])
  send(chip, [0xC4, 0x33])                                  // the next transfer starts with a command again, not with the lost bits
  assert.deepEqual([...chip.memory.slice(2, 5)], [0x11, 0x22, 0x33])
})

test('driver: with "fixed address" every data byte needs its own address', () => {
  const chip = new LedDriver()
  send(chip, [0x44]); send(chip, [0xC3, 0x77, 0xC9, 0x88])
  assert.deepEqual([chip.memory[3], chip.memory[4], chip.memory[9], chip.ignored], [0x77, 0, 0x88, 0])
  send(chip, [0x40]); send(chip, [0xC3, 1, 2])              // back to counting up
  assert.deepEqual([chip.memory[3], chip.memory[4]], [1, 2])
})

test('driver: data past address 0F is ignored, not wrapped round', () => {
  const chip = new LedDriver()
  send(chip, [0xCE, 1, 2, 3, 4])
  assert.deepEqual([chip.memory[14], chip.memory[15], chip.memory[0], chip.memory[1]], [1, 2, 0, 0])
})

test('driver: bytes after a data setting or a display control in the same transfer are counted as ignored', () => {
  const chip = new LedDriver()
  send(chip, [0x40, 0xC0, 0xFF]); send(chip, [0x8F, 0x80])
  assert.deepEqual([chip.memory[0], chip.on, chip.ignored], [0, true, 3])
})

test('screen: each quarter is on its own three pins, two bytes to a row of eight dots', () => {
  const screen = new Screen()
  // Hand-worked: bottom-right quarter (pins A4, A5, A6), its row 2 gets bytes 0x0A and 0x05: dots 1, 3, 4, 6 of that quarter
  const wire = (pin, level) => screen.pin('A', pin, level)
  const put = data => { wire(4, 0); for (const byte of data) for (let k = 0; k < 8; k++) { wire(5, 0); wire(6, byte >> k & 1); wire(5, 1) } wire(4, 1) }
  put([0x40]); put([0xC4, 0xFA, 0xF5])
  assert.deepEqual(screen.rows(), new Array(16).fill(0))    // not switched on yet
  put([0x88])
  const rows = new Array(16).fill(0); rows[8 + 2] = 0b01011010 << 8
  assert.deepEqual(screen.rows(), rows)
  assert.deepEqual(screen.duties(), [0, 0, 0, 1 / 16])
  assert.equal(Screen.pins().length, 12)
  assert.deepEqual(QUARTERS.map(q => [q.top, q.left]), [[0, 0], [0, 8], [8, 0], [8, 8]])
})

test('screen: the pins of display program 1.13, recorded in Unicorn, give the program\'s own copy of the screen', () => {
  assert.equal(boot.moments.length, 6)
  for (const m of boot.moments) {
    const screen = new Screen(), pins = bytes(m.pins)
    for (const p of pins) screen.pin('AB'[p >> 5], p >> 1 & 15, p & 1)
    assert.deepEqual([m.time, screen.rows()], [m.time, m.own])
    assert.deepEqual([screen.drivers.map(d => d.on), screen.drivers.map(d => d.brightness)], [m.lit, m.brightness])
    assert.equal(screen.drivers.reduce((n, d) => n + d.ignored, 0), 0)
    assert.ok(m.own.some(row => row !== 0))
  }
  // The same pass, cut off before the last driver is told to switch on, shows only three quarters: the test can fail
  const m = boot.moments[2], screen = new Screen(), pins = bytes(m.pins)
  for (const p of pins.slice(0, -40)) screen.pin('AB'[p >> 5], p >> 1 & 15, p & 1)
  assert.notDeepEqual(screen.rows(), m.own)
})

// A bit as timer counts at 64 MHz: KingSong's program sends 66 of 89 counts high for a 1 and 22 for a 0
const NS = 1e9 / 64e6, COUNTS = 89

test('strip: the datasheet\'s limits decide a bit: up to 380 ns high is a 0, from 580 ns a 1', () => {
  const strip = new StripDecoder({ leds: 1 })
  for (const high of [220, 380, 380, 220, 580, 1000, 580, 1000]) strip.pulse(high, 1250 - high)        // 0000 1111: green = 0F
  for (let k = 0; k < 16; k++) strip.pulse(k === 8 ? 800 : 300, 600)                                    // red = 00, blue = 80
  assert.equal(strip.frames, 0)
  strip.pulse(0, 300_000)
  assert.deepEqual([strip.frames, hex(strip.shown), strip.rgb(0)], [1, '0f0080', [0, 0x0F, 0x80]])
})

test('strip: 24 bits for each LED, the first LED takes the first 24, and nothing shows before the pause', () => {
  const strip = new StripDecoder({ leds: 3 }), colours = [0x80, 0x01, 0xFF, 0x12, 0x34, 0x56, 0, 0, 0xAA]
  for (const byte of colours) for (let k = 7; k >= 0; k--) strip.period(byte >> k & 1 ? 66 : 22, COUNTS, NS)
  assert.deepEqual([strip.frames, hex(strip.shown)], [0, '000000000000000000'])
  for (let k = 0; k < 201; k++) strip.period(0, COUNTS, NS)   // the pause KingSong's program leaves: 201 periods, 279.5 us
  assert.deepEqual([strip.frames, hex(strip.shown), strip.extra], [1, '8001ff12345600' + '00aa', 0])
  assert.deepEqual([strip.rgb(0), strip.rgb(1)], [[0x01, 0x80, 0xFF], [0x34, 0x12, 0x56]])
})

test('strip: a pause that is too short does not show the colours; bits past the last LED are lost and counted', () => {
  const strip = new StripDecoder({ leds: 1 })
  for (let k = 0; k < 24; k++) strip.period(66, COUNTS, NS)
  for (let k = 0; k < 190; k++) strip.period(0, COUNTS, NS)   // 264 us and a little: short of the 270 us set
  assert.equal(strip.frames, 0)
  for (let k = 0; k < 8; k++) strip.period(22, COUNTS, NS)    // more bits: they belong to a second LED, which is not there
  for (let k = 0; k < 201; k++) strip.period(0, COUNTS, NS)
  assert.deepEqual([strip.frames, hex(strip.shown), strip.extra], [1, 'ffffff', 8])
  for (let k = 0; k < 400; k++) strip.period(0, COUNTS, NS)   // a longer pause shows nothing new
  assert.equal(strip.frames, 1)
})

test('strip: a new frame starts from dark: an LED that gets only 0 bits goes out', () => {
  const strip = new StripDecoder({ leds: 2 })
  for (let k = 0; k < 48; k++) strip.period(66, COUNTS, NS)
  for (let k = 0; k < 201; k++) strip.period(0, COUNTS, NS)
  assert.equal(hex(strip.shown), 'ffffffffffff')
  for (let k = 0; k < 24; k++) strip.period(22, COUNTS, NS)   // only the first LED is sent, and dark
  for (let k = 0; k < 201; k++) strip.period(0, COUNTS, NS)
  assert.deepEqual([strip.frames, hex(strip.shown)], [2, '000000000000'])
})

test('strip: with the datasheet\'s own pause of more than 280 us, the program\'s 201 periods are not enough', () => {
  // What the docs say about the timing, checked here: 22 counts are 344 ns (inside 220 to 380), 66 counts are 1,031 ns
  // (just over the 1 us allowed for a 1), the low time after a 1 is 359 ns (under the 580 ns asked for), and the pause is
  // 201 periods of 89 counts plus the low end of the last bit: 279.5 us and 0.4 to 1 us
  assert.deepEqual([22 * NS, 66 * NS, (COUNTS - 66) * NS, 201 * COUNTS * NS].map(Math.round), [344, 1031, 359, 279_516])
  const strict = new StripDecoder({ leds: 1, pause: 280_001 })
  for (let k = 0; k < 24; k++) strict.period(66, COUNTS, NS)
  for (let k = 0; k < 201; k++) strict.period(0, COUNTS, NS)
  assert.equal(strict.frames, 0)
})

test('strip: the compare values of display program 1.13, recorded in Unicorn, give the program\'s own colours', () => {
  let coloured = 0
  for (const m of boot.moments) {
    const three = bytes(m.pulses.three), one = bytes(m.pulses.one)
    const strips = [0, 1, 2, 3].map(() => new StripDecoder({ leds: 80 }))
    // Two rounds, as the program sends them one after the other: the pause that shows a round is the start of the next
    for (let round = 0; round < 2; round++) {
      for (const v of one) strips[0].period(v, COUNTS, NS)
      for (let k = 0; k < three.length; k++) strips[1 + k % 3].period(three[k], COUNTS, NS)
    }
    strips.forEach((s, k) => {
      assert.deepEqual([m.time, k, hex(s.shown)], [m.time, k, m.colours[k]])
      assert.deepEqual([s.frames, s.extra], [1, 0])
    })
    coloured += m.colours.some(c => /[1-9a-f]/.test(c))
  }
  assert.ok(coloured >= 5)                                    // five of the six moments have lit strips
  const alarm = new StripDecoder({ leds: 80 }), m = boot.moments[4]
  for (let round = 0; round < 2; round++) for (const v of bytes(m.pulses.one)) alarm.period(v, COUNTS, NS)
  assert.deepEqual([m.time, alarm.rgb(0)], [10, [0x8A, 0, 0x04]])       // the third alarm: red
})
