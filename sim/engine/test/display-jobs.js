// The long runs of KingSong's display programs that tests give to worker threads through test/versions.js. Each takes a
// display file's name and returns plain data. Not a test itself.
import { existsSync, readFileSync, readdirSync } from 'node:fs'
import { createHash } from 'node:crypto'
import { join } from 'node:path'
import { ROOT } from './versions.js'
import { display, connect, attach, HZ, PLAIN } from '../displaychip.js'
import { Display, message } from '../display.js'
import { Board } from '../board.js'
import { Rig } from '../rig.js'
import { prepared } from './made.js'
import { names, value, version as controllerVersion, files as controllers, pick } from './versions.js'
import { Motor, Battery, S16 } from '../motor.js'
import { Drive } from '../drive.js'
import { Wheel, RIDDEN } from '../wheel.js'
import { Pack, connect as plug } from '../pack.js'
import { Microphone } from '../microphone.js'
import { listen } from '../voicechip.js'

export const FIRMWARE = join(ROOT, 'firmware/display')
// The display files, oldest first: 1.04 to 1.13, with the "db" copy of 1.08
export const files = existsSync(FIRMWARE) ? readdirSync(FIRMWARE).filter(f => /^KS-S16DIS\w*_v\d+_id\d+\.bin$/.test(f)).sort((a, b) => version(a) - version(b) || a.localeCompare(b)) : []
export const skip = files.length !== 11 && 'needs the 11 display files'

// The version in a file's name, as 113 for 1.13
export function version(file) { return Number(file.match(/_v(\d+)_/)[1]) }
// The display files that the long tests run: the newest, unless the KS_VERSIONS setting says otherwise (pick() in versions.js)
export const chosen = pick(files)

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

// A display alone with a loud microphone and every other converter input at 0, for half a second: what the converter
// measured, how often in the last quarter second, and the reading the transfer controller put into the program's memory
export function sound(file) {
  const machine = display(image(file)), { converter, transfers, pinsB } = machine.parts
  pinsB.drive(1, 1)                                          // the supply pin held high from outside, while it is still an input
  const early = machine.supply()
  pinsB.drive(1, null)
  machine.analog.fill(0); machine.analog[machine.microphone] = 1
  let results = 0
  converter.counted = (n, times = 1) => { results += times }         // measurements that are worked out late come many at a time
  machine.run(HZ / 8)
  const before = results
  machine.run(HZ / 8)
  const address = transfers.get(8 + 12)
  return { version: version(file), early, microphone: machine.microphone, data: converter.get(0x4C), results: results - before, address,
    reading: machine.core.read16(address), stopped: machine.stopped }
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

// D4: a controller file and a display file from power-on, each on its own machine, joined by the SPI wire in a rig, for
// `seconds`. Our display model listens on the same wire and makes its own answers, for comparison. The button is held for
// the first 1.5 s. Returns the pictures at each 10 ms, what went over the wire, and where the two answers differed
export function wired(file, { shows = files.at(-1), seconds = 6, passes = true } = {}) {
  const named = names(file), board = new Board(prepared(file).flash), machine = display(image(shows)), core = board.machine.core
  const rig = new Rig()
  rig.add(board.machine); rig.add(machine)
  const wire = connect(rig, board, machine), model = new Display({ version: [Math.floor(version(shows) / 100), version(shows) % 100] })
  // Every transfer: the bytes out, the bytes the real display sent back, and the bytes the model would have sent
  const transfers = []
  let now = null
  wire.select = level => {
    model.select(level)
    if (level === 0) now = { at: rig.seconds, out: [], back: [], model: [] }
    else if (now) { transfers.push(now); now = null }
  }
  wire.watch = (out, back) => { const expected = model.exchange(out); if (now) { now.out.push(out); now.back.push(back); now.model.push(expected) } }
  const taken = [], power = []
  let first = null
  board.hall(1, 0, 1); board.button(true)
  for (let pass = 1; pass <= seconds * 100; pass++) {
    if (pass === 151) board.button(false)
    rig.run(0.01)
    const rows = machine.screen.rows(), on = machine.supply()
    if (on !== (power.at(-1)?.[1] ?? false)) power.push([Math.round(rig.seconds * 100) / 100, on])
    if (first === null && on && rows.some(r => r)) first = Math.round(rig.seconds * 100) / 100
    if (passes) taken.push({ rows, strips: machine.strips.map(s => hex(s.shown)) })
  }
  // The controller clocks 21 bytes every 20 ms; a few of those transfers carry a message. For each message the model has
  // its answer ready for the very next transfer. `lags` counts, for each kind of message, how many transfers later the
  // real display sent those bytes: "1:2" is a live-status message answered two transfers later
  const whole = transfers.filter(t => t.out.length === 21), lags = {}
  const sound = whole.map((t, k) => k).filter(k => whole[k].out[0] === 0xA5 && whole[k].out[1] === 0x55)
  const first15 = bytes => hex(bytes.slice(0, 15))
  let answered = 0
  for (const k of sound) {
    if (k + 4 >= whole.length || !whole[k + 1].model.some(b => b)) continue           // too near the end, or a kind the model does not answer
    answered++
    const lag = [1, 2, 3, 4].find(n => first15(whole[k + n].back) === first15(whole[k + 1].model)) ?? 'never'
    const name = `${whole[k].out[2]}:${lag}`                  // the kind of message, and how late its answer was
    lags[name] = (lags[name] ?? 0) + 1
  }
  // What the real display sends in the transfers that carry no answer, after the first second
  const idle = [...new Set(whole.filter(t => t.at > 1 && !(t.back[1] === 0xA5 && t.back[2] === 0x55)).map(t => hex(t.back)))]
  // Where the controller keeps the answer to a live-status message: the 10 bytes and their sum
  const answer = [1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 8, 0]
  let found = null
  for (let a = 0x20000000; a < 0x20010000 && found === null; a++) if (answer.every((b, k) => core.read8(a + k) === b)) found = a
  const gaps = whole.slice(1).map((t, k) => Math.round((t.at - whole[k].at) * 1000))
  return {
    controller: controllerVersion(file), display: version(shows), stopped: [board.machine.stopped, machine.stopped],
    motionstep: value(board.machine, named, 'motionstep'), warnings: value(board.machine, named, 'allwarnbit') >>> 0, powered: board.powered,
    passes: taken, rows: machine.screen.rows(), strips: machine.strips.map(s => hex(s.shown)), frames: machine.strips.map(s => s.frames), extra: machine.strips.map(s => s.extra),
    power, first, bytes: wire.bytes, unheard: wire.unheard, skewed: wire.skewed, underruns: machine.parts.spi2.underruns,
    transfers: whole.length, empty: transfers.length - whole.length, gaps: [Math.min(...gaps), Math.max(...gaps)],
    sound: sound.length, kinds: [...new Set(sound.map(k => whole[k].out[2]))].sort((a, b) => a - b), messages: sound.map(k => [whole[k].at, hex(whole[k].out)]),
    answered, lags, idle, status: model.status, found,
    // Every different answer the real display sent: a zero, A5 55, ten bytes and their sum
    answers: [...new Set(whole.filter(t => t.at > 1 && t.back[1] === 0xA5 && t.back[2] === 0x55).map(t => first15(t.back)))].sort(),
  }
}

// The same display file told the messages that went over the wire in a wired() run, each at its time, with send(): all 21
// bytes at one moment and nothing in between. Returns the picture and the supply at the end, and the strips at `at` seconds
export function retold(shows, { messages, seconds, at }) {
  const machine = display(image(shows))
  let next = 0, strips = null
  for (let pass = 1; pass <= seconds * 1000; pass++) {
    machine.run(HZ / 2000)                                    // 1 ms: two cycles an instruction
    while (next < messages.length && messages[next][0] <= machine.seconds) send(machine, messages[next++][1].match(/../g).slice(2, 17).map(b => parseInt(b, 16)))
    if (pass === Math.round(at * 1000)) strips = machine.strips.map(s => hex(s.shown))
  }
  return { rows: machine.screen.rows(), supply: machine.supply(), sent: next, lit: machine.screen.drivers.map(d => d.on), strips }
}

// wired() for a display file, on the newest controller file
export function wiredTo(shows, more = {}) { return wired(controllers.at(-1), { ...more, shows }) }

// The page's way: a board in a rig with a real display attached (displaychip.js attach), run for `seconds` in slices of
// `slice` seconds, the button held for the first 1.5 s. Returns what the page would draw, and a mark of everything both
// chips hold at the end: registers, memory, clocks
export function attached(file, { shows = files.at(-1), seconds = 4, slice = 0.02 } = {}) {
  const board = new Board(prepared(file).flash), rig = new Rig()
  rig.add(board.machine)
  const real = attach(rig, board, image(shows)), unit = rig.unit
  board.hall(1, 0, 1); board.button(true)
  const follows = new Set(), heard = real.wire.select        // the select line's level with the level on the display's pin PB12 just after
  real.wire.select = level => { follows.add(`${level}${real.machine.parts.pinsB.level(12)}`); heard(level) }
  for (const [until, pressed] of [[1.5, true], [seconds, false]]) {
    board.button(pressed)
    while (rig.now < Math.round(until * unit)) rig.to(Math.min(Math.round(until * unit), rig.now + Math.round(slice * unit)))
  }
  const mark = createHash('sha256')
  for (const machine of [board.machine, real.machine]) {
    const state = machine.core.state()
    mark.update(state.ram).update(new Uint8Array(state.r.buffer)).update(String([state.flags, state.ipsr, state.masks, state.steps, machine.clock.now, [...machine.taken]]))
  }
  const picture = real.picture(), pins = real.machine.parts.pinsB
  const select = pins.level(12)                              // the display's select pin, between two transfers
  pins.set(0x14, 2, 2)                                       // the supply pin PB1 pulled low by hand, after the mark was made
  const off = real.picture()
  const dark = { supply: off.supply, rows: off.rows, strips: off.strips.map(s => hex(s)) }
  return { select, follows: [...follows].sort(), dark, rows: picture.rows, strips: picture.strips.map(s => hex(s)), supply: picture.supply, status: real.status, mark: mark.digest('hex'),
    bytes: real.wire.bytes, time: rig.seconds, steps: [board.machine.core.steps, real.machine.core.steps] }
}


// The same ride twice with this display file and the newest controller, set up as the browser's worker sets it up: once
// with the display's strip timers working ahead of the clock (feed.js) and once with a clock event for each of their
// periods, as before. Returns, for each, everything that could differ, at several moments: a hash of each chip's
// processor state and RAM, both clocks, how often each handler started, the registers of the strip timers and of the
// transfer controller, what the strips and the screen show, what went over the wire, and where the wheel is
export function aheadOrNot(shows, options) {
  const controller = options?.controller ?? controllers.at(-1)
  const ride = quick => {
    const board = new Board(prepared(controller).flash), wheel = new Wheel(RIDDEN), rig = new Rig(), moments = []
    rig.add(board.machine)
    const real = attach(rig, board, image(shows), { quick }), machine = real.machine, { timer1, timer3, transfers, spi2, converter } = machine.parts
    for (const line of [3, 4]) plug(board, line, new Pack({}))
    const drive = new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel })
    const sum = (core, more) => { const s = core.state(); return createHash('sha256').update(s.ram).update(JSON.stringify({ ...s, ram: null, attention: null, more })).digest('hex') }
    const moment = () => {
      const registers = []
      for (const part of [timer1, timer3, transfers, spi2, converter]) for (let o = 0; o < 0x90; o += 4) if (!(part === converter && o === 0x4C)) registers.push(part.get(o))
      moments.push({
        controller: sum(board.machine.core), display: sum(machine.core, registers), clocks: [board.machine.clock.now, machine.clock.now, rig.now],
        taken: [[...board.machine.taken].join(), [...machine.taken].join()], supply: machine.supply(), rows: machine.screen.rows(),
        strips: machine.strips.map(s => [hex(s.shown), s.frames, s.extra]), wire: [real.wire.bytes, real.wire.unheard], status: real.status ?? null,
        metres: wheel.position, pitch: wheel.pitch, amps: drive.current,
      })
    }
    // Power on with the button held, as the worker does; then stand, lean forward, lean back. The slices are uneven on purpose
    wheel.held = true; board.button(true); rig.run(0.4137); moment(); rig.run(1.0863); board.button(false); moment()
    rig.run(1.5); moment(); rig.run(1); wheel.held = false; moment()
    for (const lean of [3, -3]) { wheel.lean = lean * Math.PI / 180; for (let i = 0; i < 40; i++) rig.run(0.02); moment() }
    return { moments, late: [timer1.coasted, timer3.coasted], hits: machine.feeds?.hits ?? 0, frames: machine.strips.map(s => s.frames), stopped: [board.machine.stopped, machine.stopped] }
  }
  return { version: version(shows), with: ride(true), without: ride(false) }
}

// What can be seen of this display file, both ways (as aheadOrNot), over what a ride there leaves out: a tone on the
// microphone, and switching off with the button until the power goes, and a moment after that. Every 50 ms: the dots, the
// strips, the supply pin, and the chip's own state; and every message on the wire, both directions, with its time
export function seenBothWays(shows) {
  const run = quick => {
    const board = new Board(prepared(controllers.at(-1)).flash), rig = new Rig(), microphone = new Microphone()
    rig.add(board.machine)
    const real = attach(rig, board, image(shows), { quick }), machine = real.machine, wire = [], seen = []
    machine.sound = seconds => microphone.level(seconds)
    let out = [], back = []
    const heard = real.wire.watch, select = real.wire.select
    real.wire.watch = (o, b) => { heard(o, b); out.push(o); back.push(b) }
    real.wire.select = level => { select(level); if (out.length) wire.push([board.machine.clock.now, hex(out), hex(back)]); out = []; back = [] }
    const go = (seconds, until = () => false) => {
      for (let i = Math.round(seconds * 20); i > 0 && !until(); i--) {
        rig.run(0.05)
        const { supply, rows, strips } = real.picture(), { ram, r, steps } = machine.core.state()
        seen.push([supply, rows.join(), machine.strips.map(s => s.frames).join(), createHash('sha256').update(strips.map(hex).join()).digest('hex'),
          createHash('sha256').update(ram).update(String([...r, steps, machine.clock.now, machine.offAt])).digest('hex')].join(' '))
      }
    }
    board.hall(1, 0, 1); board.button(true); go(1.5); board.button(false); go(1.5)
    const silent = machine.screen.rows().join()
    microphone.set('tone', { hz: 1000, amplitude: 0.2 }); go(1.5)
    const sounding = machine.screen.rows().join()
    board.button(true); go(3); board.button(false); go(8, () => board.off); go(0.2)
    return { seen, wire, silent, sounding, off: [board.off, machine.off], late: machine.parts.timer1.coasted, stopped: machine.stopped }
  }
  return { version: version(shows), quick: run(true), slow: run(false) }
}

// Music mode: controller 2.55 and this display file from power-on, with sound on the display chip's microphone input
// (microphone.js). Returns, for each sound: whether the program's own music flag is set (1.13: the byte at 20001A3E),
// the last byte of its reply to a live-status message (200 while music mode is active), the screen's rows, and the
// column where the bars stand highest. `options` is byte 13 of the controller's live-status message
export function music(shows) {
  const ride = (sound, light = 1) => {
    const board = new Board(prepared(controllers.at(-1)).flash), rig = new Rig()
    rig.add(board.machine)
    const real = attach(rig, board, image(shows)), machine = real.machine, microphone = new Microphone()
    let out = [], back = [], options = null, reply = null
    const heard = real.wire.watch, select = real.wire.select
    real.wire.watch = (o, b) => { heard(o, b); out.push(o); back.push(b) }
    real.wire.select = level => {
      select(level)
      if (level !== 1) return
      if (out[0] === 0xA5 && out[1] === 0x55 && out[2] === 1) options = out[15]
      if (back[1] === 0xA5 && back[2] === 0x55 && back[3] === 1) reply = back[12]
      out = []; back = []
    }
    board.hall(1, 0, 1); board.button(true); rig.run(1.5); board.button(false); rig.run(2.5)
    if (!light) board.phone([0xAA, 0x55, 0, ...new Array(13).fill(0), 0x7D, 0x14, 0x5A, 0x5A])       // the phone: music light off
    if (sound) { machine.sound = seconds => microphone.level(seconds); microphone.set('tone', sound) }
    rig.run(2.5)
    const rows = machine.screen.rows(), heights = Array.from({ length: 16 }, (_, x) => rows.filter(row => row >> x & 1).length)
    return { options, reply, music: machine.core.read8(0x20001A3E), rows, peak: heights.indexOf(Math.max(...heights)) }
  }
  const silent = ride(null)
  return { version: version(shows), options: silent.options, silent, tone: ride({ hz: 1000, amplitude: 0.2 }), high: ride({ hz: 2000, amplitude: 0.2 }),
    faint: ride({ hz: 1000, amplitude: 0.002 }), off: ride({ hz: 1000, amplitude: 0.2 }, 0) }
}

// Controller 2.55 with this display on its wire (attach, displaychip.js): switched on, then the power button pressed shortly three times. Returns
// the voice numbers in the controller's messages, those the voice chip read off the display's pins, and how long after its message each train began [ms]
export function spoken(shows) {
  const board = new Board(prepared(controllers.at(-1)).flash), rig = new Rig(); rig.add(board.machine)
  const { heard, voice, machine } = attach(rig, board, image(shows)), sent = [], at = [], began = [], hears = []
  const select = heard.select.bind(heard); let messages = 0
  heard.select = level => { select(level); if (heard.messages === messages) return; messages = heard.messages; if (heard.status?.voice) { sent.push(heard.status.voice); at.push(machine.seconds) } }
  machine.parts.pinsA.watch(1, level => { if (level) began.push(machine.seconds) })
  voice.played = number => hears.push(number)
  board.hall(1, 0, 1); board.button(true); rig.run(1.5); board.button(false); rig.run(3)
  for (let k = 0; k < 3; k++) { board.button(true); rig.run(0.2); board.button(false); rig.run(1.5) }
  return { version: version(shows), sent, heard: hears, unclear: voice.unclear, late: at.map((t, k) => (began[k] - t) * 1000) }
}

// A display alone, sent a message with each of these voice numbers, half a second apart. Returns what a voice chip on its pins read
export function pulsed(file, { numbers }) {
  const machine = display(image(file)), voice = listen(machine), heard = []
  voice.played = number => heard.push(number); machine.run(HZ / 2)
  for (const number of numbers) { const data = status({ screen: 3 }); data[7] = number; send(machine, data); machine.run(HZ / 4) }
  return { version: version(file), heard, unclear: voice.unclear }
}
