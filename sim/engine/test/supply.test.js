// Tests for the wheel's supply made of two real packs: how it shares the currents out, worked by hand, with stand-in packs; then controller
// 2.55 with a rider, the motor, and two packs that run KingSong's battery program 2.19 (needs the controller and battery files).
// Run: node --test sim/engine/test/supply.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { existsSync, readFileSync, readdirSync } from 'node:fs'
import { Supply, halves } from '../supply.js'
import { Cells } from '../cells.js'
import { Battery, Motor, S16 } from '../motor.js'
import { Board } from '../board.js'
import { Drive } from '../drive.js'
import { Wheel, RIDDEN } from '../wheel.js'
import { Charger } from '../charger.js'
import { Pack, connect } from '../pack.js'
import { Rig } from '../rig.js'
import { HZ } from '../batterychip.js'
import { realPack, join, pair, BEAT } from '../realpack.js'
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
  // one of them is taken out as well: what is left to be seen is the other's
  const two = [stand(78, false), stand(79, false)], left = new Supply(two, beats()); left.fit(1, false); close(left.volts(0), 78); close(left.resistance, 0.24)
  assert.deepEqual(two.map(p => p.fitted), [undefined, false])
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
  assert.equal(rig.beats, true)                                                        // it asks the rig for its beats
  assert.equal(rig.posted.length, 0); supply.step(0.0001, 20); supply.step(0.0001, 20); assert.equal(rig.posted.length, 1)
  rig.beat(); packs.forEach(p => close(p.chip.last, (5 * 40 + 6 * 20) / 11 / 2, 1e-9))
  for (let i = 0; i < 10; i++) supply.step(0.0001, 0); rig.beat(); close(packs[0].chip.last, 0)
})

test('the packs go on in another rig, also when the old one was left before its next beat', () => {
  const old = beats(), rig = beats(), packs = [stand(78), stand(78)], supply = new Supply(packs, old)
  supply.step(0.001, 40); assert.equal(old.posted.length, 1); supply.into(rig); assert.equal(rig.beats, true)
  supply.step(0.001, 40); assert.equal(rig.posted.length, 1); rig.beat(); close(packs[0].chip.last, 20)
})

test('the wheel\'s two batteries do what motor.js\'s one does, to the last digit but a few', () => {
  const two = new Supply(halves()), one = new Battery(S16.battery); two.charge = one.charge = 0.9
  for (const [amps, seconds] of [[30, 600], [-10, 300], [80, 60]]) { two.step(seconds, amps); one.step(seconds, amps); close(two.volts(amps), one.volts(amps), 1e-9); close(two.charge, one.charge, 1e-12) }
  assert.deepEqual([two.live, two.takes, two.ampHours, two.cells], [true, true, 20, 20]); close(two.resistance, 0.12)
})

test('one battery taken out: half the capacity, twice the resistance, all the current through the other; what it held stays in it', () => {
  const s = new Supply(halves()); s.charge = 0.8; s.fit(0, false); assert.deepEqual([s.ampHours, s.live], [10, true]); close(s.resistance, 0.24); close(s.volts(20), 20 * 3.96 - 4.8)
  s.step(360, 20); const [out, left] = s.shown; assert.deepEqual([out.fitted, out.on, out.amps, out.level], [false, false, 0, 0.8]); assert.equal(left.fitted, true); close(left.amps, 20); close(left.level, 0.6)
  close(left.volts, 20 * 3.72 - 4.8); close(s.charge, 0.6); s.volts(-5, 5); assert.deepEqual(s.amps.map(a => a + 0), [0, -5])
  s.fit(0, true); s.volts(0); close(s.amps[0], (0.2 * 24) / 0.48); close(s.charge, 0.7)                                  // back in, the fuller one feeds the emptier: 4.8 V over both resistances
  s.fit(0, false); s.fit(1, false); assert.equal(s.live, false)
  const pair = halves(); pair[1].charge = 0.2; const uneven = new Supply(pair); uneven.fit(1, false); close(uneven.volts(10), 84 - 2.4); assert.deepEqual(uneven.amps.map(a => Math.round(a) + 0), [10, 0])      // nor does an empty one that is out take anything
})

// ---- KingSong's programs --------------------------------------------------------------------------------------------------
const FOLDER = new URL('../../../firmware/bms/', import.meta.url)
const files = existsSync(FOLDER) ? readdirSync(FOLDER) : [], program = files.find(f => f.includes('_v219_')), boot = files.find(f => f.includes('Boot'))
const skip = noControllers || !(program && boot) && 'needs the battery files'
const load = name => readFileSync(new URL(name, FOLDER)), file = controllers.at(-1)

// Controller 2.55 switched on with a rider who stands still, at 80%. real: two real packs, on for 15 s before; else the small battery and packs
function wheel(real = true) {
  const board = new Board(prepared(file).flash), load_ = new Wheel(RIDDEN), rig = new Rig({ quantum: BEAT }), packs = []; rig.add(board.machine)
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

test('a real pack taken out with its battery is silent, the wheel stands on the other, and put back it answers again', { skip }, () => {
  const w = wheel(), line = w.board.machine.parts.serial3; let heard = 0; const { feed } = line; line.feed = bytes => { heard += bytes.length; feed.call(line, bytes) }
  const during = seconds => { heard = 0; w.rig.run(seconds); return heard }
  assert.ok(during(3) > 0); w.battery.fit(0, false); w.rig.run(0.1); assert.equal(during(3), 0); assert.equal(w.board.off, false); assert.equal(w.v('motionstep'), 4)
  w.battery.fit(0, true); assert.ok(during(3) > 0)
})

test('the controller\'s first question finds a settled pack awake; a pack out for 30 s and put back is not asked again until the wheel is switched on anew', { skip }, () => {
  const w = wheel(), count = board => { const asked = [0, 0], answered = [0, 0]; [3, 4].forEach((line, n) => { const s = board.machine.parts[`serial${line}`], { sent } = s, feed = s.feed.bind(s); s.sent = b => { if (b === 0x7E) asked[n]++; sent(b) }; s.feed = b => { if (b[0] === 0x7E) answered[n]++; feed(b) } }); return { asked, answered } }
  let c = count(w.board); w.rig.run(5); assert.ok(c.asked[0] > 5 && Math.abs(c.asked[0] - c.answered[0]) <= 1)
  w.battery.fit(0, false); w.rig.run(30); w.battery.fit(0, true); const { asked } = c, before = asked[0]; w.rig.run(10); assert.equal(asked[0], before); assert.ok(asked[1] > 40)
  // switched on anew: another board with the same flash and the same packs. Counted from power-on, so that the first question counts
  const board = new Board(w.board.flash()), rig = new Rig({ quantum: BEAT }), load_ = new Wheel(RIDDEN); rig.add(board.machine); w.packs.forEach((p, n) => join(rig, board, 3 + n, p)); pair(rig, ...w.packs); w.battery.into(rig)
  c = count(board); new Drive(board, { motor: new Motor(S16.motor), battery: w.battery, load: load_ }); load_.held = true; board.button(true); rig.run(1.3); assert.deepEqual([c.asked[0], c.answered[0]], [1, 1]); assert.ok(Math.abs(c.asked[1] - c.answered[1]) <= 1)
  rig.run(2); assert.ok(c.asked[0] > 4 && Math.abs(c.asked[0] - c.answered[0]) <= 1)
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

test('both outputs cut while riding: the motor lets go at once and does not brake, and the controller\'s chip stops 20 ms later', { skip }, () => {
  const w = wheel(); w.lean(3); w.rig.run(4); assert.ok(w.wheel.velocity > 1 && w.drive.torque > 1)
  for (const p of w.packs) p.chip.tripped = 1                                          // as after a short circuit
  w.rig.run(0.005); assert.deepEqual([w.outputs(), w.battery.live, w.board.off], [[false, false], false, false]); close(w.drive.torque, 0, 0.2); assert.equal(w.drive.current, 0)
  const speed = w.wheel.velocity; w.rig.run(0.01); close(w.drive.torque, 0, 0.01); close(w.wheel.velocity, speed, 0.05); w.rig.run(0.02); assert.equal(w.board.off, true)
})

test('one pack too hot, standing still: it switches off, and the other carries the wheel and the ride alone', { skip }, () => {
  const w = wheel(); w.packs[0].chip.celsius.fill(68); w.rig.run(20); assert.deepEqual([w.outputs(), w.board.off], [[false, true], false])
  w.lean(3); w.rig.run(5); assert.ok(!w.wheel.fallen && w.wheel.velocity > 1); const [off, on] = w.battery.amps; assert.ok(off <= 0 && on > 1, `${off} ${on}`)
  assert.equal(w.packs[0].cells.charge[0], 0.8); assert.ok(w.packs[1].cells.charge[0] < 0.8)
})

test('charging: both packs switch their charging on and share the charger\'s 5 A', { skip }, () => {
  const w = wheel(); w.wheel.held = true; assert.equal(w.battery.takes, false); w.charger.plugged = true; w.rig.run(5); close(w.drive.charging, 5, 1e-9)
  w.battery.amps.forEach(a => close(a, -2.5, 0.1)); for (const b of w.battery.shown) { close(b.fed, 2.5, 1e-6); close(b.main - b.fed, b.amps); assert.ok(Math.abs(b.main) < 0.2) } const level = w.battery.charge; w.rig.run(4); close((w.battery.charge - level) * 20 * 3600 / 4, 5, 0.1); assert.equal(w.v('allwarnbit'), 0)
})

test('a wheel whose packs are off does not start: neither the button nor its program holds the power, a charger does', { skip: noControllers }, () => {
  const dead = { live: false, volts: () => 0, step() {}, resistance: 1 }, start = act => { const board = new Board(prepared(file).flash); new Drive(board, { motor: new Motor(S16.motor), battery: dead, load: new Wheel(RIDDEN) }); act(board); board.run(0.5); return board.off }
  assert.equal(start(board => board.button(true)), true); assert.equal(start(board => board.charger(true)), false); assert.equal(start(() => {}), true)
})

test('the charger\'s current waits for a pack that takes it, and goes to that pack', { skip: noControllers }, () => {
  const board = new Board(prepared(file).flash), packs = [stand(78), stand(78, false)], rig = beats(), charger = new Charger(), battery = new Supply(packs, rig)
  const drive = new Drive(board, { motor: new Motor(S16.motor), battery, load: new Wheel(RIDDEN), charger }); board.run(0.05); rig.beat(); charger.plugged = true
  board.run(0.05); assert.equal(board.charging, true); assert.equal(drive.charging, 0); rig.beat(); packs[1].chip.charge = true; board.run(0.05); rig.beat(); board.run(0.05)
  close(drive.charging, 5); assert.deepEqual(battery.amps.map(a => Math.round(a * 1000) / 1000 + 0), [0, -5])
  rig.beat(); close(packs[0].chip.last, 0, 0.1); close(packs[1].chip.last, -5, 0.1)                                 // and that is what the packs hear
})

test('a hard ride on one battery: its pack finds more than 40 A for 2.5 s and the controller warns, but the power stays; with both fitted there is nothing', { skip }, () => {
  // up to 28 km/h, then as much lean as draws about 47 A. The phone first sets the speed limit to 50 km/h (command 85)
  const hard = fitted => {
    const w = wheel(); w.board.phone([0xAA, 0x55, 48, 0, 49, 0, 50, 0, 50, 0, ...Buffer.from('123456'), 0x85, 0x14, 0x5A, 0x5A]); w.rig.run(0.5); w.battery.fit(0, fitted)
    let lean = 7, over = 0, found = null
    for (let i = 0; i < 260; i++) {
      const amps = w.drive.current; lean = w.wheel.velocity * 3.6 < 28 ? 7 : Math.max(-2, Math.min(12, lean + (47 - amps) * 0.012)); w.lean(lean); w.rig.run(0.05); if (amps > 40) over += 0.05
      if (found === null && w.packs[1].machine.core.read8(0x20001815)) found = [over, w.packs[1].machine.core.read8(0x20001815)]
    }
    return { found, over, outputs: w.outputs(), warned: (w.v('allwarnbit') >>> 25 & 1) === 1, fallen: w.wheel.fallen, amps: w.battery.amps }
  }
  const one = hard(false); assert.ok(one.found[0] > 2.4 && one.found[0] < 3.6, `after ${one.found[0]} s`); assert.equal(one.found[1], 0x20)
  assert.deepEqual([one.outputs[1], one.warned, one.fallen, one.amps[0]], [true, true, false, 0])
  const both = hard(true); assert.ok(both.over > 3); assert.deepEqual([both.found, both.warned, both.fallen], [null, false, false])
})
