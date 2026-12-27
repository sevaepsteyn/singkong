// A simulated wheel in the terminal that a phone app can connect to (for the wheel in the 3D page, see page.mjs): KingSong's controller program runs here in real time, with the motor,
// battery, packs, display and a rider, and its Bluetooth line is joined to this Mac's radio by the Swift helper
// (helper/main.swift, started here with --pipe). docs/bluetooth-feasibility.md says how to use it and what was found.
//   sim/bluetooth/run.sh live [--script] [--name KSN-S16P-SIM] [--version 255] [--seconds N] [--no-radio] [--all-commands]
// Keys: up and down lean the rider forward and back, space stands straight, left and right tip to the side, l lifts the
// wheel or puts it down, p presses the power button for two seconds, s stands a fallen wheel up, q stops.
// --script        no keys: the rider stands for a second, leans 4 degrees forward for six, 4 back for five, stands for two, for ever
// --no-radio      do not start the helper: only run the wheel and count what it would send (for trying it without Bluetooth)
// --helper FILE  another program in the helper's place, and --log FILE for its log (the tests use these)
// --all-commands  also pass on the command that starts a controller update (70), which the bridge holds back
// --keep          keep the chip's flash (KingSong's program and what it saved: settings, lock, passwords) in
//                 sim/bluetooth/state/ when the run ends, and start from it the next time. Without it every run starts from
//                 the same new wheel. --fresh with --keep throws the kept flash away first. --state FILE names another file
// --audit FILE    where the audit log of the phone's writes goes (sim/bluetooth/log/audit.jsonl): see audit.js
import { spawn } from 'node:child_process'
import { existsSync, mkdirSync, appendFileSync, readFileSync, writeFileSync, rmSync } from 'node:fs'
import { join, dirname } from 'node:path'
import { fileURLToPath } from 'node:url'
import { createInterface } from 'node:readline'
import { files } from '../engine/test/versions.js'
import { prepared } from '../engine/test/made.js'
import { Board } from '../engine/board.js'
import { Motor, Battery, S16 } from '../engine/motor.js'
import { Drive } from '../engine/drive.js'
import { Wheel, RIDDEN } from '../engine/wheel.js'
import { Display, connect as show } from '../engine/display.js'
import { Pack, connect as plug } from '../engine/pack.js'
import { Bridge } from './bridge.js'
import { Audit } from './audit.js'

const HERE = dirname(fileURLToPath(import.meta.url)), DEGREES = 180 / Math.PI
const SERIAL = 'KSSE63SIMULATED00'                 // plainly made up, in case an app passes it on
const args = process.argv.slice(2)
const flag = name => args.includes(name), option = name => args.includes(name) ? args[args.indexOf(name) + 1] : undefined
const hex = bytes => bytes.map(b => b.toString(16).padStart(2, '0')).join('')
const file = files.find(f => f.includes(`_v${option('--version') ?? '255'}`))
if (!file) { console.error('needs the decrypted controller file in firmware/controller/'); process.exit(1) }

// One line of the log, above the status line
const say = text => process.stderr.write(`\r\x1b[K${text}\n`)

say('Making a wheel that has been through the factory step (kept for next time; the first time takes about half a minute)…')
const wheel = new Wheel(RIDDEN), motor = new Motor(S16.motor), battery = new Battery(S16.battery)
let board, timer, drive, bridge
let ridden = 0                                     // seconds the wheel has lived through
const counts = { writes: 0, held: 0, messages: 0, bytes: 0 }

// The audit log: every write from the phone, and what the wheel answered, as lines added to a file that is never emptied
const auditFile = option('--audit') ?? join(HERE, 'log/audit.jsonl')
let audit = null
if (!flag('--no-radio')) {
  mkdirSync(dirname(auditFile), { recursive: true })
  audit = new Audit({ append: line => appendFileSync(auditFile, line + '\n') })
}

// The kept flash, with --keep: one file for each controller version
const stateFile = option('--state') ?? join(HERE, `state/wheel-v${option('--version') ?? '255'}.bin`)
// Write the chip's flash to the file, unless the chip has stopped in the middle of something
function keep() {
  if (!flag('--keep') || !board || board.machine.stopped) return
  mkdirSync(dirname(stateFile), { recursive: true }); writeFileSync(stateFile, board.flash())
}

// Power-on: a board with this flash, the display, a pack on each battery line, and the motor between it and the wheel
function power(flash) {
  board = new Board(flash, { external: board?.external?.contents() }); timer = board.machine.parts.timer1
  show(board, new Display()); for (const line of [3, 4]) plug(board, line, new Pack())
  drive = new Drive(board, { motor, battery, load: wheel })
  audit?.event('power-on', null, ridden)
  if (bridge) bridge.attach(board)
  else bridge = new Bridge(board, { held: flag('--all-commands') ? [] : [0x70], report: (what, bytes) => { counts.held++; say(`Not passed on (${what}): ${hex(bytes)}`) } })
}

// The radio: the helper as a child of this program. It stops when this program does, because its input closes
let helper = null, phone = false
const phones = new Set()
function radio() {
  const program = option('--helper') ?? join(HERE, 'build/wheel'), log = option('--log') ?? join(HERE, 'build/helper.log')
  if (!existsSync(program)) { console.error('The helper is not built: run sim/bluetooth/run.sh build'); process.exit(1) }
  const words = ['--pipe', '--name', option('--name') ?? 'KSN-S16P-SIM', '--log', log]
  helper = program.endsWith('.mjs') ? spawn(process.execPath, [program, ...words], { stdio: ['pipe', 'pipe', 'pipe'] }) : spawn(program, words, { stdio: ['pipe', 'pipe', 'pipe'] })
  createInterface({ input: helper.stdout }).on('line', line => {
    const [word, who, rest] = line.split(' '), number = Number(who)
    if (word === 'write') {
      const bytes = (rest ?? '').match(/../g)?.map(h => parseInt(h, 16)) ?? []
      counts.writes++; audit.write(number, bytes, bridge.write(bytes), ridden)
    }
    else if (word === 'subscribed') { phones.add(number); phone = true; audit.event('subscribed', number, ridden, { most: Number(rest) }); say(`Phone ${number} is connected and listening (up to ${rest} bytes in one notification)`) }
    else if (word === 'unsubscribed') { phones.delete(number); phone = phones.size > 0; audit.event('unsubscribed', number, ridden); say(`Phone ${number} has gone`) }
    else if (word === 'read') audit.event('read', number, ridden)
    else if (word === 'advertising') say(`On the air as "${line.slice(12)}". The audit log: ${auditFile}`)
  })
  createInterface({ input: helper.stderr }).on('line', line => { if (/not let|switched off|cannot|could not/.test(line)) say('Helper: ' + line.trim()) })
  helper.on('exit', code => { say(`The helper stopped (${code}).`); helper = null; finish(code ?? 1) })
}

// 20 ms of the wheel's time, then what the bridge has for the phone
function step() {
  board.run(0.02); ridden += 0.02
  for (const message of bridge.step()) {
    counts.messages++; counts.bytes += message.length
    audit?.fromWheel(message, ridden)
    if (phone && helper) helper.stdin.write(`send ${hex(message)}\n`)
  }
  audit?.tick(ridden)
  if (wasOn && !board.powered) { audit?.event('power-off', null, ridden); keep() }
  wasOn = board.powered
  // switched off and at a standstill a hand takes the wheel, and lets go when the program balances again
  if (!board.powered && Math.abs(wheel.velocity) < 0.3 && !wheel.fallen) wheel.held = true
  else if (wheel.held && board.powered && timer.drives(1) && !lifted) wheel.held = false
  if (release !== null && ridden >= release) { board.button(false); release = null }
  if (flag('--script') && started && !wheel.held && !wheel.fallen) { const t = (ridden - started) % 14; wheel.lean += ((t < 1 ? 0 : t < 7 ? 4 : t < 12 ? -4 : 0) / DEGREES - wheel.lean) * 0.04 }
}

// The keys
let lifted = false, release = null, started = 0, wasOn = false
function key(name) {
  if (name === 'up') wheel.lean = Math.min(8 / DEGREES, wheel.lean + 1 / DEGREES)
  else if (name === 'down') wheel.lean = Math.max(-8 / DEGREES, wheel.lean - 1 / DEGREES)
  else if (name === 'space') { wheel.lean = 0; wheel.tip = 0 }
  else if (name === 'left') wheel.tip = Math.max(-20 / DEGREES, wheel.tip - 5 / DEGREES)
  else if (name === 'right') wheel.tip = Math.min(20 / DEGREES, wheel.tip + 5 / DEGREES)
  else if (name === 'l') { lifted = !lifted; board.lifted(lifted); if (lifted) wheel.held = true; say(lifted ? 'Lifted by the handle' : 'Put down') }
  else if (name === 'p') {
    if (!board.powered) { power(board.flash()); board.lifted(lifted) }                   // pressed while off: the chip starts from the beginning
    board.button(true); release = ridden + 2; say('The power button is held for two seconds')
  }
  else if (name === 's') { Object.assign(wheel, { fallen: false, held: true, pitch: 0, rate: 0, roll: 0, rollRate: 0, velocity: 0, lean: 0, tip: 0 }); say('Stood up') }
  else if (name === 'q') finish(0)
}

// What the wheel is doing, in a word
const doing = () => board.machine.stopped ? `the chip stopped: ${board.machine.stopped}` : wheel.fallen ? 'the rider is down (s stands it up)'
  : !board.powered ? 'switched off (p switches on)' : lifted ? 'lifted' : timer.drives(1) ? 'riding' : 'on, motor off'

let rate = 1, done = false
function finish(code) {
  if (done) return
  done = true
  if (process.stdin.isTTY) process.stdin.setRawMode(false)
  process.stderr.write('\n')
  audit?.close(ridden); keep()
  if (flag('--keep') && existsSync(stateFile)) console.error(`The wheel's flash is kept in ${stateFile}`)
  if (helper) { helper.removeAllListeners('exit'); helper.stdin.end() }
  setTimeout(() => process.exit(code), 300)                              // time for the helper to take its service away
}

if (flag('--fresh')) rmSync(stateFile, { force: true })
const kept = flag('--keep') && existsSync(stateFile) ? new Uint8Array(readFileSync(stateFile)) : null
const fresh = prepared(file, SERIAL).flash
if (kept && kept.length !== fresh.length) { console.error(`${stateFile} is not a flash of this chip: remove it or start with --fresh`); process.exit(1) }
audit?.session({ mode: 'live', controller: file, serial: SERIAL, name: option('--name') ?? 'KSN-S16P-SIM', flash: kept ? 'kept from the last run' : 'a new wheel', held: flag('--all-commands') ? [] : ['70'] })
power(kept ?? fresh)
if (kept) say(`Started from the flash kept in ${stateFile}: settings, lock and passwords are as the last run left them (--fresh starts anew)`)
wheel.held = true; board.button(true); for (let i = 0; i < 75; i++) step(); board.button(false); for (let i = 0; i < 125; i++) step(); wheel.held = false; started = ridden
say(`Controller ${file} is running, serial number ${SERIAL}.`)
if (!flag('--no-radio')) radio()
if (!flag('--script') && process.stdin.isTTY) {
  process.stdin.setRawMode(true); process.stdin.resume()
  const NAMES = { '\x1b[A': 'up', '\x1b[B': 'down', '\x1b[D': 'left', '\x1b[C': 'right', ' ': 'space', '\x03': 'q' }
  process.stdin.on('data', data => key(NAMES[String(data)] ?? String(data).toLowerCase()))
  say('Keys: up/down lean, space straight, left/right tip, l lift, p power button, s stand up, q stop')
} else if (!flag('--script')) say('No keyboard here: the rider stands still. --script makes the rider lean by itself')
process.on('SIGINT', () => finish(0)); process.on('SIGTERM', () => finish(0))

// Keep the wheel's time in step with the clock on the wall. If the computer cannot keep up, the wheel runs slow
let base = performance.now(), from = ridden, shown = 0, mark = [performance.now(), ridden]
const limit = option('--seconds') ? Number(option('--seconds')) : Infinity, began = performance.now()
function turn() {
  if (done) return
  const due = from + (performance.now() - base) / 1000
  let ran = 0
  while (ridden < due && ran < 3 && !board.machine.stopped) { step(); ran++ }
  if (due - ridden > 0.5) { base = performance.now(); from = ridden }             // too far behind: do not try to catch up
  const now = performance.now()
  if (now - shown > 500) {
    rate = (ridden - mark[1]) / ((now - mark[0]) / 1000); mark = [now, ridden]; shown = now
    process.stderr.write(`\r\x1b[K${ridden.toFixed(0).padStart(4)} s  ${(wheel.velocity * 3.6).toFixed(1).padStart(5)} km/h  lean ${(wheel.lean * DEGREES).toFixed(0)}°  ${drive.volts.toFixed(1)} V  ${doing()}  |  ` +
      `${rate < 0.9 ? `SLOW ×${rate.toFixed(2)}` : 'real time'}  |  phone ${phone ? 'connected' : 'not connected'}: ${counts.writes} writes in, ${counts.bytes} bytes out`)
  }
  if ((now - began) / 1000 >= limit) return finish(0)
  setTimeout(turn, ran ? 0 : 4)
}
turn()
