// The long runs with a charger, which charging.test.js gives to worker threads through versions.js. Apart from jobs.js, so
// that a change to the charger calls for the charging test and not for every ride.
import { version } from './versions.js'
import { prepared } from './made.js'
import { Board } from '../board.js'
import { Motor, Battery, S16 } from '../motor.js'
import { Drive } from '../drive.js'
import { Wheel, RIDDEN } from '../wheel.js'
import { Pack, connect } from '../pack.js'
import { Display, connect as show } from '../display.js'
import { Charger } from '../charger.js'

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
