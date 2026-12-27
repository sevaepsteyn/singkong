// Runs a controller program in the browser, off the page's own thread: the chip, the board, the motor, the battery, a
// battery pack on each line, the display, the wheel, a rider and the suspension. The page sends the controller file once,
// then the rider's lean, the buttons and the settings; this sends back the state of the ride. If the page also sends a
// display file, KingSong's display program runs too, on a second simulated chip joined to the controller's by their wire
// (engine/rig.js, engine/displaychip.js), in place of our small model of the display. With a battery file and the bootloader (parts.packFile,
// packBoot) KingSong's battery program runs in both packs, on two more chips (engine/realpack.js). The rider's weight and
// height come with the controller file, and the battery's level; one of the chargers can be plugged in and out (engine/charger.js),
// { charger: its id, or null for out }, but only while the wheel is parked on its stand, and with one in it cannot be stood up;
// and the two packs report the battery model's state. The rider's weight and height: the wheel and the suspension's load are made for that rider when a ride starts,
// and for another one while it goes on ({ swap: the rider }), if the wheel is slower than 4 km/h. The answer is { swapped: { rider, done } }.
// With KingSong's display program, the page may also choose the sound on the display chip's microphone input: a test tone, a sweep, or
// samples from the computer's microphone, which the page sends as they come (engine/microphone.js). They are kept for a
// quarter of a second at most, and go nowhere but to the simulated chip.
// Beside the paved road runs a dirt road with bumps and jumps (engine/track.js, engine/dirt.js): there the state also says how long the wheel
// has been in the air and what the last obstacle did.
// A ride starts with the wheel on its stand and switched off: the chip is made ready, but runs nothing until the power button is
// pressed. With { on: true } it starts switched on, upright and balancing with its rider: the tests that are about riding start so.
// The rider steps off when the program has stopped the motor for the lift switch, or because the wheel is switched off: with nobody on it the wheel tips back onto its stand
// (engine/wheel.js). Brought upright again ({ upright } or { stand }), it is held by a hand until the program balances, and the rider is back.
// The page's lean is how far the rider's weight is ahead of the vertical: the rider keeps their own balance when the pedals tilt (POISE in
// engine/rider.js). With no rider it is how far the wheel's own weight is ahead of its upright line.
// The wheel has two batteries side by side, each behind the pack on its own line, 3 and 4 (engine/supply.js). { battery: { line: 3 or 4, fitted: false } } takes one
// out, with its pack, and true puts it back; the last one stays in. The state's `batteries` tells how each stands: { line, fitted, on, volts, amps, level }; on: its output is on.
// The suspension's settings come as { suspension: its damping } and { spring: the rate and preload of the spring behind the linkage }.
// Commands of KingSong's app (settings.js) go to the program on its serial line 1, whole and one after another, through the one
// queue that the phone link uses too (bluetooth/inbox.js). While the page's Wheel settings panel is open, what the wheel holds
// is read from the chip's memory (store.js) and sent as `settings`, with its counters, when it has changed. Every state has `dials`: the speed limit,
// motor drive and warning bits the program works with now, read there too, or null while it is off. { odometer: metres } sets the
// odometer in the chip's flash (odometer.js), which no command does; the answer is { wound: { metres, done } }.
// While the page's Architecture panel is open it also sends, ten times a second of the wheel's time, what passed between the parts.
// While a Flash or RAM card of that panel, or the external flash's, is open ({ memory: true }), what lies in them goes there twice a second (memory.js, external.js).
// If the page asks for the phone link, the wheel's Bluetooth line is joined to a socket on this computer, behind which
// sim/bluetooth/run.sh page has a real radio: a phone app then talks to this wheel (bluetooth/link.js).
import { Board, factory } from '../engine/board.js'
import { Motor, S16 } from '../engine/motor.js'
import { Drive } from '../engine/drive.js'
import { Supply, halves } from '../engine/supply.js'
import { Wheel } from '../engine/wheel.js'
import { Crash } from '../engine/crash.js'
import { ridden as carrying, RIDERS, POISE } from '../engine/rider.js'
import { Display, connect as show } from '../engine/display.js'
import { Pack, connect as plug } from '../engine/pack.js'
import { ROADS } from '../engine/suspension.js'
import { suspended } from '../engine/linkage.js'
import { Dirt } from '../engine/dirt.js'
import { track, height, PAVED } from '../engine/track.js'
import { Rig } from '../engine/rig.js'
import { Charger, CHARGERS } from '../engine/charger.js'
import { attach } from '../engine/displaychip.js'
import { realPack, join, pair, settle, BEAT } from '../engine/realpack.js'
import { Microphone } from '../engine/microphone.js'
import { soon, Beat } from './pace.js'
import { Chips, recipe, storage } from './chips.js'
import { Counters } from './counters.js'
import { Link, address } from '../bluetooth/link.js'
import { Inbox } from '../bluetooth/inbox.js'
import { Store } from './store.js'
import { wind } from './odometer.js'
import { Memories } from './memory.js'
import { look } from './external.js'

let board, wheel, drive, timer, display, motor, battery, packs
const charger = new Charger()                      // what is in the charging ports, or was last
let rig = null, real = null                        // with a display or battery file: the rig that runs the chips; and the real display on it
let cells = null                                   // with a battery file: the two real packs, for lines 3 and 4
let who = RIDERS[0], aboard = true                 // the ride's rider (a mass of 0: nobody), and whether they are on the wheel now
let lift = false, picked = false                   // the lift switch is held; the wheel was brought upright by hand since it was last pressed
let parking = null                                 // when the page's Park button was pressed, in the wheel's time; null when it is not parking
let asleep = false                                 // the chip is ready and has not been started yet: the wheel is switched off since the ride began
let fault = 0                                      // why the program stopped the charging: the last error it showed since, 0 for none
let woken = -Infinity                              // when the chip was last started, in the wheel's time
let calm = 0                                       // seconds that the motor has hardly pushed against that hand
let ridden = 0                                     // seconds the wheel has lived through, over every power-on
let cost = 0                                       // milliseconds of this computer's time for 20 ms of the wheel's, smoothed
let fitted = { 3: true, 4: true }                  // which of the two batteries are in the wheel, by their packs' lines; kept from ride to ride
let parts = {}                                     // what the battery and the display call themselves
let road = ROADS.smooth
let daylight = 0.5                                 // the light sensor's level, from the page's time of day
let beeps = 0                                      // how many times the beeper's pin went high
const microphone = new Microphone()                // the sound on the real display's microphone input: off unless the page says
const counters = new Counters()                    // what passes between the parts, for the Architecture panel
let watched = false, since = 0                     // whether that panel is open, and steps since the last look for this panel and for Wheel settings
let memories = null, looking = false, looks = 0    // the watch over the chips' memory, whether a Flash or RAM card is open, and samples since it was last sent
const inbox = new Inbox()                          // the one way into serial line 1, for the Wheel settings panel and the phone link
let store = null, shown = null                     // reads the settings of this ride's program; what the page was last told, null while its panel is closed
const CALM = 2                                     // newton metres: a motor that pushes less than this against the hand is taken to balance; made up
const STEEP = 20 / 180 * Math.PI                   // a wheel that leans less than this to the side can still go back onto its stand; made up
const STARTING = 5                                 // seconds after the chip's start in which the motor's outputs being on does not yet mean that it balances; made up
const WALK = 0.83                                  // metres a second, 3 km/h: up to here a rider can step off when the motor stops; made up
const SAMPLE = 5                                   // a sample every so many steps: ten a second
const suspension = suspended(0)                    // KingSong's travel and spring behind an even linkage; the load comes with the rider
const chips = new Chips({ store: storage(), make: factory, recipe: globalThis.indexedDB ? recipe() : null })       // made chips, kept by this browser
// The wheel's serial number: plainly made up, in case a phone app passes it on. The 3 makes it a Pro to the program: with 1 or 2 there its
// Bluetooth name lacks "Pro", and only with 3 or 4 does it take speeds above 50 km/h (docs/controller/reference.md, "The odometer")
const SERIAL = 'KSSE63SIMULATED00'
const dirt = new Dirt(suspension, track)           // the dirt road beside the paved one: on it the ground and the suspension act on the ride, and the wheel can leave the ground
// The link to a phone, through the radio that run.sh page starts. Off until the page asks; then the page is told how it stands
const link = new Link({ open: url => new WebSocket(url), tell: status => postMessage({ radio: status }), inbox, note: (name, by) => counters.note(name, by), about: { serial: SERIAL } })

// The ground under a corner of a tumbling wheel, or under its rider: the height, and the slope ahead and to the right
const under = (x, z) => track.on(z) ? track.ground(x, z) : road === ROADS.smooth || Math.abs(z) > PAVED ? LEVEL : [road(x), (road(x + 0.01) - road(x - 0.01)) / 0.02, 0]
const LEVEL = [0, 0, 0]
// Does the program drive this motor output now? Not without power: a chip that lost it keeps its timer's last settings (machine.cut)
const drives = n => !board.off && timer.drives(n)

// The state the 3D view draws
const state = () => ({ x: wheel.place[0], z: wheel.place[1], heading: wheel.heading, roll: wheel.roll, pitch: wheel.pitch, lean: wheel.lean, ahead: wheel.pitch + wheel.lean,
  spin: wheel.position / wheel.radius, kmh: wheel.velocity * 3.6, torque: drive.torque, amps: drive.current, volts: asleep ? battery.volts(0) : drive.volts,
  driven: drives(1) && drives(2) && drives(3), fallen: wheel.fallen, crash: wheel.fallen ? wheel.crash.shown() : null, parked: wheel.parked, aboard, held: wheel.held, time: ridden, cost,
  powered: board.powered, shown: board.powered ? display.status : null, real: real && board.powered ? real.picture() : null, headlight: board.powered ? board.headlight : 0, beeps, voice: counters.voice,
  ground: dirt.air ? suspension.bottom : height(...wheel.place, road), air: dirt.air, obstacle: dirt.last, knees: suspension.knees ? suspension.knees.bent - suspension.knees.stance : 0, rise: suspension.rise, used: suspension.used, hits: suspension.hits,
  plugged: charger.plugged, charging: drive.charging, halted: Boolean(board.machine.stopped), dials: store.dials(board), stopped: !board.charging, fault, level: battery.charge,
  batteries: battery.shown.map((b, n) => ({ line: 3 + n, ...b })) })

// Power-on: a board with this flash, the display and a pack on each battery line, the motor between it and the wheel,
// the light sensor at the page's daylight, and a count of the beeper's beeps.
// external: the external flash's contents; as it is given here it goes on with what the last board's had
function power(flash, external = board?.external?.contents()) {
  asleep = false; woken = ridden; board = new Board(flash, { external }); timer = board.machine.parts.timer1
  // The display: KingSong's program on its own chip if the page gave a file, started together with the controller; else our
  // model. With the program, `display` is our model all the same, only listening: it reads the controller's messages for the page's words
  rig = parts.displayFile || cells ? new Rig(cells ? { quantum: BEAT } : {}) : null; rig?.add(board.machine)
  if (parts.displayFile) { real = attach(rig, board, parts.displayFile); display = real.heard; real.machine.sound = seconds => microphone.level(seconds) }
  else { real = null; display = show(board, new Display(parts.display ? { version: parts.display } : {})) }
  packs = {}
  // The packs: KingSong's program on two chips of their own if the page gave a file. They were on before the wheel and live on when it is switched off
  if (cells) { cells.forEach((pack, n) => { join(rig, board, 3 + n, pack); packs[3 + n] = pack }); pair(rig, ...cells); battery.into(rig); battery.plug(charger.plugged) }
  else for (const line of [3, 4]) { packs[line] = plug(board, line, new Pack(parts.pack ? { name: parts.pack } : {})); packs[line].fitted = fitted[line] }
  drive = new Drive(board, { motor, battery, load: wheel, charger })
  board.daylight(daylight); board.lifted(lift)
  board.machine.parts.serial1.sent = byte => link.heard(byte)                 // the Bluetooth line: nowhere, unless the link is on
  inbox.attach(board); link.attach(board)
  board.machine.parts.pinsB.watch(8, level => { if (level === 1) { beeps++; counters.note('beeps') } })       // the beeper, on pin B8
  counters.attach(board, { display, real, packs, drive, wheel, suspension, charger })
  memories.attach({ controller: board.machine, display: real?.machine }, () => ridden)
  postMessage({ made: { pack: cells ? null : packs[3].name, display: real ? null : display.version } })       // what the models call themselves; no model answers where KingSong's program runs
}

// Put the ride's rider on the wheel or take them off: the weight that tilts and the load on the suspension change with it
function mount(on) {
  const load = carrying(on ? who : { mass: 0, height: 0 })
  aboard = on && who.mass > 0; wheel.carry(load.wheel); suspension.mass = load.carried; wheel.poise = aboard ? POISE : null; wheel.lean = wheel.asked = wheel.tip = 0; wheel.stopping = wheel.pushing = false
}

// Bring a wheel that rests on its stand, or is on its way there, upright by hand, but not with the charger's cable in it. The program is left as it is: it starts to balance by itself if it will
function upright() { if (!charger.plugged && (wheel.parked || wheel.loose)) { picked = true; wheel.loose = false; wheel.raise() } }

// Plug in one of the chargers by its id, or take it out with null. In only on the stand: nobody rides off with a cable in.
// This is the page's rule; KingSong's program goes on balancing when a charger is plugged in (docs/controller/reference.md, "Charging")
function supply(id) {
  const kind = CHARGERS.find(k => k.id === id)
  if (!kind) { charger.plugged = false; return }
  if (!wheel.parked || charger.plugged) return
  charger.become(kind); charger.plugged = true; fault = 0
  if (!board.powered) { if (asleep) { asleep = false; woken = ridden } else power(board.flash()) }                     // a charger wakes a wheel that is off: likely the board gets its supply from it
}

// Who holds the wheel, after each step: the motor, a hand, or nobody, and then it goes onto its stand
function handle() {
  const driven = drives(1), still = Math.abs(wheel.velocity) < 0.3
  if (wheel.fallen) { wheel.loose = false; suspension.mass = carrying({ mass: 0, height: 0 }).carried; return }           // the rider is off it, and the crash goes on by itself
  if (driven) {                                      // the program has the wheel: the hand lets go, once it is upright, and the rider is back
    // brought up by hand, the wheel first aims for the tilt it started at and goes to level at 5 degrees a second
    // (docs/controller/reference.md): the hand keeps it until the motor has stopped pushing against it
    calm = Math.abs(drive.torque) < CALM ? calm + 0.02 : 0
    // just started, the program has the motor's outputs on for 1.2 s, then off for 0.4 s, before it balances (2.55): the hand waits that out
    const enough = ridden - woken < STARTING ? 1.5 : 0.3
    if (wheel.held && board.powered && !wheel.raising && (!picked || calm > enough)) { wheel.held = picked = false; if (!aboard && who.mass) mount(true) }
  } else {
    calm = 0
    if (lift && still && !picked) {                  // the program has stopped for the lift switch: the rider steps off and lets it go
      if (aboard) mount(false)
      wheel.held = false
    // it has stopped for another reason, such as the power button: the rider steps off and lets go. The program stops the motor some 2.5 s
    // before the power goes; a rider who stayed on until then was on a wheel that nobody balanced, and fell with it.
    // Faster than a walk, or tilted far already, nobody steps off in time: then it falls
    } else if (aboard && !wheel.held && Math.abs(wheel.velocity) < WALK && Math.abs(wheel.pitch) < STEEP && Math.abs(wheel.roll) < STEEP) mount(false)
  }
  // leaning well to the side it falls over that way: the program cuts the motor at 40 degrees of it, and no stand catches that
  const loose = !aboard && !driven && !wheel.held && !wheel.parked && Math.abs(wheel.roll) < STEEP
  if (loose && !wheel.loose) wheel.lean = wheel.asked = wheel.tip = 0
  wheel.loose = loose
}

// Stand a fallen wheel up, with everything as at the start of a ride: the wheel upright and still with the rider straight,
// the motor without current, the suspension at rest, and the controller switched off and on again with a hand on the
// wheel until it balances. The program's own state after a fall (motor off, alarms) is gone with the restart; what it
// saved in flash stays. Where the wheel is on the road, the battery's charge and the count of hard hits are kept
function stand() {
  mount(true); picked = false
  Object.assign(wheel, { fallen: false, parked: false, loose: false, raising: 0, held: true, pitch: 0, rate: 0, roll: 0, rollRate: 0, yawRate: 0, velocity: 0, acceleration: 0, lean: 0, asked: 0, tip: 0, balancing: true })
  motor = new Motor(S16.motor); suspension.settle()
  postMessage({ say: 'Standing it up and switching on…', busy: true }); said = ''
  power(board.flash())
  board.button(true); run(1.5); board.button(false); run(2.5); wheel.held = false
}

// Another rider in this ride's place, or nobody (a mass of 0). Only slower than this [m/s], 4 km/h, the owner's choice. The program is
// not told and not restarted: the weights change under it, and the suspension moves to the new load by itself. The wheel's speed and tilt stay.
// Whoever is off the wheel (it is parked, held up by a hand, or fallen) is only replaced: the new rider is the one who steps on later.
// number: the page's number for this request, given back with the answer
const CHANGING = 4 / 3.6
function swap(rider, number) {
  const done = Math.abs(wheel.velocity) < CHANGING
  if (done) {
    who = rider
    const alone = !aboard && drives(1) && !wheel.held && !wheel.parked && !wheel.loose && !wheel.fallen       // balanced by the program with nobody on it
    if (wheel.fallen) aboard = aboard && who.mass > 0
    else if (aboard && who.mass) { const load = carrying(who); wheel.carry(load.wheel); suspension.mass = load.carried }        // one for the other: the lean stays as the keys have it
    else if (aboard) { mount(false); if (!drives(1)) wheel.held = false }               // off, and with no motor the wheel goes onto its stand
    else if (alone && who.mass) mount(true)
  }
  postMessage({ swapped: { rider, done, number } })
}

// The same with a chip that has not been started: only what a hand does to the wheel, a millisecond at a time, without a motor
function still(seconds) { for (let k = Math.round(seconds * 1000); k > 0; k--) wheel.step(0.001, 0) }

// Let this many seconds of the wheel's time pass: on the controller's chip alone, or on both chips in step
const run = seconds => { if (asleep) still(seconds); else if (rig) rig.run(seconds); else board.run(seconds) }

// 20 ms of the wheel's time: the chip and the wheel, then the suspension over the road covered in that time
function step() {
  const began = performance.now(), from = wheel.place
  // Parking for the rider (the page's Park button): brake to a standstill with the lift switch held, as a rider does by hand, until
  // the program has stopped the motor and the wheel is on its stand; given up after 8 s, or if it falls
  if (parking !== null) { if (wheel.parked || wheel.fallen || ridden - parking > 8) { parking = null; lift = false; board.lifted(false) } else if (aboard) wheel.stopping = true }
  dirt.time = 0; dirt.rider = wheel.crash.who = aboard ? who : null; run(0.02); ridden += 0.02
  // each pack reports its own battery: volts, current and level
  if (!cells) for (const [n, { volts, amps, level }] of battery.shown.entries()) packs[3 + n].reads(volts, amps, level)
  // The program asked for a restart of its chip, as it does for the level calibration, and then switches off. That calibration must not
  // happen on the stand: 64 degrees back the program waits, and less than 60 it would take for level. A hand holds the wheel upright from here until it balances again
  if (board.machine.system.resetAsked) { power(board.flash()); if (!wheel.parked && !wheel.loose && !wheel.fallen) { wheel.raise(); picked = true } }
  // (on the dirt road the wheel has moved the suspension itself: only what is left of the 20 ms)
  for (let k = 1 + Math.round(dirt.time * 1000); k <= 20; k++) suspension.step(0.001, height(from[0] + (wheel.place[0] - from[0]) * k / 20, from[1] + (wheel.place[1] - from[1]) * k / 20, road))
  link.step(ridden); if (!asleep) inbox.step()                    // the link first: its answer to the program's question for the module's name goes ahead
  cost += (performance.now() - began - cost) * 0.1
  handle()
  // the program takes an error off the display for about a second in every ten: it is kept while the current stays stopped
  fault = !charger.plugged ? 0 : (board.powered && display.status?.error) || (board.charging ? 0 : fault)
}

// While the page's Wheel settings panel is open: tell the page what the wheel's memory holds, when that has changed
function tell() {
  if (store.known) counters.note(board.powered ? 'settingsRead' : 'settingsFlashRead')       // where store.js looks: RAM while the wheel is on, flash while it is off
  const settings = store.read(board), distance = store.counters(board), text = JSON.stringify([settings, distance])
  if (text !== shown) { shown = text; postMessage({ settings, distance, version: store.version }) }
}

// Set the odometer: write it into the chip's flash and, if the program is running, start it again at once, as it would write its own copy
// back. Not while the wheel rolls, falls or is held by a hand, and not with the lift switch held or a charger in; switched off, always
function odometer(metres) {
  const { powered } = board, balances = drives(1) && !wheel.held && !wheel.fallen && !lift && Math.abs(wheel.velocity) < WALK
  const done = store.known && (!powered || !charger.plugged && (wheel.parked || balances)) && wind(board, metres)
  if (done) { memories.wound(ridden); counters.note('odometerSet') }
  if (done && powered && wheel.parked) { power(board.flash()); board.button(true); run(1.5); board.button(false); run(2.5) } else if (done && powered) stand()
  postMessage({ wound: { metres, done } })
}

// Tell the page what lies in the chips' memory
function remember() { looks = 0; postMessage({ memory: [...memories.look(ridden), look(board.external, counters.totals)] }) }

let back = false                                   // the pedals are tilted back at speed, as when the program slows the rider down
let said = ''                                      // what the page was last told of the ride; forgotten when a notice comes in between
// Keep the wheel's time in step with the clock on the wall, a fiftieth of a second at a time
// The page is out of sight: the ride waits, and goes on from where it was when the page is seen again
let paused = false, resume = null
function pause(on) { paused = on; if (!on && resume) { const go = resume; resume = null; go() } }

let ended = false                                  // the loop has ended, as the chip stopped: take() starts it again once there is a new chip
function ride() {
  ended = false
  const now = () => performance.now() / 1000, beat = new Beat(now(), ridden)
  said = ''
  const turn = () => {
    if (paused) { resume = turn; return }
    let ran = 0
    while (beat.wait(now(), ridden) < 0 && ran < 3) {        // if the computer is too slow, the ride runs slow
      step(); ran++; postMessage({ state: state() })
      if (++since < SAMPLE) continue
      since = 0
      if (shown !== null) tell()                    // also before the first power-on: what the made chip has in flash
      if (watched) postMessage({ activity: counters.sample(ridden) })
      if (looking && ++looks >= 5) remember()
    }
    const refused = lift && drives(1) && Math.abs(wheel.velocity) > 0.3        // the switch is held and the program rides on
    // from 4 degrees back above 15 km/h, until they are within 2 degrees again: made up, only for the page's words
    back = aboard && drives(1) && !wheel.fallen && wheel.velocity * 3.6 > (back ? 10 : 15) && wheel.pitch < (back ? -2 : -4) / 180 * Math.PI
    const dead = cells?.findIndex(pack => pack.machine.stopped) ?? -1
    const say = board.machine.stopped ? `The chip stopped: ${board.machine.stopped}`
      : dead >= 0 ? `The chip of the pack on line ${3 + dead} stopped: ${cells[dead].machine.stopped}`
      : wheel.parked && charger.plugged ? 'The charger is in, and the motor is off. Take the charger out before you stand the wheel up.'
      : wheel.parked && !board.powered ? 'The wheel is off, resting on its stand. Hold the power button for two seconds to switch it on.'
      : wheel.parked ? `The wheel is on its stand. ${lift ? 'Let go of the lift switch, then stand it up' : 'Stand it up'} to ride.`
      : wheel.held && picked && !board.powered ? 'The wheel is off and upright. Hold the power button for two seconds to switch it on.'
      : wheel.held && picked && lift ? 'The wheel is upright. Let go of the lift switch, and it balances.'
      : wheel.held && picked ? 'Standing the wheel up…'
      : refused ? 'The lift switch is held, but the program keeps driving: it stops the motor only if the switch is pressed at a standstill. Let go of it, stop the wheel, then hold it again.'
      : wheel.fallen ? (wheel.crash.done ? wheel.crash.story() : 'Going down…')
      : !board.powered ? 'The wheel is off. Hold the power button for two seconds to switch it on.'
      : back ? 'The program tilts the pedals back to slow you down. A new wheel does this from 24 km/h; Wheel settings can raise its speed limit.'
      : drives(1) ? 'Riding. Lean with the arrow keys, brake to a stop with the space bar.' : wheel.held || aboard ? 'Switched on, the motor is off.' : 'The motor is off, and the wheel goes onto its stand.'
    if (say !== said) { said = say; postMessage({ say, hint: wheel.fallen ? wheel.crash.done : (wheel.parked || !board.powered || refused || back || (wheel.held && picked)) }) }       // hint: what to do next, shown even with every panel closed
    if (board.machine.stopped) { ended = true; return }
    // behind the clock: go on at once, after the page's messages; in step with it: sleep until the next 20 ms are due
    if (ran === 3) soon(turn)
    else setTimeout(turn, Math.max(0, beat.wait(now(), ridden) * 1000))
  }
  turn()
}

// Start a ride with the controller program in this message: on a chip kept from before, or on one that is made now
async function begin(data) {
  parts = data.parts ?? {}
  if (data.daylight !== undefined) daylight = data.daylight
  // its first power-on, upright: the program sets up its motion sensor and switches itself off
  const made = await chips.get(data.firmware, { serial: SERIAL }, () => postMessage({ say: 'Getting the wheel ready. The first time takes about ten seconds…', busy: true }))
  postMessage({ chip: { kept: made.kept } })
  link.about.controller = data.name ?? null; store = new Store(data.firmware); memories = new Memories(data.firmware, parts.displayFile)
  who = data.rider ?? RIDERS[0]; aboard = who.mass > 0; lift = picked = false
  const rider = carrying(who)
  wheel = new Wheel(rider.wheel); wheel.poise = aboard ? POISE : null; wheel.terrain = dirt; wheel.crash = Object.assign(new Crash(), { ground: under, bog: track.bog }); dirt.last = null; motor = new Motor(S16.motor)
  cells = null
  if (parts.packFile) {                              // two packs with KingSong's battery program, on for a while when the wheel is there
    postMessage({ say: "Getting the wheel ready. KingSong's battery program runs for 15 seconds of its own time first…", busy: true })
    cells = [3, 4].map(() => realPack(parts.packFile, { below: parts.packBoot })); if (data.level !== undefined) for (const pack of cells) pack.cells.charge.fill(data.level)
    settle(cells)
  }
  battery = new Supply(cells ?? halves(), cells && new Rig())
  for (const line of [3, 4]) battery.fit(line - 3, fitted[line])
  if (data.level !== undefined) battery.charge = data.level
  charger.plugged = false
  Object.assign(suspension, data.suspension, { mass: rider.carried, hits: 0 }); Object.assign(suspension.spring, data.spring); suspension.settle()
  power(made.flash, [])                              // a new ride starts with an erased external flash
  if (data.on) { wheel.held = true; board.button(true); run(1.5); board.button(false); run(2.5); wheel.held = false; ridden = 4 }
  else { asleep = true; mount(false); suspension.settle(); wheel.parked = true; wheel.pitch = -wheel.stand; ridden = 0 }
}

let waiting = null                                 // messages that came while a ride was being made ready; null when none is
self.onmessage = async ({ data }) => {
  if (waiting) { waiting.push(data); return }
  if (data.firmware) {
    waiting = []
    try { await begin(data) } catch (error) { setTimeout(() => { throw error }); return }      // thrown outside the promise, so that the page hears of it
    const came = waiting; waiting = null
    take(data); for (const message of came) take(message)
    ride()
  } else take(data)
}

// Take one of the two batteries out of the wheel, with its pack, or put it back. The last one stays in
function fit({ line, fitted: yes }) {
  if (fitted[line] === undefined || (!yes && !fitted[7 - line])) return
  fitted[line] = packs[line].fitted = Boolean(yes); battery.fit(line - 3, fitted[line])
}

// One message from the page
function take(data) {
  if (data.sound) { microphone.push(data.sound); return }
  if (data.microphone) microphone.set(data.microphone.mode, data.microphone.sound)
  if (data.watch !== undefined) watched = data.watch
  if (data.pause !== undefined) pause(data.pause)
  if (data.settings !== undefined) shown = data.settings ? '' : null       // the Wheel settings panel was opened or closed
  if (data.radio) { if (data.radio.key !== undefined) link.connect(address(data.radio.key)); else link.disconnect() }
  if (data.memory !== undefined) { looking = data.memory; if (looking && board) remember() }
  if (!wheel) return
  if (data.lean !== undefined || data.tip !== undefined) counters.note('leanChanges')
  if (aboard || !who.mass) {                         // a rider who has stepped off does not lean; with no rider at all the keys push the wheel
    if (data.lean !== undefined) { wheel.asked = data.lean; if (!wheel.poise) wheel.lean = data.lean }
    if (data.tip !== undefined) wheel.tip = data.tip
    if (data.stopping !== undefined) wheel.stopping = data.stopping
    if (data.pushing !== undefined) wheel.pushing = data.pushing
  }
  if (data.lifted !== undefined) { if (data.lifted && !lift) picked = false; lift = data.lifted; board.lifted(lift) }
  if (data.upright) upright()
  if (data.button !== undefined) {
    if (data.button && !board.powered) { if (asleep) { asleep = false; woken = ridden } else power(board.flash()) }      // pressed while off: the chip starts from the beginning
    board.button(data.button)
  }
  if (data.charger !== undefined) supply(data.charger)
  if (data.level !== undefined && !data.firmware) battery.charge = data.level     // the battery's level set by hand: nothing a wheel can do
  if (data.battery) fit(data.battery)
  if (data.park && !parking && drives(1) && !wheel.held && !wheel.fallen && Math.abs(wheel.velocity) < WALK) { parking = ridden; picked = false; lift = true; board.lifted(true) }
  if (data.stand) { if (board.machine.stopped && !charger.plugged) stand(); else if (wheel.parked || wheel.loose || (picked && wheel.held)) upright(); else if (wheel.fallen) stand() }       // riding as it should: nothing to stand up, and no restart
  if (!asleep) for (const bytes of data.commands ?? []) { inbox.put(bytes); counters.note('settingsSent', bytes.length) }
  if (data.odometer !== undefined) odometer(data.odometer)
  if (data.suspension) Object.assign(suspension, data.suspension)
  if (data.spring) Object.assign(suspension.spring, data.spring)
  if (data.daylight !== undefined) { daylight = data.daylight; board?.daylight(daylight) }
  if (data.swap) swap(data.swap, data.number)
  if (data.road) road = ROADS[data.road] ?? ROADS.smooth
  if (ended && !board.machine.stopped) ride()        // a new chip after the last one stopped: the ride goes on
}
