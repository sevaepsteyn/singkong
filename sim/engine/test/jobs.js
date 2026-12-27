// The long runs that tests give to worker threads through test/versions.js: each takes a controller file and returns plain data.
import { createHash } from 'node:crypto'
import { existsSync, mkdirSync, readFileSync, writeFileSync } from 'node:fs'
import { tmpdir } from 'node:os'
import { join, dirname } from 'node:path'
import { fileURLToPath } from 'node:url'
import { names, value, image, version } from './versions.js'
import { Board, factory } from '../board.js'
import { Motor, Battery, S16 } from '../motor.js'
import { Drive, FreeWheel, Roller } from '../drive.js'
import { Wheel, RIDDEN } from '../wheel.js'
import { Pack, connect } from '../pack.js'
import { Display, connect as show } from '../display.js'
import { Charger } from '../charger.js'
import { translate } from '../translate.js'
import { build } from '../core.js'

// The flash of a wheel that has been through the factory step, and what happened in it. It takes 12 s of the wheel's time,
// so it is kept in the computer's temporary folder, under a name made from the controller file and every engine file the board is
// built on: a change to either makes it again
const ENGINE = dirname(dirname(fileURLToPath(import.meta.url)))
let engineHash
// The engine files that this one is built on: itself and, in turn, every file it imports
function needed(file, found = []) {
  if (found.includes(file)) return found
  found.push(file)
  for (const [, other] of readFileSync(join(ENGINE, file), 'utf8').matchAll(/from '\.\/([\w.-]+\.js)'/g)) needed(other, found)
  return found
}
export function prepared(file, serial = '') {
  engineHash ??= needed('board.js').sort().reduce((h, f) => h.update(readFileSync(join(ENGINE, f))), createHash('sha256')).digest('hex')
  const bytes = image(file), key = createHash('sha256').update(engineHash).update(serial).update(bytes).digest('hex').slice(0, 24)
  const folder = join(tmpdir(), 'kingsong-sim'), path = join(folder, `${key}.bin`), facts = join(folder, `${key}.json`)
  if (existsSync(path) && existsSync(facts)) return { flash: new Uint8Array(readFileSync(path)), ...JSON.parse(readFileSync(facts)) }
  const made = factory(bytes, serial ? { serial } : {})
  mkdirSync(folder, { recursive: true }); writeFileSync(path, made.flash); writeFileSync(facts, JSON.stringify({ held: made.held, off: made.off }))
  return made
}

// A new chip's first life, then a second power-on, upright and standing still
export function ready(file) {
  const named = names(file), made = prepared(file)
  const board = new Board(made.flash)
  board.hall(1, 0, 1)
  board.button(true); board.run(1.5); board.button(false); board.run(2.5)
  const { timer1 } = board.machine.parts
  return { version: version(file), off: made.off, held: made.held, motionstep: value(board.machine, named, 'motionstep'),
           warnings: value(board.machine, named, 'allwarnbit') >>> 0, powered: board.powered, drives: [1, 2, 3].map(n => timer1.drives(n)) }
}

// A wheel held in the air with the motor and battery connected, switched on, then tilted 2 degrees forward.
// Returns what the models say next to what the program's own variables say, at three moments
export function lifted(file) {
  const named = names(file), board = new Board(prepared(file).flash), v = name => value(board.machine, named, name)
  const load = new FreeWheel({ inertia: 0.5 }), motor = new Motor(S16.motor), battery = new Battery(S16.battery)
  const drive = new Drive(board, { motor, battery, load })
  const q = () => { const [a, b] = motor.vector(); return b * Math.cos(motor.angle) - a * Math.sin(motor.angle) }
  const degrees = x => ((x % 360) + 540) % 360 - 180
  const now = () => ({ time: board.time, motionstep: v('motionstep'), warnings: v('allwarnbit') >>> 0,
    volts: drive.volts, itsVolts: v('TotalVoltage') / 100, kmh: load.speed * S16.radius * 3.6, itsKmh: v('VehicleSpeed') / 1000,
    amps: drive.current, itsAmps: v('BusCurrent') / 100, torque: drive.torque, quarter: q(), drive: v('VQ') << 16 >> 16,
    angleError: degrees((v('eangle') << 16 >> 16) / 182 - (motor.angle * 180 / Math.PI - 90)), hallErrors: v('hall_err') })
  board.button(true); board.run(1.5); board.button(false); board.run(2.5)
  const still = now()
  // on a roller at three speeds: what the program makes of each, and the worst disagreement about the rotor's angle
  const roller = new Roller(), rolled = []
  drive.load = roller
  for (const kmh of [10, 30, 50]) {
    roller.speed = kmh / 3.6 / S16.radius; board.run(1)
    const errors = []
    for (let i = 0; i < 25; i++) { board.run(0.01); errors.push(Math.abs(now().angleError)) }
    // one sample may fall in the moment between a Hall edge and the program's next look at it
    const worst = errors.sort((x, y) => x - y).at(-2)
    rolled.push({ kmh, its: v('VehicleSpeed') / 1000, worst, hallErrors: v('hall_err'), drive: v('VQ') << 16 >> 16, generated: v('RsSpeedVq'), volts: drive.volts, itsVolts: v('TotalVoltage') / 100, amps: drive.current, itsAmps: v('BusCurrent') / 100 })
  }
  roller.speed = 0; board.run(0.4); drive.load = load
  // then free in the air, with the sensor turned 2 degrees forward at 20 degrees a second
  for (let i = 1; i <= 10; i++) { const r = 0.2 * i * Math.PI / 180; board.sensor.accel = [Math.sin(r), 0, Math.cos(r)]; board.sensor.gyro = [0, -20, 0]; board.run(0.01) }
  board.sensor.gyro = [0, 0, 0]
  board.run(0.05); const speeding = now()
  board.run(1.6)
  // near its highest speed the motor's current jumps for a moment, by 10 A or more in one to two of every hundred moments
  // (2.38, 2.55): of nine moments, the one with the voltage in the middle
  const tops = Array.from({ length: 9 }, () => { board.run(0.0013); return now() }).sort((a, b) => a.volts - b.volts)
  return { version: version(file), still, rolled, speeding, top: tops[4] }
}

// A rider on the wheel, forwards and backwards only. Held upright while it is switched on, let go, then the rider leans
// 2 degrees forward for 3 s and 3 degrees back for 3 s. Returns the state at the end of each part and the worst pitch.
// shape: the wheel's values, for a rider other than RIDDEN's
export function ridden(file, shape) {
  const named = names(file), board = new Board(prepared(file).flash), v = name => value(board.machine, named, name)
  const wheel = new Wheel(shape ?? RIDDEN), drive = new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel })
  const degrees = 180 / Math.PI
  let worst = 0
  const now = () => ({ time: board.time, motionstep: v('motionstep'), warnings: v('allwarnbit') >>> 0, pitch: wheel.pitch * degrees, itsPitch: v('pintch') / 4096,
    kmh: wheel.velocity * 3.6, itsKmh: v('VehicleSpeed') / 1000,
    estimate: (v('VQ') << 16 >> 16) * v('IQCurrent') / (v('IbusRateRT') * 100) / 100, metres: wheel.position, amps: drive.current, torque: drive.torque, volts: drive.volts, fallen: wheel.fallen, worst })
  // run for some seconds while the rider's lean moves evenly to a new angle [degrees] in the first half second
  const lean = (to, seconds) => {
    const from = wheel.lean, parts = Math.round(seconds / 0.025)
    for (let i = 1; i <= parts; i++) {
      wheel.lean = from + (to / degrees - from) * Math.min(1, i / 20); board.run(0.025)
      worst = Math.max(worst, Math.abs(wheel.pitch * degrees))
    }
  }
  wheel.held = true
  board.button(true); board.run(1.5); board.button(false); board.run(2.5)
  const held = now()
  wheel.held = false; lean(0, 1); const standing = now()
  lean(2, 3); const forward = now()
  lean(-3, 3); const slowed = now()
  return { version: version(file), held, standing, forward, slowed }
}

// A rider who leans 6 degrees forward and keeps leaning, for 16 s: the wheel passes its speed limit and tilts its pedals
// back. Returns what happened, as seen from outside (the shell's pitch) and, where the version names it, in the program's
// own tilt-back angle
export function tiltback(file) {
  const named = names(file), board = new Board(prepared(file).flash), v = name => value(board.machine, named, name)
  const wheel = new Wheel(RIDDEN)
  new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel })
  const degrees = 180 / Math.PI, own = 'agoffset_splmt' in named
  wheel.held = true
  board.button(true); board.run(1.5); board.button(false); board.run(2.5)
  wheel.held = false
  const out = { version: version(file), limit: v('LimitSpeed') / 1000, own, peak: -90, peakAt: 0, first: null, top: 0, lowest: 90, tiltBelow: 0, fastest: 0, warnings: 0 }
  let before = 0, passed = false
  for (let i = 1; i <= 320; i++) {
    wheel.lean = Math.min(6, i * 0.3) / degrees; board.run(0.05)
    const pitch = wheel.pitch * degrees, kmh = wheel.velocity * 3.6, its = v('VehicleSpeed') / 1000
    if (pitch > out.peak && out.first === null) { out.peak = pitch; out.peakAt = its }
    if (out.first === null && pitch < out.peak - 1) out.first = its
    out.top = Math.max(out.top, kmh); out.lowest = Math.min(out.lowest, pitch); out.warnings |= v('allwarnbit')
    if (own) {
      const tilt = v('agoffset_splmt') / 4096
      if (its >= 24) passed = true
      if (!passed) out.tiltBelow = Math.max(out.tiltBelow, tilt)                 // before the wheel first reaches 24 km/h
      if (its > 30) out.fastest = Math.max(out.fastest, (tilt - before) / 0.05)
      before = tilt
    }
    if (wheel.fallen) break
  }
  return { ...out, warnings: out.warnings >>> 0, fallen: wheel.fallen, kmh: wheel.velocity * 3.6, pitch: wheel.pitch * degrees, motionstep: v('motionstep') }
}

// On a bench, the wheel against a very heavy flywheel, turned by hand. First life: switched on tilted 15 degrees, brought
// level in steps until the program starts balancing, then tipped forward until it cuts the motor. Second life: the
// battery's voltage raised past 95 V
export function bench(file) {
  const named = names(file), degrees = 180 / Math.PI
  const life = () => {
    const board = new Board(prepared(file).flash), battery = new Battery(S16.battery)
    new Drive(board, { motor: new Motor(S16.motor), battery, load: new FreeWheel({ inertia: 200 }) })
    const t1 = board.machine.parts.timer1
    return { board, battery, v: name => value(board.machine, named, name), driven: () => t1.drives(1) && t1.drives(2) && t1.drives(3) }
  }
  // tilting
  let { board, v, driven } = life(), pitch = 15
  const set = () => { board.sensor.accel = [Math.sin(pitch / degrees), 0, Math.cos(pitch / degrees)] }
  // turn the wheel to a pitch [degrees] at a rate [degrees a second], with the sensor showing the turning; `each` runs every 10 ms
  const turn = (to, rate, each) => {
    const way = Math.sign(to - pitch); board.sensor.gyro = [0, -way * rate, 0]
    while ((to - pitch) * way > 1e-9) { pitch += way * rate * 0.01; set(); board.run(0.01); each?.() }
    board.sensor.gyro = [0, 0, 0]; pitch = to; set()
  }
  set(); board.button(true); board.run(1.5); board.button(false); board.run(2.5)
  const tilted = { motionstep: v('motionstep'), driven: driven() }
  let startedAt = null
  for (let to = 14.5; to >= 5 && startedAt === null; to -= 0.5) { turn(to, 5); board.run(0.6); if (v('motionstep') !== 2) startedAt = to }
  turn(0, 30); board.run(1.5)
  const level = { motionstep: v('motionstep'), driven: driven() }
  let cutAt = null
  turn(56, 30, () => { if (cutAt === null && !driven()) cutAt = pitch })
  const tipped = { motionstep: v('motionstep'), driven: driven(), itsPitch: v('pintch') / 4096 }
  // too many volts
  const second = life()
  second.board.button(true); second.board.run(1.5); second.board.button(false); second.board.run(2.5)
  second.battery.full = 94 / 20; second.board.run(2)
  const at94 = { motionstep: second.v('motionstep'), volts: second.v('TotalVoltage') / 100 }
  second.battery.full = 96.5 / 20; second.board.run(2)
  const at96 = { motionstep: second.v('motionstep'), volts: second.v('TotalVoltage') / 100 }
  return { version: version(file), tilted, startedAt, level, cutAt, tipped, at94, at96 }
}

// A ride with a turn and a fall to the side: up to speed, 15 degrees of lean to the right for 4 s, straight again, then
// the rider stops balancing and everything falls over to the right
export function turned(file) {
  const named = names(file), board = new Board(prepared(file).flash), v = name => value(board.machine, named, name)
  const wheel = new Wheel(RIDDEN), t1 = board.machine.parts.timer1, degrees = 180 / Math.PI
  new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel })
  const driven = () => t1.drives(1) && t1.drives(2) && t1.drives(3)
  const now = () => ({ motionstep: v('motionstep'), warnings: v('allwarnbit') >>> 0, driven: driven(), kmh: wheel.velocity * 3.6, roll: wheel.roll * degrees, itsRoll: v('fus_roll') / 4096,
    heading: wheel.heading * degrees, place: [...wheel.place], fallen: wheel.fallen })
  wheel.held = true; board.button(true); board.run(1.5); board.button(false); board.run(2.5); wheel.held = false
  wheel.lean = 4 / degrees; board.run(5); wheel.lean = 0.5 / degrees; board.run(1)
  const straight = now()
  // in the turn the heading should grow by the banked-turn formula; add it up from the model's own speed and lean
  let expected = 0
  wheel.tip = 15 / degrees
  for (let i = 0; i < 80; i++) { board.run(0.05); expected += 9.81 * Math.tan(wheel.roll) * wheel.velocity / (wheel.velocity ** 2 + wheel.slow ** 2) * 0.05 * degrees }
  const turning = { ...now(), expected }
  wheel.tip = 0; board.run(1.5)
  const after = now()
  wheel.balancing = false; wheel.roll = 0.02
  let cutAt = null
  for (let i = 0; i < 300 && !wheel.fallen; i++) { board.run(0.01); if (cutAt === null && !driven()) cutAt = wheel.roll * degrees }
  board.run(0.5)
  return { version: version(file), straight, turning, after, cutAt, lying: now() }
}

// On a roller at a set speed, the wheel is leaned over to one side at 30 degrees a second until the program cuts the motor.
// Returns the lean at the cut for walking pace to the right and to the left, and for 20 km/h to the right
export function tipped(file) {
  const named = names(file), degrees = 180 / Math.PI
  const once = (kmh, side) => {
    const board = new Board(prepared(file).flash), roller = new Roller(), t1 = board.machine.parts.timer1
    new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: roller })
    board.button(true); board.run(1.5); board.button(false); board.run(2.5)
    roller.speed = kmh / 3.6 / S16.radius; board.run(1)
    board.sensor.gyro = [-side * 30, 0, 0]
    for (let roll = 0.3; roll < 85; roll += 0.3) {
      board.sensor.accel = [0, -side * Math.sin(roll / degrees), Math.cos(roll / degrees)]; board.run(0.01)
      if (!(t1.drives(1) && t1.drives(2) && t1.drives(3))) return { cutAt: roll, itsRoll: value(board.machine, named, 'fus_roll') / 4096, motionstep: value(board.machine, named, 'motionstep') }
    }
    return { cutAt: null }
  }
  return { version: version(file), slowRight: once(3, 1), slowLeft: once(3, -1), fast: once(20, 1) }
}

// Standing switched on with a healthy battery pack answering on each of the two lines, once for each fault in `faults`
// ([name, line]): the pack on that line starts reporting it after 4 s. Returns the program's state before and 4 s after,
// and how often each request came in on each line
export function packed(file, faults) {
  faults ??= [['pack voltage low', 4], ['hot while discharging', 3], ['cell voltage high', 3]]
  const named = names(file)
  const once = (fault, line) => {
    const board = new Board(prepared(file).flash), v = name => value(board.machine, named, name)
    const packs = { 3: connect(board, 3, new Pack()), 4: connect(board, 4, new Pack()) }
    const now = () => ({ motionstep: v('motionstep'), warnings: v('allwarnbit') >>> 0 })
    board.hall(1, 0, 1); board.button(true); board.run(1.5); board.button(false); board.run(2.5)
    const before = now()
    if (fault) packs[line].faults.add(fault)
    board.run(4)
    return { fault, line, before, after: now(), asked: [3, 4].map(n => Object.fromEntries([...packs[n].asked].map(([c, count]) => [c.toString(16).toUpperCase(), count]))) }
  }
  return { version: version(file), faults: faults.map(([fault, line]) => once(fault, line)) }
}

// The first 1.3 s after switching on with nobody on the battery lines: every byte each line sends and when its last bit
// left [cycles], and each change of the line's speed as [seconds, cycles for one byte]
export function lineSpeeds(file) {
  const board = new Board(prepared(file).flash), lines = {}
  for (const name of ['serial3', 'serial4']) {
    const line = lines[name] = { sent: [], speeds: [] }
    board.machine.parts[name].sent = byte => line.sent.push([board.machine.clock.now, byte])
  }
  board.hall(1, 0, 1); board.button(true)
  for (let i = 1; i <= 130; i++) {
    board.run(0.01)
    for (const name in lines) { const now = board.machine.parts[name].byteTime, { speeds } = lines[name]; if (now !== (speeds.at(-1)?.[1] ?? 0)) speeds.push([i / 100, now]) }
  }
  return { version: version(file), lines }
}

// Standing switched on with a display answering, in music mode so that its answer is easy to tell. Returns the program's
// state, what the display was told, and whether the display's answer (10 bytes and their sum) lies in the program's memory
export function shown(file) {
  const named = names(file), board = new Board(prepared(file).flash), v = name => value(board.machine, named, name), core = board.machine.core
  const display = show(board, new Display()); display.music = true
  board.hall(1, 0, 1); board.button(true); board.run(1.5); board.button(false)
  const kinds = new Set(), screens = new Set()
  for (let i = 0; i < 80; i++) { board.run(0.05); if (display.last) { kinds.add(display.last[0]); if (display.status) screens.add(display.status.screen) } }
  const answer = [1, 0, 0, 0, 0, 0, 0, 7, 0, 0xC8, 0xD0, 0]
  let found = null
  for (let a = 0x20000000; a < 0x20010000 && found === null; a++) if (answer.every((b, k) => core.read8(a + k) === b)) found = a
  return { version: version(file), motionstep: v('motionstep'), warnings: v('allwarnbit') >>> 0, messages: display.messages, kinds: [...kinds], screens: [...screens],
           status: display.status, found, time: board.time }
}

// The whole wheel: motor, battery, rider, a pack on each battery line and the display. The rider leans 2 degrees forward
// for 4 s. The packs report the battery model's current, half each, so the display's ampere figure can be checked.
// Returns the model's state next to what the display was told
export function equipped(file) {
  const named = names(file), board = new Board(prepared(file).flash), v = name => value(board.machine, named, name)
  const wheel = new Wheel(RIDDEN), drive = new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel })
  const packs = [3, 4].map(line => connect(board, line, new Pack())), display = show(board, new Display())
  wheel.held = true; board.button(true); board.run(1.5); board.button(false); board.run(2.5); wheel.held = false
  wheel.lean = 2 * Math.PI / 180
  for (let i = 0; i < 80; i++) { board.run(0.05); for (const pack of packs) pack.amps = drive.current / 2 }
  return { version: version(file), motionstep: v('motionstep'), warnings: v('allwarnbit') >>> 0, fallen: wheel.fallen, kmh: wheel.velocity * 3.6, volts: drive.volts, amps: drive.current,
           shown: display.status, messages: display.messages, asked: packs.map(pack => pack.asked.get(0x42) ?? 0) }
}

// The phone's message that sets the charge limit in percent: command 8A, sub-command 9 (2.55, read at 08010a28)
const chargeLimit = percent => [0xAA, 0x55, 9, 0, percent, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x8A, 0x14, 0x5A, 0x5A]

// A wheel with a charger, a display and two packs that report the battery model's state, as the page has them.
// how: on (switched on with the button first, standing with a rider; else the charger alone wakes the board),
// level (the battery's charge at the start, 0 to 1), amps and volts (the charger's), full (volts of a full cell, to make a
// battery that stands too high), plug and unplug (seconds from the start; plug 0 means before power-on), seconds,
// faults (names of pack.js that pack 1 reports), limit (the charge limit in percent, sent as the phone does at 1 s).
// Returns when things happened, in seconds from the start, and how it stood at the end. tells: each change of the
// charging flag in what the display is told, as [time, flag]. blocked: each change of pin C1, as [time, level]
export function charged(file, how = {}) {
  const { on = false, level = 0.5, amps = 5, volts = 84, full = 4.2, plug = 0, unplug = null, seconds = 8, faults = [], limit = null } = how
  const board = new Board(prepared(file).flash), wheel = new Wheel(RIDDEN), battery = new Battery({ ...S16.battery, full })
  battery.charge = level
  const charger = new Charger({ volts, amps }), drive = new Drive(board, { motor: new Motor(S16.motor), battery, load: wheel, charger })
  const packs = [3, 4].map(line => connect(board, line, new Pack())), display = show(board, new Display())
  for (const name of faults) packs[0].faults.add(name)
  const { pinsC, pinsA, timer1 } = board.machine.parts
  const seen = { tells: [], held: null, released: null, error: null, errors: [], blocked: [], flowed: 0, most: 0, beeps: 0, voices: [] }
  pinsC.watch(1, value => seen.blocked.push([Math.round(board.time * 100) / 100, value]))
  pinsA.watch(12, value => { if (value === 1) seen.held ??= board.time; else if (seen.held !== null) seen.released ??= board.time })
  board.machine.parts.pinsB.watch(8, value => { if (value === 1) seen.beeps++ })
  wheel.held = true
  if (plug === 0) charger.plugged = true
  let sent = false
  for (let step = 0; step < Math.round(seconds / 0.02); step++) {
    const time = step * 0.02
    if (on) { board.button(time < 1.5); if (time >= 4) wheel.held = false }
    if (plug > 0 && time >= plug) charger.plugged = true
    if (unplug !== null && time >= unplug) charger.plugged = false
    if (limit !== null && !sent && time >= 1 + (on ? 4 : 2)) { board.phone(chargeLimit(limit)); sent = true }
    board.run(0.02)
    for (const pack of packs) pack.reads(drive.volts, (drive.current - drive.charging) / 2, battery.charge)
    const status = display.status
    if (status && status.charging !== (seen.tells.at(-1)?.[1] ?? false)) seen.tells.push([Math.round(board.time * 100) / 100, status.charging])
    if (status?.error) { seen.error ??= board.time; if (!seen.errors.includes(status.error)) seen.errors.push(status.error) }
    if (status?.voice && seen.voices.at(-1) !== status.voice) seen.voices.push(status.voice)
    if (drive.charging > 0) { seen.flowed += 0.02; seen.most = Math.max(seen.most, drive.charging) }
  }
  const round = v => v === null ? null : Math.round(v * 100) / 100
  return { version: version(file), tells: seen.tells, held: round(seen.held), released: round(seen.released), error: round(seen.error), errors: seen.errors,
    blocked: seen.blocked, flowed: round(seen.flowed), most: seen.most, beeps: seen.beeps, voices: seen.voices, amps: drive.charging, charge: battery.charge, volts: drive.volts,
    powered: board.powered, drives: timer1.drives(1) && timer1.drives(2) && timer1.drives(3), fallen: wheel.fallen, shown: display.status, stopped: board.machine.stopped,
    asked: packs.map(pack => Object.fromEntries([...pack.asked].map(([command, count]) => [command.toString(16).toUpperCase(), count]))) }
}

// The phone's message that sets the three speed alarms and the speed limit [km/h]: command 85, with the speed password
const speeds = (alarm1, alarm2, alarm3, limit, password = '123456') =>
  [0xAA, 0x55, alarm1, 0, alarm2, 0, alarm3, 0, limit, 0, ...[...password].map(c => c.charCodeAt(0)), 0x85, 0x14, 0x5A, 0x5A]

// A ride for the limits and the warnings. A rider leans forward and keeps leaning, with a display connected.
// how: serial (a serial number other than the usual one), limit (set alarms to limit - 2, - 1 and limit, and the speed
// limit, from the phone), beeps (true: the phone turns the voice off, so that the program beeps), charge (the battery's,
// 0 to 1), drop ({ at: seconds into the ride, volts }: the battery falls to this voltage), lean [degrees], seconds.
// Returns the program's limits, each beep (a rise of pin B8) and each new voice number sent to the display with the
// program's speed at that moment, where the pedals began to come back, and when forced tilt-back began
export function limited(file, how) {
  const named = names(file), board = new Board(prepared(file, how.serial).flash), v = name => value(board.machine, named, name)
  const wheel = new Wheel(RIDDEN), battery = new Battery(S16.battery), degrees = 180 / Math.PI
  battery.charge = how.charge ?? 1
  const drive = new Drive(board, { motor: new Motor(S16.motor), battery, load: wheel }), display = show(board, new Display())
  const its = () => Math.abs(v('VehicleSpeed')) / 1000
  const beeps = [], voices = []
  board.machine.parts.pinsB.watch(8, level => { if (level === 1) beeps.push([board.time, its()]) })
  wheel.held = true; board.button(true); board.run(1.5); board.button(false); board.run(2.5)
  if (how.limit) { board.phone(speeds(how.limit - 2, how.limit - 1, how.limit, how.limit)); board.run(0.5) }
  if (how.beeps) { board.phone([0xAA, 0x55, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x73, 0x14, 0x5A, 0x5A]); board.run(0.5) }
  const start = board.time, startBeeps = beeps.length
  const out = { version: version(file), limit: v('LimitSpeed') / 1000, lowered: v('g_winespeed_lv') / 1000, itsVolts: v('TotalVoltage') / 100,
                peak: -90, peakAt: 0, first: null, top: 0, forcedAt: null, forcedAfter: null, warnings: 0 }
  wheel.held = false
  let voice = 0
  for (let i = 1; i <= how.seconds * 20 && !wheel.fallen; i++) {
    if (how.drop && i === Math.round(how.drop.at * 20)) { battery.empty = how.drop.volts / battery.cells; battery.charge = 0 }
    wheel.lean = Math.min(how.lean, i * 0.3) / degrees; board.run(0.05)
    const pitch = wheel.pitch * degrees, speed = its()
    if (pitch > out.peak && out.first === null) { out.peak = pitch; out.peakAt = speed }
    if (out.first === null && pitch < out.peak - 1) out.first = speed
    out.top = Math.max(out.top, wheel.velocity * 3.6); out.warnings |= v('allwarnbit')
    if (out.forcedAt === null && v('motionstep') === 7) { out.forcedAt = speed; out.forcedAfter = board.time - start }
    const number = display.status ? display.last[7] & 0x7F : 0
    if (number !== voice) { voice = number; if (number) voices.push([number, speed]) }
  }
  return { ...out, warnings: out.warnings >>> 0, startBeeps, beeps: beeps.slice(startBeeps).map(([t, speed]) => [t - start, speed]), voices,
           endLimit: v('LimitSpeed') / 1000, endLowered: v('g_winespeed_lv') / 1000, endVolts: v('TotalVoltage') / 100, volts: drive.volts,
           fallen: wheel.fallen, kmh: wheel.velocity * 3.6, motionstep: v('motionstep') }
}

// The translated functions against step(), on a program as it runs: wherever the processor comes to an address in flash,
// outside a conditional group, the function made from there is run on a copy of the processor's state and step() is run
// as many times on another; the two must end the same. A function that reaches a register is not compared: its effect
// cannot be undone. Each address is tried up to `times` times, over `steps` instructions. Returns how many were
// compared and the first difference, if any
function compared(board, steps, times, done) {
  const core = board.machine.core, bus = board.machine.bus, seen = new Map(), made = new Map(), reached = new Error('a register')
  const text = state => JSON.stringify({ ...state, ram: null })
  for (let i = 0; i < steps; i++) {
    const pc = core.r[15], tried = seen.get(pc) ?? 0
    if (core.it === 0 && pc >>> 19 === 0x8000000 >>> 19 && tried < times) {
      seen.set(pc, tried + 1)
      if (!made.has(pc)) { const found = translate(core.flash, pc); made.set(pc, found && { ...found, run: build(found.source) }) }
      const found = made.get(pc)
      if (found) {
        const before = core.state(), { watch, flashGuard, masked } = core, { read, write } = bus, limit = found.fits + (i * 7) % 40
        core.watch = null; core.masked = i & 1 ? null : () => false
        bus.read = bus.write = core.flashGuard = () => { throw reached }
        let count = 0, after = null
        try { count = found.run(core, core.r, core.ram, core.flash, limit); after = core.state() } catch (e) { if (e !== reached) throw e }
        core.restore(before)
        if (after) {
          for (let k = 0; k < count; k++) { core.step(); if (core.attention && k + 1 < count) break }
          const wanted = core.state()
          if (count > limit || text(wanted) !== text(after) || wanted.ram.some((byte, a) => byte !== after.ram[a])) {
            return { ...done, different: { pc: pc.toString(16), count, limit, source: found.source, step: text(wanted), function: text(after) } }
          }
          done.compared++
        }
        core.restore(before); core.watch = watch; core.flashGuard = flashGuard; core.masked = masked; bus.read = read; bus.write = write
      }
    }
    board.machine.run(1)
  }
  return done
}

// compared() over a new chip's first second, and over a ride with a rider who leans forward and back
export function translated(file) {
  const done = { version: version(file), compared: 0, different: null }
  const fresh = new Board(image(file))
  fresh.hall(1, 0, 1); fresh.button(true)
  if (compared(fresh, 1_500_000, 12, done).different) return done
  const board = new Board(prepared(file).flash), wheel = new Wheel(RIDDEN)
  new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel })
  wheel.held = true; board.button(true); board.run(1.5); board.button(false); board.run(2.5); wheel.held = false
  wheel.lean = 3 * Math.PI / 180; compared(board, 1_000_000, 12, done)
  if (!done.different) { wheel.lean = -3 * Math.PI / 180; compared(board, 500_000, 12, done) }
  return done
}

// The same ride twice, as the browser's worker sets it up: once with what makes it fast (translated functions, and no
// stop for a change of interrupt mask that changes nothing) and once with step() alone and a stop at every such change.
// Returns a hash of the processor's state and what the wheel did, for each, at several moments
export function bothWays(file) {
  const ride = translating => {
    const board = new Board(prepared(file).flash), wheel = new Wheel(RIDDEN), core = board.machine.core, moments = []
    core.translating = translating; core.hot = 50
    if (!translating) core.masked = null                    // and stop at every change of interrupt mask, as the machine did before
    show(board, new Display({}))
    for (const line of [3, 4]) connect(board, line, new Pack({}))
    const drive = new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel })
    const moment = () => {
      // `attention` is left out: it only says whether the last instruction of the run asked the machine to look, and the
      // machine clears it before it sets the processor running again
      const state = core.state(), hash = createHash('sha256').update(state.ram).update(JSON.stringify({ ...state, ram: null, attention: null })).digest('hex')
      moments.push({ hash, clock: board.machine.clock.now, taken: [...board.machine.taken].join(), metres: wheel.position, pitch: wheel.pitch, amps: drive.current })
    }
    wheel.held = true; board.button(true); board.run(1.5); board.button(false); board.run(2.5); wheel.held = false; moment()
    for (const lean of [3, -3]) { wheel.lean = lean * Math.PI / 180; for (let i = 0; i < 25; i++) board.run(0.02); moment() }
    return { moments, translated: core.translated }
  }
  return { version: version(file), with: ride(true), without: ride(false) }
}

// Standing switched on with a display, the power button pressed briefly four times, with the light sensor at half and then
// nearly dark. Returns the headlight's brightness and the voice message after switching on and after each press
export function lit(file) {
  const board = new Board(prepared(file).flash), display = show(board, new Display())
  board.hall(1, 0, 1); board.button(true); board.run(1.5); board.button(false); board.run(3)
  const seen = [{ light: board.headlight, voice: 0 }]
  for (let k = 0; k < 4; k++) {
    board.button(true); board.run(0.2); board.button(false)
    let voice = 0
    for (let i = 0; i < 30; i++) { board.run(0.05); voice ||= display.status?.voice ?? 0 }
    seen.push({ light: board.headlight, voice })
  }
  board.daylight(0.05); board.run(3)
  return { version: version(file), seen, dark: board.headlight, powered: board.powered }
}

// Switched on, balancing, and then switched off with the button, twice from the same flash. Once as it is: what runs after the
// power has gone. And once with a chip that keeps its power, to see what the program would still have done
export function switchedOff(file) {
  const flash = prepared(file).flash
  const life = keeps => {
    const board = new Board(flash), { machine } = board, { timer1 } = machine.parts, wheel = new Wheel(RIDDEN)
    const drive = new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel }), cut = machine.cut.bind(machine)
    let gone = null                                  // what there was at the moment the power went
    machine.cut = () => { gone ??= { time: board.time, flash: board.flash(), driven: timer1.drives(1), busy: machine.parts.flash.get(0x0C) & 1 }; if (!keeps) cut() }
    wheel.held = true; board.button(true); board.run(1.5); board.button(false); board.run(2.5)
    const on = { powered: board.powered, driven: timer1.drives(1), off: board.off }
    board.button(true); board.run(3); const pressed = { powered: board.powered, off: board.off }; board.button(false)
    while (!gone && board.time < 20) board.run(0.01)
    return { board, machine, wheel, drive, on, pressed, gone }
  }
  const a = life(false), core = a.machine.core, before = { pc: core.r[15], taken: a.machine.taken.join(), time: a.board.time, ram: core.state().ram }
  a.wheel.held = false; a.wheel.velocity = 1; a.board.run(2)                      // nobody holds the wheel now: it falls over by itself
  const same = (x, y) => Buffer.from(x).equals(Buffer.from(y))
  const after = { still: core.r[15] === before.pc && a.machine.taken.join() === before.taken && same(core.state().ram, before.ram),
    passed: a.board.time - before.time, fallen: a.wheel.fallen, flash: same(a.board.flash(), a.gone.flash), off: a.board.off }
  // again from its flash
  const next = new Board(a.board.flash()); next.button(true); next.run(1.5); next.button(false); next.run(1)
  // the chip that keeps its power: does it hold the power again, drive, or write to flash in the next 3 s?
  const b = life(true); let held = 0, drove = 0
  for (let i = 0; i < 300; i++) { b.board.run(0.01); if (b.board.powered) held++; if (b.machine.parts.timer1.drives(1)) drove++ }
  return { version: version(file), on: a.on, pressed: a.pressed, gone: { time: a.gone.time, driven: a.gone.driven, busy: a.gone.busy }, after, next: { powered: next.powered, off: next.off, stopped: next.machine.stopped },
    kept: { time: b.gone.time, held, drove, flash: same(b.board.flash(), b.gone.flash) } }
}
