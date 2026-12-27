// Tests for the wheel's supply made of two real packs: how it shares the currents out, worked by hand, with stand-in packs; then controller
// 2.55 with a rider, the motor, and two packs that run KingSong's battery program 2.19 (needs the controller and battery files).
// Run: node --test sim/engine/test/supply.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { existsSync, readFileSync, readdirSync } from 'node:fs'
import { Supply } from '../supply.js'
import { Cells } from '../cells.js'
import { Battery, Motor, S16 } from '../motor.js'
import { Board } from '../board.js'
import { Drive } from '../drive.js'
import { Wheel, RIDDEN } from '../wheel.js'
import { Charger } from '../charger.js'
import { Pack, connect } from '../pack.js'
import { Rig } from '../rig.js'
import { HZ } from '../batterychip.js'
import { realPack, join, pair } from '../realpack.js'
import { files as controllers, skip as noControllers, names, value } from './versions.js'
import { prepared } from './made.js'

const close = (a, b, e = 1e-9) => assert.ok(Math.abs(a - b) <= e, `${a} is not ${b}`)

// ---- sharing out, by hand ----------------------------------------------------------------------------------------------
// A stand-in pack of 0.24 ohm with this voltage at rest, and a rig that keeps what it is asked to do at the next beat
function stand(volts, output = true, charge = false) {
  const cells = new Cells(); cells.charge.fill((volts / 20 - 3) / 1.2)
  return { cells, carried: [], chip: { output, charge, settle() {}, carry(amps) { this.last = amps } }, plugs: [], plug(p) { this.plugs.push(p) } }
}
const beats = () => { const posted = []; return { posted, post: run => posted.push(run), beat: () => posted.splice(0).forEach(run => run()) } }

test('two packs that are alike are the small Battery cut in two: the same volts, ohms, size and charge', () => {
  const packs = [stand(79.2), stand(79.2)], supply = new Supply(packs, beats()), battery = new Battery(S16.battery); battery.charge = 0.8
  for (const amps of [0, 12, 90, -20]) close(supply.volts(amps), battery.volts(amps))
  close(supply.volts(-5, 0), battery.volts(-5)); close(supply.resistance, 0.12); close(supply.charge, 0.8)
  assert.deepEqual([supply.cells, supply.full, supply.empty, supply.ampHours], [20, 4.2, 3, 20])
  supply.charge = 0.5; close(supply.volts(0), 72); close(packs[1].cells.charge[19], 0.5)
})

test('packs of 80 and 78 V: the fuller one feeds the other, and gives more of what the wheel draws', () => {
  const supply = new Supply([stand(80), stand(78)], beats())
  close(supply.volts(0), 79); close(supply.amps[0], 1 / 0.24); close(supply.amps[1], -1 / 0.24)
  close(supply.volts(10), 77.8); close(supply.amps[0], 2.2 / 0.24); close(supply.amps[1], 0.2 / 0.24)
})

test('a pack that is off gives nothing, but takes what the others push through its switch\'s diode', () => {
  const supply = new Supply([stand(78), stand(78, false)], beats())
  assert.equal(supply.live, true); close(supply.resistance, 0.24); close(supply.volts(10), 78 - 2.4); assert.deepEqual(supply.amps.map(a => +a.toFixed(9)), [10, 0])
  close(supply.volts(-2), 78.48); close(supply.amps[1], 0)                                               // 0.48 V is not enough for the diode
  close(supply.volts(-10), (78 + 78.7 + 2.4) / 2); close(supply.amps[0] + supply.amps[1], -10); close(supply.amps[1], (78.7 - 79.55) / 0.24)
})

test('with no output on there is no supply', () => {
  const rig = beats(), packs = [stand(78, false), stand(79, false)], supply = new Supply(packs, rig)
  assert.equal(supply.live, false); close(supply.volts(0), 79); close(supply.resistance, 0.12); assert.deepEqual(supply.amps, [0, 0])
  packs[1].chip.output = true; supply.step(0.001, 0); assert.equal(supply.live, false); rig.beat(); assert.equal(supply.live, true)
})

test('a charger\'s current goes in equal parts to the packs with their charge switch on', () => {
  const both = new Supply([stand(78, true, true), stand(78, true, true)], beats()), battery = new Battery(S16.battery); battery.charge = 0.75
  assert.equal(both.takes, true); close(both.volts(-5, 5), battery.volts(-5)); both.amps.forEach(a => close(a, -2.5))
  close(both.volts(3, 5), battery.volts(3)); both.amps.forEach(a => close(a, 1.5))                                  // the motor draws 8 A meanwhile
  const one = new Supply([stand(78, false, true), stand(78, false)], beats()); one.volts(-5, 5); assert.deepEqual(one.amps, [-5, 0])
  assert.equal(new Supply([stand(78)], beats()).takes, false)
  const packs = [stand(78), stand(78)]; new Supply(packs, beats()).plug(true); assert.deepEqual(packs.map(p => p.plugs), [[true], [true]])
})

test('each pack hears its mean current once in a millisecond, at the rig\'s next beat', () => {
  const rig = beats(), packs = [stand(78), stand(78)], supply = new Supply(packs, rig)
  for (let i = 0; i < 9; i++) supply.step(0.0001, i < 5 ? 40 : 20)
  assert.equal(rig.posted.length, 0); supply.step(0.0001, 20); supply.step(0.0001, 20); assert.equal(rig.posted.length, 1)
  rig.beat(); packs.forEach(p => close(p.chip.last, (5 * 40 + 6 * 20) / 11 / 2, 1e-9))
  for (let i = 0; i < 10; i++) supply.step(0.0001, 0); rig.beat(); close(packs[0].chip.last, 0)
})

// ---- KingSong's programs --------------------------------------------------------------------------------------------------
const FOLDER = new URL('../../../firmware/bms/', import.meta.url)
const files = existsSync(FOLDER) ? readdirSync(FOLDER) : [], program = files.find(f => f.includes('_v219_')), boot = files.find(f => f.includes('Boot'))
const skip = noControllers || !(program && boot) && 'needs the battery files'
const load = name => readFileSync(new URL(name, FOLDER)), file = controllers.at(-1)

// Controller 2.55 switched on with a rider who stands still, at 80%. real: two real packs, on for 15 s before; else the small battery and packs
function wheel(real = true) {
  const board = new Board(prepared(file).flash), load_ = new Wheel(RIDDEN), rig = new Rig(), packs = []; rig.add(board.machine)
  let battery
  if (real) {
    for (const line of [3, 4]) { const pack = realPack(load(program), { below: load(boot) }); pack.cells.charge.fill(0.8); pack.machine.run(15 * HZ / 2); join(rig, board, line, pack); packs.push(pack) }
    pair(rig, ...packs); battery = new Supply(packs, rig)
  } else { battery = new Battery(S16.battery); battery.charge = 0.8; for (const line of [3, 4]) connect(board, line, new Pack()) }
  const charger = new Charger(), drive = new Drive(board, { motor: new Motor(S16.motor), battery, load: load_, charger })
  load_.held = true; board.button(true); rig.run(1.5); board.button(false); rig.run(2.5); load_.held = false
  const named = names(file), v = name => value(board.machine, named, name)
  return { board, wheel: load_, rig, packs, battery, drive, charger, v, lean: degrees => { load_.lean = degrees * Math.PI / 180 }, outputs: () => packs.map(p => p.chip.output) }
}

test('a ride on two real packs is the ride on the small battery: the same speed, volts and charge', { skip }, () => {
  const [small, real] = [false, true].map(real => { const w = wheel(real); w.lean(3); w.rig.run(4); w.lean(-3); w.rig.run(2); return w })
  assert.ok(small.wheel.velocity > 1); close(real.wheel.velocity, small.wheel.velocity, 0.01); close(real.drive.volts, small.drive.volts, 0.02); close(real.battery.charge, small.battery.charge, 1e-5)
  assert.deepEqual([real.v('allwarnbit'), real.v('motionstep')], [0, 4]); assert.ok(real.packs.every(p => p.cells.charge[0] < 0.8))
})

test('both packs too hot: while riding the power stays and the controller warns; standing still, both packs switch off and the wheel has no power', { skip }, () => {
  const ride = wheel(); ride.lean(1); ride.rig.run(3); for (const p of ride.packs) p.chip.celsius.fill(68)
  ride.rig.run(20); assert.deepEqual(ride.outputs(), [true, true]); assert.notEqual(ride.v('allwarnbit'), 0); assert.ok(!ride.wheel.fallen && ride.wheel.velocity > 2)
  const still = wheel(); for (const p of still.packs) p.chip.celsius.fill(68)
  still.rig.run(12); assert.deepEqual([still.outputs(), still.board.off], [[true, true], false])
  still.rig.run(8); assert.deepEqual([still.outputs(), still.board.off, still.drive.volts, still.drive.current], [[false, false], true, 0, 0])
  assert.equal(still.v('motionstep'), 4)                                              // no tilt-back came first
  // the packs cooled down, a charger clears the faults and brings the outputs back
  still.board.charger(true); for (const p of still.packs) { p.chip.celsius.fill(25); p.plug(true) } still.rig.run(4); assert.deepEqual(still.outputs(), [true, true]); assert.equal(still.battery.live, true)
})

test('one pack too hot, standing still: it switches off, and the other carries the wheel and the ride alone', { skip }, () => {
  const w = wheel(); w.packs[0].chip.celsius.fill(68); w.rig.run(20); assert.deepEqual([w.outputs(), w.board.off], [[false, true], false])
  w.lean(3); w.rig.run(5); assert.ok(!w.wheel.fallen && w.wheel.velocity > 1); const [off, on] = w.battery.amps; assert.ok(off <= 0 && on > 1, `${off} ${on}`)
  assert.equal(w.packs[0].cells.charge[0], 0.8); assert.ok(w.packs[1].cells.charge[0] < 0.8)
})

test('charging: both packs switch their charging on and share the charger\'s 5 A', { skip }, () => {
  const w = wheel(); w.wheel.held = true; assert.equal(w.battery.takes, false); w.charger.plugged = true; w.rig.run(5); close(w.drive.charging, 5, 1e-9)
  w.battery.amps.forEach(a => close(a, -2.5, 0.1)); const level = w.battery.charge; w.rig.run(4); close((w.battery.charge - level) * 20 * 3600 / 4, 5, 0.1); assert.equal(w.v('allwarnbit'), 0)
})

test('a wheel whose packs are off does not start: neither the button nor its program holds the power, a charger does', { skip: noControllers }, () => {
  const dead = { live: false, volts: () => 0, step() {}, resistance: 1 }, start = act => { const board = new Board(prepared(file).flash); new Drive(board, { motor: new Motor(S16.motor), battery: dead, load: new Wheel(RIDDEN) }); act(board); board.run(0.5); return board.off }
  assert.equal(start(board => board.button(true)), true); assert.equal(start(board => board.charger(true)), false)
})
