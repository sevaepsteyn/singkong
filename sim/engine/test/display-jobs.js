// The long runs of KingSong's display programs that tests give to worker threads through test/versions.js. Each takes a
// display file's name and returns plain data. Not a test itself.
import { existsSync, readFileSync, readdirSync } from 'node:fs'
import { join } from 'node:path'
import { ROOT } from './versions.js'
import { display, HZ, PLAIN } from '../displaychip.js'
import { message } from '../display.js'

export const FIRMWARE = join(ROOT, 'firmware/display')
// The display files, oldest first: 1.04 to 1.13, with the "db" copy of 1.08
export const files = existsSync(FIRMWARE) ? readdirSync(FIRMWARE).filter(f => /^KS-S16DIS\w*_v\d+_id\d+\.bin$/.test(f)).sort((a, b) => version(a) - version(b) || a.localeCompare(b)) : []
export const skip = files.length !== 11 && 'needs the 11 display files'

// The version in a file's name, as 113 for 1.13
export function version(file) { return Number(file.match(/_v(\d+)_/)[1]) }

// A display file's bytes
export const image = file => readFileSync(join(FIRMWARE, file))

// A live-status message's 15 data bytes, as tools/display_model.py makes them
export function status({ screen = 2, speed = 0, battery = [80, 80], percent = true, charging = false, page = 0, error = 0, icons = 0, amps = 0, volts = 0, options = 1 } = {}) {
  return [1, screen, speed, battery[0] | (percent ? 0x80 : 0), battery[1] | (charging ? 0x80 : 0), page, error, 0, icons, amps, volts, 0, 7, options, 0]
}

// What the controller tells the display after power-on, by the time in seconds: the made-up story of tools/boot_display.py
export function story(t) {
  const o = { battery: [86, 84], options: 0 }
  if (t < 0.3) return null                                   // the controller is still starting itself
  if (t < 0.5) return status({ screen: 0, ...o })
  if (t < 0.52) return status({ screen: 1, ...o })
  if (t < 5) return status({ screen: 3, ...o })              // standing still
  if (t < 9) return status({ screen: 3, speed: Math.min(25, Math.floor((t - 5) * 12)), ...o })
  if (t < 10.5) return status({ screen: 3, speed: 45, icons: 0x10, ...o })      // at the third alarm speed
  return status({ screen: 9, ...o })                         // switching off
}

// Send one message to the display as an SPI master would, all 21 bytes at one moment: select low, a byte each way for
// each, select high. Returns the 21 bytes that came back
export function send(machine, data) {
  const { spi2, pinsB } = machine.parts
  pinsB.drive(12, 0); spi2.selected = true
  const back = message(data).map(byte => spi2.clocked(byte))
  spi2.selected = false; pinsB.drive(12, 1)
  return back
}

// The interrupts the program has switched on, as the chip numbers them
function switchedOn(machine) {
  const on = []
  for (let n = 0; n < 64; n++) if (machine.system.read(0xE000E100 + (n >> 5) * 4, 4) >>> (n & 31) & 1) on.push(n)
  return on
}

// D2: start a display file and let it run for 5 s with nothing on its wire. Returns what the chip was asked to do
export function started(file) {
  const machine = display(image(file)), { parts } = machine, word = (part, offset) => part.get(offset)
  let supply = null, half = null
  const began = process.cpuUsage().user
  for (let pass = 0; pass < 500; pass++) {
    machine.run(HZ / 200)
    if (supply === null && machine.supply()) supply = machine.seconds
    if (pass === 249) half = machine.taken.slice()
  }
  const cpu = (process.cpuUsage().user - began) / 1e6
  const inBlock = address => PLAIN.some(([first, size]) => address >= first && address < first + size)
  return {
    file, version: version(file), stopped: machine.stopped, seconds: machine.seconds, cpu, steps: machine.core.steps, supply,
    // How many times each handler started in the second half of the run, 2.5 s
    taken: Object.fromEntries([...machine.taken].map((n, i) => [i, n - half[i]]).filter(([, n]) => n)), on: switchedOn(machine),
    plain: [...machine.registers.values().keys()].filter(a => !inBlock(a)), answered: [...machine.registers.used],
    hz: parts.clocks.hz(), tick: machine.system.read(0xE000E014, 4), handlers: machine.core.vtor,
    timer1: [word(parts.timer1, 0x2C), word(parts.timer1, 0x28), word(parts.timer1, 0x0C), word(parts.timer1, 0x48), word(parts.timer1, 0x18), word(parts.timer1, 0x1C), word(parts.timer1, 0x20)],
    timer3: [word(parts.timer3, 0x2C), word(parts.timer3, 0x28), word(parts.timer3, 0x0C), word(parts.timer3, 0x1C), word(parts.timer3, 0x20)],
    timer2: [word(parts.timer2, 0x2C), word(parts.timer2, 0x28)], timer6: [word(parts.timer6, 0x2C), word(parts.timer6, 0x28)],
    spi: [word(parts.spi2, 0), word(parts.spi2, 4)], portA: [word(parts.pinsA, 0), word(parts.pinsA, 4)], portB: [word(parts.pinsB, 0), word(parts.pinsB, 4)],
    transfers: [1, 2, 4, 5, 6].map(n => [0, 4, 8, 12].map(k => word(parts.transfers, 8 + 20 * (n - 1) + k))),
    remap: machine.registers.word(0x40010004), refused: parts.flash.refused, underruns: parts.spi2.underruns,
    frames: machine.strips.map(s => s.frames), extra: machine.strips.map(s => s.extra), lit: machine.screen.rows().some(r => r),
  }
}

const SCREEN = 0x20001A54                                   // the program's own copy of the screen, 16 rows of 16 bits (1.13)
const hex = bytes => Array.from(bytes, b => b.toString(16).padStart(2, '0')).join('')

// D3: run a display file through the story for `seconds`, a message every 20 ms. Returns, for every 10 ms pass: the rows
// the LED drivers show, whether they equal the program's own copy, and what the four strips show; and the replies
export function told(file, seconds = 16) {
  const machine = display(image(file)), passes = [], replies = [], power = []
  let differ = 0, first = null
  for (let pass = 1; pass <= seconds * 100; pass++) {
    machine.run(HZ / 200)
    const t = machine.seconds
    if (pass % 2 === 0) { const data = story(t); if (data) replies.push(hex(send(machine, data))) }
    const rows = machine.screen.rows(), own = Array.from({ length: 16 }, (_, r) => machine.core.read16(SCREEN + 2 * r))
    const on = machine.supply()
    if (on !== (power.at(-1)?.[1] ?? false)) power.push([Math.round(t * 100) / 100, on])
    if (rows.some((r, k) => r !== own[k])) differ++
    if (first === null && on && rows.some(r => r)) first = Math.round(t * 100) / 100
    passes.push({ rows, strips: machine.strips.map(s => hex(s.shown)), lit: machine.screen.drivers.map(d => d.on), brightness: machine.screen.drivers.map(d => d.brightness) })
  }
  return { passes, replies: [...new Set(replies)], sent: replies.length, differ, first, power, stopped: machine.stopped,
    frames: machine.strips.map(s => s.frames), extra: machine.strips.map(s => s.extra), underruns: machine.parts.spi2.underruns }
}
