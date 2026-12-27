// KingSong's controller programs on the machine with the board's motion sensor connected: each program must start fully and
// read from the sensor what the sensor was given. The answers are read from the program's own variables, found by name in
// its table of named variables (analysis/controller/<version>/params.json).
// Needs the decrypted controller files.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { existsSync, readFileSync, readdirSync } from 'node:fs'
import { join, dirname } from 'node:path'
import { fileURLToPath } from 'node:url'
import { pick } from './versions.js'
import { controller } from '../controller.js'

const ROOT = join(dirname(fileURLToPath(import.meta.url)), '../../..'), FIRMWARE = join(ROOT, 'firmware/controller')
const files = existsSync(FIRMWARE) ? readdirSync(FIRMWARE).filter(f => f.endsWith('-decrypted.bin')).sort() : []
const skip = files.length !== 20 && 'needs the controller files'
const SECOND = 72_000_000, TASKS = 16 + 50
const PITCH = 10, ROLL = -5, RATES = [10, 20, 30]           // degrees, and degrees a second about the sensor's x, y and z
const radians = degrees => degrees * Math.PI / 180

// The folder of the analysis of one controller file: 2.48 has two
function analysis(file) {
  const [, model, number] = file.match(/KS-S16(\w+)_v(\d+)/)
  const version = `${number[0]}.${number.slice(1)}`
  return join(ROOT, 'analysis/controller', number === '248' ? `${version}-${model === 'PB' ? 'B' : 'db'}` : version)
}

// Start one controller file with a sensor of this kind, tilted, and run it for a while
function boot(file, kind, more = {}) {
  const machine = controller(readFileSync(join(FIRMWARE, file)), { sensor: kind, ...more })
  const named = Object.fromEntries(JSON.parse(readFileSync(join(analysis(file), 'params.json'))).map(r => [r.name, Number(r.address)]))
  const value = name => machine.core.read32(named[name]) | 0
  machine.sensor.accel = [Math.sin(radians(PITCH)), Math.sin(radians(ROLL)), Math.sqrt(1 - Math.sin(radians(PITCH)) ** 2 - Math.sin(radians(ROLL)) ** 2)]
  const sent = { pack3: [], pack4: [] }
  machine.parts.serial3.sent = byte => sent.pack3.push(byte); machine.parts.serial4.sent = byte => sent.pack4.push(byte)
  while (machine.clock.now < 1.5 * SECOND && !machine.stopped) machine.run(1_000_000)
  const still = { found: machine.core.read8(named.wmi_data), accel: ['mpu_accx', 'mpu_accy', 'mpu_accz'].map(value), pitch: value('pintch'), roll: value('fus_roll') }
  // then turn, for a tenth of a second
  machine.sensor.gyro = RATES
  const beats = machine.taken[TASKS], served = machine.parts.watchdog.served
  while (machine.clock.now < 1.6 * SECOND && !machine.stopped) machine.run(100_000)
  return { version: Number(file.match(/_v(\d+)/)[1]), machine, still, sent, rates: ['mpu_gyrox', 'mpu_gyroy', 'mpu_gyroz'].map(value),
           beats: machine.taken[TASKS] - beats, served: machine.parts.watchdog.served - served }
}

let boots
// the files that run: the newest, unless the KS_VERSIONS setting says otherwise (pick() in versions.js)
const all = () => boots ??= pick(files).map(file => boot(file, 'icm42688'))

test('every version finds the sensor and keeps running: the watchdog is served and the tasks get 2,000 beats a second', { skip }, () => {
  for (const b of all()) {
    assert.deepEqual([b.version, b.still.found, b.machine.stopped], [b.version, 0x47, null])
    assert.ok(Math.abs(b.beats - 200) <= 1 && b.served >= 1, `${b.version}: ${b.beats} beats and ${b.served} reloads in 0.1 s`)
  }
})

test('every version reads the pull of the earth from the sensor, 4096 for 1 g', { skip }, () => {
  const expected = [Math.sin(radians(PITCH)), Math.sin(radians(ROLL)), 0].map(g => g * 4096)
  expected[2] = Math.sqrt(4096 ** 2 - expected[0] ** 2 - expected[1] ** 2)
  for (const b of all()) for (let k = 0; k < 3; k++) assert.ok(Math.abs(b.still.accel[k] - expected[k]) <= 2, `${b.version}: ${b.still.accel} for ${expected}`)
})

test('every version works out the tilt it was given: forward from the sensor\'s x axis, sideways from its y axis, 4096 for 1 degree', { skip }, () => {
  // each angle is that of one axis above level, whatever the other is. The programs read a little low: 0.07 to 0.11 degrees at 10
  for (const b of all()) {
    assert.ok(Math.abs(b.still.pitch / 4096 - PITCH) < 0.15, `${b.version}: pitch ${b.still.pitch / 4096}`)
    assert.ok(Math.abs(b.still.roll / 4096 - ROLL) < 0.15, `${b.version}: roll ${b.still.roll / 4096}`)
  }
})

test('every version reads the turning rates, 65.5 for 1 degree a second, with x and y swapped and one of them turned round', { skip }, () => {
  const expected = [-RATES[1], RATES[0], RATES[2]].map(rate => rate * 65.5)
  for (const b of all()) for (let k = 0; k < 3; k++) assert.ok(Math.abs(b.rates[k] - expected[k]) <= 2, `${b.version}: ${b.rates} for ${expected}`)
})

test('every version asks both battery packs for their data, in text, after the 60 wake-up bytes', { skip }, () => {
  for (const b of all()) for (const name of ['pack3', 'pack4']) {
    const text = String.fromCharCode(...b.sent[name].slice(60)), first = text.slice(0, text.indexOf('\r') + 1)
    // the battery's message format: ~, version 25, address 01, 46, command 42 (measurements), length, data, checksum
    assert.equal(first, '~25014642E00201FD30\r', `${b.version} ${name}`)
    const sum = [...first.slice(1, -5)].reduce((a, c) => a + c.charCodeAt(0), 0)
    assert.equal(parseInt(first.slice(-5, -1), 16), -sum & 0xFFFF, `${b.version} ${name}: the checksum fits the text`)
  }
})

test('every version sets the clocks for 72 MHz from an 8 MHz crystal and starts the real-time clock on the slow crystal, counting seconds', { skip }, () => {
  for (const b of all()) {
    const { clocks, calendar } = b.machine.parts
    assert.deepEqual([b.version, clocks.hz(), clocks.busHz(1), clocks.busHz(2), clocks.converterHz(), clocks.calendarHz()], [b.version, 72_000_000, 36_000_000, 72_000_000, 12_000_000, 32_768])
    assert.equal(b.machine.registers.word(0x40006C04), 0x5050, `${b.version}: the mark that the real-time clock is set`)
    const before = calendar.read(calendar.base + 0x1C, 4)
    b.machine.clock.advance(b.machine.clock.now + 3 * SECOND)
    assert.equal(calendar.read(calendar.base + 0x1C, 4) - before, 3, `${b.version}`)
  }
})

test('the older kind of sensor gives the newest version the same readings', { skip }, () => {
  const older = boot(files.at(-1), 'mpu6500'), newer = all().at(-1)
  assert.equal(older.still.found, 0x70)
  assert.deepEqual([older.still.accel, older.rates], [newer.still.accel, newer.rates])
  assert.ok(Math.abs(older.still.pitch - newer.still.pitch) <= 8 && Math.abs(older.still.roll - newer.still.roll) <= 8)
})
