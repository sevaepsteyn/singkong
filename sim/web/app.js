// The page: runs a controller program live with a chosen rider, and shows the ride in the 3D view with readings and charts.
// Recorded rides are switched off here for now (docs/simulator.md, "Future"); sim/record.mjs still makes them.
import { Scene } from './scene.js'
import { offered } from './corner.js'
import { leaned, tapped } from './keys.js'
import { Held } from './held.js'
import { Programs, OWN } from './programs.js'
import { Banner } from './banner.js'
import { gltf, read } from './gltf.js'
import { riderParts, aboard } from './rider.js'
import { groups, arrange, restored, watched, shadows } from './fallen.js'
import { lying, toppled } from './model.js'
import { STAND } from '../engine/wheel.js'
import { available, bytes, parts, displayFiles, displayBytes, batteryFiles, batteryBytes, BOOTLOADER } from './firmware.js'
import { sides, drawStrips } from './real.js'
import { dots, lights } from './screen.js'
import { sky } from './sky.js'
import { Meter } from './meter.js'
import { History } from './history.js'
import { spoken, Heard, Speaker, outputs } from './sound.js'
import { differs } from './pace.js'
import { storage } from './chips.js'
import { suspended, POUND_INCH } from '../engine/linkage.js'
import { ridden, RIDERS } from '../engine/rider.js'
import { feet, metres, pounds, kilograms, number, refused, heavy, named, same, keep, found } from './custom.js'
import { gauge } from './gauge.js'
import { limitNow, driveNow, warningsNow, lowered, overloaded, explained } from './dials.js'
import { obstacleRows } from './obstacle.js'
import { crouch } from './crouch.js'
import { Drawing } from './drawing.js'
import { Activity } from './activity.js'
import { thresholds } from './architecture.js'
import { tag, preferred, WORDS } from './status.js'
import { changelog } from './changes.js'
import { taking, CHOICES, carriers, label, plug, played, charged, told as says, fit } from './choices.js'
import { popouts } from './windows.js'
import { panels } from './panels.js'
import { CHARGERS } from '../engine/charger.js'
import { refusal, doing, kindOf, rows as chargingRows } from './charging.js'
import { MicrophoneControl } from './microphone.js'
import { Player, needs, sentence as needed } from './music.js'
import { Radio } from './radio.js'
import { plain } from './image.js'
import { Remote, sentence } from './remote.js'
import { controls, counters } from './remotepanel.js'
import { Newest, answered } from './newest.js'

// An element of the page by its id. A panel can be in a window of its own (windows.js): its elements are found there
const $ = popouts({ say: text => bar.notice(text) })
const bar = new Banner(text => { $('banner').hidden = !text; $('banner').textContent = text ?? '' })
const scene = new Scene($('view'))
// The wheel's parts come from our model file (made by models/build.mjs from wheel.js); the rider is built for a height and weight
const wheelModel = read(await (await fetch(new URL('./models/s16-pro.gltf', import.meta.url))).json())
// The wheel alone, in its own small view: a second picture of the same ride, looked at from nearer and lower
const alone = Object.assign(new Scene($('wheel-view')), { aim: 0.32, distance: 1.7, around: 2.3, above: 0.3 })
let rider = RIDERS[0]                              // the rider on the wheel now
let figure, down                                   // what the main view has: the rider's figure (null for nobody), and the side a fallen wheel lies on (0: up)
const DEGREES = 180 / Math.PI

let live = null                  // the worker that runs a controller program, and its latest state
// A wheel on its stand and switched off: how a ride starts, and what is shown before one does
const RESTING = { x: 0, z: 0, heading: 0, roll: 0, pitch: -STAND, parked: true, aboard: false, lean: 0, spin: 0, kmh: 0, torque: 0, amps: 0, volts: 84, driven: false, fallen: false, ground: 0, rise: 0.0824 }      // rise: on its stand, with nobody on it
let state = { ...RESTING }

// The panels: open and close from the buttons, drag by the heading, and stay in the window (panels.js)
panels($)


// ---- looking around ----------------------------------------------------------------------------------------------------

// Drag a view to turn its camera, and scroll to move it nearer, between two distances [m]
function look(view, scene, nearest, farthest, turned = () => {}) {
  view.addEventListener('pointerdown', down => {
    turned()
    view.setPointerCapture(down.pointerId)
    let x = down.clientX, y = down.clientY
    // the usual way of a view that circles a thing: what is seen follows the pointer, to the side and up and down, as if grabbed
    const move = e => { scene.around += (e.clientX - x) * 0.006; scene.above = Math.max(0.02, Math.min(1.4, scene.above + (e.clientY - y) * 0.005)); x = e.clientX; y = e.clientY }
    view.addEventListener('pointermove', move)
    view.addEventListener('pointerup', () => view.removeEventListener('pointermove', move), { once: true })
  })
  view.addEventListener('wheel', e => { e.preventDefault(); scene.distance = Math.max(nearest, Math.min(farthest, scene.distance * Math.exp(e.deltaY * 0.001))) }, { passive: false })
}
// The Wheel panel's views: straight on from four sides, and "3D", the slanted view it opens with and any view turned by hand.
// Angles are around the wheel from straight behind, and above the level [rad]
const LOOKS = { front: [Math.PI, 0.02], top: [0, 1.5], rear: [0, 0.02], side: [Math.PI / 2, 0.02], free: [2.3, 0.3] }
const looking = name => { for (const button of document.querySelectorAll('[data-look]')) button.classList.toggle('on', button.dataset.look === name) }
for (const button of document.querySelectorAll('[data-look]')) button.addEventListener('click', () => { [alone.around, alone.above] = LOOKS[button.dataset.look]; looking(button.dataset.look) })
look($('view'), scene, 1.6, 30); look($('wheel-view'), alone, 0.8, 6, () => looking('free'))

// ---- readings and charts -----------------------------------------------------------------------------------------------

const READINGS = [
  ['Speed', s => `${s.kmh.toFixed(1)} km/h`],
  ['Pedals tilted', s => `${(s.pitch * DEGREES).toFixed(1)}°`],
  ['Rider leaning', s => (s.aboard === false || s.fallen) && rider.mass ? 'off the wheel' : `${((s.ahead ?? s.pitch + s.lean) * DEGREES).toFixed(1)}°`],
  ['Lean to the side', s => `${(s.roll * DEGREES).toFixed(1)}°`],
  ['Motor torque', s => `${s.torque.toFixed(0)} N·m`],
  ['Battery current', s => `${(s.amps - (s.charging ?? 0)).toFixed(1)} A`],
  ['Battery level', s => `${((s.level ?? 1) * 100).toFixed(1)} %`],
  ['Battery voltage', s => `${s.volts.toFixed(1)} V`],
  ['Motor', s => s.fallen ? (s.crash?.stands ? `stuck in the sand${s.driven ? ', still balancing' : ''}` : 'fallen') : s.parked ? 'off, on its stand' : s.driven ? 'driving' : 'off', s => s.fallen || !s.driven],
  ['Speed limit', s => limitNow(live && s.dials, s.driven), s => s.driven && lowered(live && s.dials)],
  ['Motor drive', s => driveNow(live && s.dials), s => overloaded(live && s.dials)],
  ['Warnings', s => warningsNow(live && s.dials), s => live && s.dials?.warnings.length],
]
// A list of names and values in a panel: rows of [name, text(state), warn(state)]. Returns the function that fills it in
function readout(id, rows) {
  const cells = rows.map(([name]) => { const dt = document.createElement('dt'), dd = document.createElement('dd'); dt.textContent = name; $(id).append(dt, dd); return dd })
  const fresh = rows.map(() => differs())            // a cell is written only when its text changes
  return () => rows.forEach(([, text, warn], k) => { const words = text(state); if (fresh[k](words)) cells[k].textContent = words; cells[k].classList.toggle('warn', Boolean(warn?.(state))) })
}
const showRows = readout('reading-list', READINGS), freshNotes = differs()
// The rows, and under them in full words what lowers the limit and what the beeps mean, when there is something
function showReadings() {
  showRows()
  const notes = explained(live ? state.dials : null, state.driven).join('\n')
  if (freshNotes(notes)) $('reading-say').textContent = notes
}

// ---- how fast it runs ----------------------------------------------------------------------------------------------------

const frames = new Meter(2), pace = new Meter(3)
let pictures = 0
const showSpeed = readout('speed-list', [
  ['Ride against the clock', () => !live ? 'no ride' : pace.rate === null ? 'measuring…' : `${pace.rate.toFixed(2)} × real time`, () => slow()],
  ['Frames a second', () => frames.rate === null ? '…' : frames.rate.toFixed(0), () => frames.rate !== null && frames.rate < 30],
  ['Work for 20 ms of the ride', s => live && s.cost !== undefined ? `${s.cost.toFixed(1)} ms` : 'none', s => live && s.cost > 20],
  ['The chip in this ride', () => !live || live.kept === undefined ? 'none yet' : live.kept ? 'kept from before' : 'newly made'],
  ["The wheel's time", s => live && s.time !== undefined ? `${s.time.toFixed(1)} s` : 'no ride'],
])
// Throw away the made chips that this browser keeps (chips.js): the next ride makes its own again
$('forget').addEventListener('click', async () => {
  let gone = true
  try { await storage()?.clear() } catch { gone = false }
  if (remembering) sayKept()
  $('forget-say').textContent = gone ? 'Forgotten. The next ride makes a new one.' : 'This browser did not allow it.'
})
// A browser gives a page that is out of sight little of the computer's time: what was measured then says nothing about now
// out of sight the ride waits (the owner's choice): the browser would run it slowly there, with a processor busy for nothing
document.addEventListener('visibilitychange', () => { pace.clear(); frames.clear(); live?.worker.postMessage({ pause: document.hidden }) })
// Whether a live ride runs slower than the clock on the wall
const slow = () => Boolean(live) && pace.rate !== null && pace.rate < 0.9

function showPace() {
  $('slow').hidden = !slow()
  if (slow()) $('slow').textContent = `Slow motion: ${pace.rate.toFixed(2)} × real time`
  $('speed-say').textContent = !live ? 'No ride is running.'
    : pace.rate === null ? '' : slow() ? 'The browser does not get enough of the computer\'s time, so the ride is shown in slow motion. What the wheel does is the same; only the watching is slow.'
    : 'The ride runs in real time.'
}

// ---- the display and the light strips ------------------------------------------------------------------------------------

const SCREENS = { 0: 'battery', 1: 'starting', 4: 'locked', 7: 'off', 9: 'switching off' }
const css = colour => `rgb(${colour.map(v => Math.round(Math.min(1, v) * 255)).join()})`

const freshDots = differs(), freshLeft = differs(), freshRight = differs(), freshLeds = differs(), freshKind = differs()
const DRAWN = 'What the controller tells the display, drawn our way: not KingSong\'s font, effects or colours.'
const REAL = 'KingSong\'s display program is running on its own simulated chip. The dots are what its LED driver chips were sent, and the four lines are its four light strips, LED by LED. Where each strip sits on the wheel is not known, so the wheel\'s strips show their average colour. Nothing was tried on a real display.'

// Draw the dots and the strips in the Display panel, and say in words what the controller's message holds. The dots and
// the strips are drawn again only when they change. real: what KingSong's display program shows, if it is running
function showDisplay(shown, rows, strips, real) {
  if (freshKind(Boolean(real))) { $('leds').hidden = !real; $('strips-drawn').hidden = Boolean(real); $('shown-how').textContent = real ? REAL : DRAWN }
  if (real && freshLeds(real.strips.map(strip => strip.join()).join(';'))) drawStrips($('leds'), real.strips)
  if (freshDots(rows.join())) {
    const c = $('dots').getContext('2d'), step = 352 / 16
    c.clearRect(0, 0, 352, 352)
    for (let row = 0; row < 16; row++) for (let column = 0; column < 16; column++) {
      c.fillStyle = rows[row] >> column & 1 ? '#fff9f0' : '#ffffff12'
      c.beginPath(); c.arc((column + 0.5) * step, (row + 0.5) * step, step * 0.36, 0, 7); c.fill()
    }
  }
  const left = css(strips.left), right = css(strips.right)
  if (freshLeft(left)) $('strip-left').style.background = left
  if (freshRight(right)) $('strip-right').style.background = right
  const flags = shown ? [['braking', 'braking'], ['alarm', 'third alarm speed'], ['padlock', 'padlock'], ['stop', 'stop mode'], ['warning', 'battery warning'], ['charging', 'charging'], ['lightsOff', 'lights off']]
    .filter(([key]) => shown[key]).map(([, name]) => name) : []
  if (shown?.turning[0] || shown?.turning[1]) flags.push('turning')
  $('shown-text').textContent = !live ? 'Start a ride to see what the display is told.'
    : !shown ? (state.powered === false ? 'Switched off.' : 'No message from the controller yet.')
    : `Screen: ${SCREENS[shown.screen] ?? 'riding'}. ${shown.kmh} km/h, ${shown.volts} V, ${shown.amps} A, batteries ${shown.battery.join(' and ')} %.` +
      (shown.voice ? ` Voice: ${spoken(shown.voice)}` : '') + (shown.error ? ` Error ${shown.error}.` : '') + (flags.length ? ` Flags: ${flags.join(', ')}.` : '')
}

// ---- the suspension --------------------------------------------------------------------------------------------------------

// The page's own copy of the suspension: for the settings and the resting height, with the chosen rider's load. It is
// KingSong's travel, shock travel and spring behind an even linkage (engine/linkage.js); the load is set in mount()
const sprung = suspended(0)
// Each slider: its name, whether it belongs to the spring behind the linkage or to the suspension itself, what one step
// of the slider is in the engine's units, and how it is shown. The spring in pounds an inch, the preload in mm of spring
const SETTINGS = [['rate', 'spring', POUND_INCH, v => `${v} lb/in`], ['preload', 'spring', 0.001, v => `${v} mm`],
  ['compression', 'suspension', 1, v => `${v} N·s/m`], ['rebound', 'suspension', 1, v => `${v} N·s/m`]]
const holder = where => where === 'spring' ? sprung.spring : sprung
// What the worker is told of the settings: { spring: { rate, preload }, suspension: { compression, rebound } }
const settings = () => { const all = { spring: {}, suspension: {} }; for (const [name, where] of SETTINGS) all[where][name] = holder(where)[name]; return all }
for (const [name, where, factor, text] of SETTINGS) {
  const set = () => { holder(where)[name] = $(name).value * factor; $(`${name}-value`).textContent = text($(name).value); live?.worker.postMessage({ [where]: { [name]: holder(where)[name] } }) }
  $(name).addEventListener('input', set); set()
}
$('road').addEventListener('change', () => { scene.bumps = $('road').value === 'bumps'; live?.worker.postMessage({ road: $('road').value }) })
const mm = metres => `${(metres * 1000).toFixed(0)} mm`
const showSprings = readout('spring-list', [
  ['Spring, felt at the wheel', () => `${(sprung.spring.stiffness(sprung.sag) / 1000).toFixed(1)} N/mm`],
  ['Sag at rest', () => `${mm(sprung.sag)}, ${(sprung.sag / sprung.travel * 100).toFixed(0)} % of ${mm(sprung.travel)}`, () => sprung.sag <= 0 || sprung.sag >= sprung.travel],
  ['Pushed in now', s => mm(s.used ?? sprung.sag), s => s.used >= sprung.travel],
  ['Shock pushed in now', s => `${mm(sprung.spring.shock(s.used ?? sprung.sag))} of ${mm(sprung.spring.stroke)}`],
  ['Hit the stop', s => live ? `${s.hits ?? 0} times` : 'no ride', s => live && s.hits > 0],
  // the dirt road: what the last bump or jump did (engine/dirt.js)
  ...obstacleRows(sprung.travel),
])
// The bar under them: how far it is pushed in between fully out and the stop, with a mark where it rests. Written only on a change
let drawn = ''
function showTravel() {
  const at = gauge({ used: state.used ?? sprung.sag, sag: sprung.sag, travel: sprung.travel }), text = `${(at.used * 100).toFixed(1)} ${(at.rest * 100).toFixed(1)} ${at.stopped}`
  if (text === drawn) return
  drawn = text; $('travel-used').style.width = `${at.used * 100}%`; $('travel-rest').style.left = `${at.rest * 100}%`; $('travel').classList.toggle('warn', at.stopped)
}

// ---- the rider -------------------------------------------------------------------------------------------------------------

RIDERS.forEach((r, k) => { const option = document.createElement('option'); option.value = k; option.textContent = r.name; $('rider').append(option) })
let store = null
try { store = localStorage } catch { /* a browser that keeps nothing for this page: the custom rider is not remembered */ }
let custom = found(store)                          // the rider somebody entered as Custom, the last one that may be used
const chosen = () => { const pick = RIDERS[$('rider').value]; return pick.custom ? custom : pick }
// Put a rider on the wheel: the load on the page's copy of the suspension. The figure follows with the next picture (dress)
function mount(who) {
  rider = who; sprung.mass = ridden(rider).carried
  if (!live) state = { ...RESTING }
}
// Give the views the parts that belong in them now: no figure with no rider, and in a crash the rider who fell. A fall without the engine's
// crash (an old recording): the wheel with a pedal folded under it and no figure. Only on a change
function dress() {
  const who = state.crash ? (state.crash.rider && rider.mass ? rider : null) : aboard(state, rider), side = state.parked ? 2 : !state.fallen || state.crash ? 0 : state.roll < 0 ? -1 : 1       // 2: on its stand, with both pedals folded
  if (who === figure && side === down) return
  const parts = toppled(state.crash ? { ...state, fallen: false } : state, wheelModel)          // in a crash the engine folds them
  figure = who; down = side; alone.show(parts); scene.show([...parts, ...(who ? riderParts(who) : [])]); sayRider()
}
const showRider = readout('rider-list', [
  ['Weight', () => chosen().mass ? `${chosen().mass.toFixed(1)} kg` : 'none'], ['Height', () => chosen().mass ? `${(chosen().height * 100).toFixed(1)} cm` : 'none'],
  ['With the wheel\'s shell', () => `${ridden(chosen()).wheel.bodyMass.toFixed(1)} kg`],
  ['Its centre above the axle', () => `${(ridden(chosen()).wheel.height * 100).toFixed(1)} cm`],
  ['Inertia about that centre', () => `${ridden(chosen()).wheel.bodyInertia.toFixed(1)} kg·m²`],
  ['Drag', () => `${ridden(chosen()).wheel.drag.toFixed(3)} kg/m`],
])
// The rider is changed at once, also during a ride: the worker puts the new one on the wheel if it is slower than 4 km/h
// and answers (swapped). If it is not, the list and the custom rider's fields go back to the rider who is on the wheel
const sayRider = () => { $('rider-say').textContent = !same(chosen(), rider) ? 'Changing the rider…' : !rider.mass ? 'Nobody is on the wheel.'
  : !aboard(state, rider) ? 'This rider steps on when the wheel is stood up.' : 'This rider is on the wheel.' }
const riders = new Newest()
const changeRider = () => {
  if (live) live.worker.postMessage({ swap: chosen(), number: riders.next() }); else { mount(chosen()); if (rider.custom) keep(store, rider) }
  showRider(); sayRider()
}
function swapped({ rider: who, done, number }) {
  const means = answered({ done, number }, riders)
  if (means === 'old') return                        // another rider was chosen since: that answer is still to come
  if (means === 'on') {
    if (Boolean(rider.mass) !== Boolean(who.mass)) live.lean = live.tip = 0       // somebody stepped on or off: the keys start from upright
    mount(who); if (who.custom) keep(store, who)
    sayRider(); return
  }
  if (rider.custom) { custom = rider; $('rider-build').value = custom.build; fill('height', custom.height); fill('mass', custom.mass); sayCustom() }
  $('rider').value = RIDERS.findIndex(r => r.name === rider.name); $('rider-custom').hidden = !rider.custom
  showRider(); $('rider-say').textContent = `Not changed: slow down below 4 km/h to change the rider. On the wheel: ${named(rider)}.`
}
$('rider').addEventListener('change', () => { $('rider-custom').hidden = !chosen().custom; changeRider() })
// The custom rider's fields: either kind of unit may be typed in, and the other follows. Each quantity: its fields, how the
// value is read from the kind that was typed in, and how the value is written in each kind
const tidy = (value, places) => String(Number(value.toFixed(places)))
const FIELDS = {
  height: [[['rider-cm'], cm => cm / 100, m => [tidy(m * 100, 1)]], [['rider-feet', 'rider-inches'], metres, m => { const { feet: ft, inches } = feet(m); return [String(ft), String(inches)] }]],
  mass: [[['rider-kg'], kg => kg, kg => [tidy(kg, 1)]], [['rider-pounds'], kilograms, kg => [tidy(pounds(kg), 1)]]],
}
// Write a quantity into its fields, all but the ones being typed in
const fill = (name, value, but) => { for (const [ids, , write] of FIELDS[name]) if (ids !== but) write(value).forEach((text, k) => { $(ids[k]).value = text }) }
const wrong = {}                                   // what is wrong with a height or a weight as it is typed now; the rider keeps the last good one
const sayCustom = () => { $('rider-refused').textContent = [wrong.height, wrong.mass].filter(Boolean).join(' ') || heavy(custom) || '' }
for (const [name, kinds] of Object.entries(FIELDS)) for (const [ids, value] of kinds) for (const id of ids) {
  $(id).addEventListener('input', () => {
    const typed = value(...ids.map(id => number($(id).value)))
    wrong[name] = refused(name, typed)
    for (const [all] of kinds) for (const other of all) $(other).classList.toggle('wrong', Boolean(wrong[name]) && all === ids)
    if (!wrong[name]) { custom = { ...custom, [name]: typed }; fill(name, typed, ids); changeRider() }
    sayCustom()
  })
  $(id).addEventListener('keydown', e => { if (e.key === 'Enter') $(id).blur() })      // and the keys ride again
}
$('rider-build').value = custom.build; fill('height', custom.height); fill('mass', custom.mass); sayCustom()
$('rider-build').addEventListener('change', () => { custom = { ...custom, build: $('rider-build').value }; changeRider() })
mount(rider); showRider(); sayRider()

// ---- the scene -------------------------------------------------------------------------------------------------------------

// What the wheel's light sensor is given for the time of day, as a part of its full reading. Made-up levels: the program
// lights the headlight in its automatic mode below about 0.27 and puts it out above about 0.32
const daylight = () => sky(Number($('hour').value)).dark ? 0.05 : 0.6
const setHour = () => { scene.hour = Number($('hour').value); const h = Math.floor(scene.hour) % 24, m = Math.floor(scene.hour % 1 * 60)
  $('hour-value').textContent = `${String(h).padStart(2, '0')}:${String(m).padStart(2, '0')}`
  document.querySelector('.dusk').style.opacity = 1 - 0.7 * sky(scene.hour).light
  live?.worker.postMessage({ daylight: daylight() }) }
// The scene's time is this computer's clock until the slider is moved, and again after "Follow the clock"
let clocked = true
const byClock = () => { if (!clocked) return; const now = new Date(); $('hour').value = now.getHours() + now.getMinutes() / 60; setHour() }
const sayHour = () => { $('hour-say').textContent = clocked ? "Following this computer's clock." : 'Set by hand.'; $('hour-now').hidden = clocked }
$('hour').addEventListener('input', () => { clocked = false; sayHour(); setHour() })
$('hour-now').addEventListener('click', () => { clocked = true; sayHour(); byClock() })
sayHour(); byClock(); setInterval(byClock, 30000)

const CHARTS = [['kmh', 'Speed, km/h', '#ffb86b', 1], ['pitch', 'Pedals tilted, °', '#8ad7ff', DEGREES], ['amps', 'Battery current, A', '#ff7a8a', 1]]

const history = new History(60)                   // the last minute of a live ride, for the chart
const freshChart = differs()

// Three small line charts of the last minute of the ride, one above the other, with a line at the moment being shown.
// Drawn only when the ride has a new row for them, 20 times a second, and not for every picture
function drawChart() {
  const series = history, now = history.start + history.duration
  if (!freshChart(`${series.length} ${now}`)) return
  const canvas = $('chart'), c = canvas.getContext('2d'), wide = canvas.width, high = canvas.height / CHARTS.length
  c.clearRect(0, 0, canvas.width, canvas.height)
  if (!series || series.length < 2) return
  const start = series.start ?? 0
  c.font = '22px system-ui, sans-serif'
  CHARTS.forEach(([field, title, colour, factor], k) => {
    let [low, top] = series.range(field).map(x => x * factor); low = Math.min(low, 0); top = Math.max(top, 0); if (top - low < 1e-9) top = low + 1
    const x = t => 10 + (t - start) / series.duration * (wide - 20), y = value => k * high + high - 14 - (value * factor - low) / (top - low) * (high - 50)
    c.strokeStyle = '#ffffff30'; c.lineWidth = 1; c.beginPath(); c.moveTo(10, y(0)); c.lineTo(wide - 10, y(0)); c.stroke()
    c.strokeStyle = colour; c.lineWidth = 3; c.beginPath()
    for (let i = 0; i < series.length; i++) { const row = series.row(i); i ? c.lineTo(x(row.time), y(row[field])) : c.moveTo(x(row.time), y(row[field])) }
    c.stroke()
    c.fillStyle = '#fff9f0c0'; c.fillText(`${title}   ${low.toFixed(0)} to ${top.toFixed(0)}`, 12, k * high + 26)
  })
  c.strokeStyle = '#fff9f0'; c.lineWidth = 2; c.beginPath(); const at = 10 + (now - start) / series.duration * (wide - 20); c.moveTo(at, 0); c.lineTo(at, canvas.height); c.stroke()
}

// ---- the charger -----------------------------------------------------------------------------------------------------------

// The Charger panel (charging.js) and the Charger box of the Architecture drawing: a list and a button each, for one
// charger. Whether it is plugged in is what the worker says of the ride, so the two cannot disagree
const PLUGS = [['plug-kind', 'plug'], ['charger-kind', 'charger']]
const charger = () => kindOf($('plug-kind').value)
for (const [list, button] of PLUGS) {
  for (const kind of CHARGERS) { const option = document.createElement('option'); option.value = kind.id; option.textContent = kind.name; $(list).append(option) }
  $(list).addEventListener('change', () => { for (const [other] of PLUGS) $(other).value = $(list).value })
  $(button).addEventListener('click', () => { if (live?.ready) live.worker.postMessage({ charger: state.plugged ? null : charger().id }) })
}
const showCharging = readout('charging-list', chargingRows(charger))
const freshPlug = differs(), freshSource = differs(), freshDoing = differs()
// Bring both places up to date with the ride. The list waits while a charger is in: another one goes in only after it is out
function showCharger() {
  const plugged = Boolean(state.plugged), why = refusal(state, Boolean(live?.ready))
  if (freshPlug(`${plugged} ${why} ${live?.ready} ${battery(3).short} ${battery(4).short}`)) {
    for (const [list, button] of PLUGS) { $(list).disabled = plugged; $(button).disabled = why !== ''; $(button).textContent = plugged ? 'Take it out' : 'Plug it in'; $(button).classList.toggle('on', plugged) }
    $('plug-say').textContent = why || (plugged ? 'Take it out before you stand the wheel up or choose another.' : '')
    showChoices()
  }
  const { name, source } = charger()
  if (freshSource(name)) $('plug-source').textContent = source ? `The figures: ${source}.` : 'Made up, to show what the program does with a charger above its limit of 12 A.'
  const { text, warn } = doing(state)
  if (freshDoing(text)) { $('plug-doing').textContent = `The controller's program: ${text}.`; $('plug-doing').classList.toggle('warn', warn) }
  if (!$('charging').hidden) showCharging()
}

// ---- how it is put together ------------------------------------------------------------------------------------------------

// The Architecture panel: the drawing, and what the worker counted between the parts. The worker sends its counts only
// while the panel is open, and the drawing is lit only then
const drawing = new Drawing($), activity = new Activity({ thresholds: thresholds() })
// The button for the drawing's other layout. The one that was looked at last is remembered by this browser
function lay(name) { if (name) drawing.layout(name); $('arch-layout').textContent = `Layout: ${drawing.drawn}` }
try { lay(localStorage.getItem('layout')) } catch { lay() }
$('arch-layout').addEventListener('click', () => {
  const all = drawing.layouts; lay(all[(all.indexOf(drawing.drawn) + 1) % all.length])
  try { localStorage.setItem('layout', drawing.drawn) } catch { /* not remembered */ }
})
let remembering = false                            // whether it has been asked for what lies in the chips' memory: only while a Flash or RAM card is open
let watching = false                               // whether the worker of this ride has been asked for its counts
// The phone link: off until its switch is on. While the helper is there, the drawing shows the phone as a live link
const radio = new Radio($('radio'), { send: message => { live?.worker.postMessage(message); return Boolean(live) }, changed: on => drawing.link(on) })
function showBuilt(now) {
  const open = !$('built').hidden || drawing.open    // a card can be open without the panel
  if (open !== watching) { watching = open; live?.worker.postMessage({ watch: open }) }
  if (open) drawing.light(activity, now / 1000, Boolean(live))
  const wanted = Boolean(live) && drawing.remembers
  if (wanted !== remembering) { remembering = wanted; live?.worker.postMessage({ memory: wanted }); if (wanted) sayKept() }
}
// Say in the controller's Flash card what chip this ride has and what this browser keeps (chips.js)
async function sayKept() {
  const keys = await storage()?.keys().catch(() => null), n = keys?.length
  const ride = live?.kept === undefined ? '' : live.kept ? "This ride's chip was kept by this browser from an earlier one. " : "This ride's chip was newly made. "
  const kept = n ? `The browser keeps ${n > 1 ? `${n} made chips, each` : '1 made chip,'} 224 KB: the flash after a new wheel's first power-on, with its sensor calibrated and a made-up serial number. ` : 'The browser keeps no made chip. '
  drawing.kept(`${ride}${kept}Every ride works on a copy: what it saves is gone with the next new ride.`)
}

// ---- the settings of KingSong's app --------------------------------------------------------------------------------------

// The Wheel settings panel: remote.js keeps what the wheel holds and what was sent, remotepanel.js draws it. The worker reads the
// wheel's memory only while the panel is open
let reading = false, layout                        // whether the worker reads the wheel's settings for this panel or the Music panel; the version it knows the program as
const remote = new Remote(commands => live?.worker.postMessage({ commands }))
const distances = counters($('remote-list'), metres => live?.worker.postMessage({ odometer: metres }))      // the odometer and the other counters, first
let distance = null                                // the counters, as the worker read them last
const showControls = controls($('remote-list'), remote, () => state.time ?? 0)
function showRemote() {
  const open = !$('remote').hidden, wanted = open || !$('music').hidden, powered = Boolean(live) && state.time !== undefined && state.powered
  if (wanted !== reading) { reading = wanted; live?.worker.postMessage({ settings: wanted }) }      // the Music panel shows one of them
  remote.tick(state.time ?? 0, powered)
  if (!open) return
  showControls(powered); distances.show(live ? distance : null)
  const words = sentence({ riding: Boolean(live), state, version: layout, known: remote.known })
  if ($('remote-say').textContent !== words) $('remote-say').textContent = words
}

// ---- the model as a file ------------------------------------------------------------------------------------------------

$('export').addEventListener('click', () => {
  const link = document.createElement('a')
  link.href = URL.createObjectURL(new Blob([JSON.stringify(gltf({ rise: sprung.travel - sprung.sag }, [...wheelModel, ...riderParts(rider)]))], { type: 'model/gltf+json' })); link.download = 'wheel-and-rider.gltf'; link.click()
})

// ---- riding it yourself --------------------------------------------------------------------------------------------------

const keys = new Held(), banner = text => bar.ride(text)

function stopLive() { if (live) { live.worker.terminate(); live = null; banner(null); $('live-state').textContent = 'Stopped.' } }

// What the chosen battery and display call themselves, for the worker; and the display's own program, if that was chosen
function chosenParts() {
  const pack = picked.get($('pack').value), screen = picked.get($('screen').value)
  return { pack: pack && `${pack.name}-${pack.compiled}-${pack.version[0]}.${String(pack.version[1]).padStart(2, '0')}`, display: screen?.version, displayFile: realDisplay, ...realPack }
}
let realDisplay = null                             // the bytes of the display program to run, or null for our model

// The choice between our model of the display and KingSong's program: fetch the chosen file, and show the matching list.
// Gives false if another choice was made meanwhile: then this one's file is dropped
const displays = new Newest()
async function chooseDisplay() {
  const number = displays.next(), real = $('screen-kind').value === 'real'
  $('screen-row').hidden = real; $('screen-file-row').hidden = !real
  const file = real && $('screen-file').value ? await displayBytes($('screen-file').value) : null
  if (!displays.is(number)) return false
  realDisplay = file; return true
}
// The same for the battery packs: the emulated ones, or KingSong's battery program with the bootloader it starts in
let realPack = null                                // { packFile, packBoot }, their bytes, or null for the emulated packs
const cells = new Newest()
async function choosePack() {
  const number = cells.next(), file = $('pack-kind').value === 'real' && $('pack-file').value
  $('pack-row').hidden = Boolean(file); $('pack-file-row').hidden = !file
  const [packFile, packBoot] = file ? await Promise.all([file, BOOTLOADER].map(batteryBytes)) : []
  if (!cells.is(number)) return false
  realPack = file ? { packFile, packBoot } : null; return true
}
const picked = new Map()

// The choices on the Architecture drawing's boxes (choices.js). What is picked now, in words, for each choice
function picks() {
  const real = $('screen-kind').value === 'real'
  return {
    controller: label('controller', { name: $('version').selectedOptions[0]?.dataset.label }),
    display: label('display', real ? { kind: 'real', file: $('screen-file').selectedOptions[0]?.dataset.label } : { kind: 'model', version: picked.get($('screen').value)?.version }),
    pack: label('pack', $('pack-kind').value === 'real' ? { kind: 'real', file: $('pack-file').selectedOptions[0]?.dataset.label } : { kind: 'model', version: picked.get($('pack').value)?.version }),
    microphone: { short: microphone.state.box, long: microphone.state.box },
    charger: plug(Boolean(state.plugged), charger()),
    sound: played($('sound').classList.contains('on')),
    battery3: battery(3), battery4: battery(4),
  }
}
// The microphone of KingSong's display program: its own control, in its own element (microphone.js). Its switch for the music
// light is the Wheel settings panel's "Music spectrum", sent the same way
const microphone = new MicrophoneControl($('microphone'), { send: message => live?.worker.postMessage(message), light: on => remote.set('music', on ? 1 : 0, state.time ?? 0) })
// A battery's words for its box: as the ride has it, or as it will start
function battery(line) { const now = state.batteries?.find(b => b.line === line); return charged(now?.level ?? $('level').value / 100, now?.fitted ?? without !== line) }
let without = null                                 // the line of the battery that was taken out: a new ride starts without it too
for (const line of [3, 4]) $(`fit${line}`).addEventListener('click', () => {
  const now = state.batteries?.find(b => b.line === line)
  if (!live?.ready || !taking(state.batteries, line, true).can) return
  without = now.fitted ? line : null; live.worker.postMessage({ battery: { line, fitted: !now.fitted } })
})
let running = {}                                   // the same for the ride that is running: what it was started with
// Write each choice on the boxes that carry it, and say in the card when a choice waits for the next ride
function showChoices() {
  const now = picks()
  for (const choice of Object.keys(CHOICES)) {
    // the microphone, the charger's plug, the battery's level and the page's sound work at once: the ride has what is picked
    const { text, note } = says(choice, { running: ['microphone', 'charger', 'sound', 'battery3', 'battery4'].includes(choice) ? now[choice] : running[choice] ?? null, picked: now[choice] ?? null })
    if (text !== null) for (const part of carriers(choice)) drawing.name(part.id, part.line, fit(choice === 'pack' && now[`battery${part.id.slice(4)}`].short === 'not fitted' ? 'not fitted' : text, part.box[2]))
    $(`note-${choice}`).textContent = choice === 'charger' ? refusal(state, Boolean(live?.ready)) : note
  }
  for (const line of [3, 4]) {
    const { text, can, note } = taking(state.batteries, line, Boolean(live?.ready)), button = $(`fit${line}`)
    button.textContent = text; button.disabled = !can; $(`note-battery${line}`).textContent = note
    drawing.fitted(line, now[`battery${line}`].short !== 'not fitted')
  }
}
// A program or a model chosen on the drawing takes effect at once: a new ride starts with it, as if its button were pressed
const again = () => { showChoices(); if (live || starting) $('ride').click() }
for (const id of ['version', 'screen', 'pack']) $(id).addEventListener('change', again)
for (const id of ['screen-kind', 'screen-file']) $(id).addEventListener('change', async () => { if (await chooseDisplay()) again() })
for (const id of ['pack-kind', 'pack-file']) $(id).addEventListener('change', async () => { if (await choosePack()) again() })
let last = null                                    // the controller program of the last ride started: { name, firmware }

// Start a live ride with a controller program and the chosen rider: the program's name for the title, and its bytes
function startLive(name, firmware) {
  stopLive(); last = { name, firmware }; mount(chosen())
  state = { ...RESTING }; sayRider()      // not the last picture of the ride before
  const worker = new Worker(new URL('./worker.js', import.meta.url), { type: 'module' })
  live = { worker, lean: 0, tip: 0, busy: true, real: Boolean(realDisplay) }; pace.clear(); history.clear(); activity.clear(); watching = false; remembering = false; remote.forget(); reading = false; layout = undefined; distance = null
  radio.reset()                                    // a new ride has a new worker, whose link is off
  // the Architecture panel draws the display as this ride has it: our model, or KingSong's program on its own chip,
  // and its boxes show what this ride was started with
  const parts = chosenParts()
  running = { ...picks(), controller: label('controller', { name }) }
  drawing.show(parts.displayFile ? 'real' : 'model'); drawing.programs(Boolean(parts.packFile)); showChoices()
  for (const id of ['power', 'lift', 'power-near', 'lift-near']) $(id).classList.remove('held')
  worker.onmessage = ({ data }) => {
    if (data.say) { if (live?.worker === worker) live.busy = Boolean(data.busy); $('live-state').textContent = data.say; banner(data.busy || data.hint ? data.say : null) }
    if (data.swapped && live?.worker === worker) swapped(data.swapped)
    if (data.settings !== undefined) { remote.has(data.settings); layout = data.version; distance = data.distance ?? null }
    if (data.wound) distances.answer(data.wound)
    if (data.activity) activity.take(data.activity, performance.now() / 1000)
    if (data.radio) radio.take(data.radio)
    if (data.memory && live?.worker === worker) drawing.memory(data.memory)
    if (data.chip) { live.kept = data.chip.kept; $('forget-say').textContent = ''; if (remembering) sayKept() }
    if (data.made) {                                 // what the models in this ride call themselves
      for (const id of ['pack3', 'pack4']) drawing.detail(id, data.made.pack ? `In this ride it reports as ${data.made.pack}.` : `In this ride: ${running.pack?.long ?? 'battery firmware'}.`)
      if (data.made.display) drawing.detail('display', `In this ride it reports as version ${data.made.display[0]}.${String(data.made.display[1]).padStart(2, '0')}.`)
    }
    if (data.state) {
      state = data.state; live.ready = true          // the wheel is made: from now on its buttons work
      offer3()
      pace.add(performance.now() / 1000, state.time); history.add(state)
      const fresh = heard.take({ beeps: state.beeps, voice: state.voice })
      if (speaker) { if (fresh.beeps) speaker.beep(fresh.beeps); if (fresh.voice) speaker.say(fresh.voice) }
      // with the sound off the speaker's button blinks once for each beep, so that a beep is not missed
      else if (fresh.beeps) $('sound').animate([{ color: '#ff7a3d', borderColor: '#ff7a3d', offset: 0 }, { color: '#ff7a3d', borderColor: '#ff7a3d', offset: 0.5 }, { offset: 0.51 }, { offset: 1 }], { duration: 260, iterations: Math.min(fresh.beeps, 12) })
    }
  }
  worker.onerror = error => { $('live-state').textContent = `It stopped: ${error.message}`; banner(null) }
  worker.postMessage({ firmware, name, level: $('level').value / 100, rider: { mass: rider.mass, height: rider.height }, parts, ...settings(), road: $('road').value, daylight: daylight(), pause: document.hidden, ...without && { battery: { line: without, fitted: false } } })
  microphone.ride(Boolean(parts.displayFile))         // the new worker is told the sound that is chosen
}
microphone.changed = () => showChoices()
// A controller file of your own: as KingSong publishes it or already readable (image.js). One that is neither is said so
$('firmware').addEventListener('change', async e => {
  const file = e.target.files[0]; if (!file) return
  try {
    const firmware = await plain(new Uint8Array(await file.arrayBuffer())), name = programs.keep(file.name, firmware)
    rides.next(); starting = false                   // a program still on its way is dropped
    ownOption(name); refuse(null); startLive(name, firmware)
  } catch (error) { refuse(`${file.name} was not taken. ${error.message}`) }
  e.target.value = ''                                // so that the same file can be chosen again
})
// The file chosen by hand is one more entry of the list of versions, and is selected: so every new ride has it until another is chosen
const programs = new Programs(bytes)
function ownOption(name) {
  let option = [...$('version').options].find(o => o.value === OWN)
  if (!option) { option = new Option('', OWN); $('version').prepend(option) }
  option.textContent = `${name} · your file`; option.dataset.label = name; option.selected = true; $('local').hidden = false
}
// Say that no program could be had: in the bar at the bottom and at the box where a file is chosen. null: all is well
function refuse(text) { $('firmware-refused').textContent = text ?? ''; bar.notice(text, 10) }
// There is no program to start: say what is missing, and open the Architecture panel at the controller's box, where a file can be chosen
function noProgram() {
  const say = "No controller program was found here. Choose a controller file at the controller program's box in the Architecture panel."
  $('live-state').textContent = say; banner(say); $('built').hidden = false; document.querySelector('[data-panel=built]').classList.add('on'); drawing.choose('program')
}
const rides = new Newest()                         // the rides asked for: a program that is fetched starts one only if none was asked for since
let starting = false                               // the newest one's program is on its way
$('ride').addEventListener('click', async () => {
  const option = $('version').selectedOptions[0], number = rides.next(); starting = true
  try {
    const program = await programs.get(option && { value: option.value, label: option.dataset.label })
    if (!rides.is(number)) return                    // another was chosen while this one was fetched
    starting = false
    if (program) { refuse(null); startLive(program.name, program.firmware) } else noProgram()
  } catch (error) { if (rides.is(number)) { starting = false; refuse(`The controller program could not be read: ${error.message}`) } }
})

// The Changelog panel, opened from a box's choice at the version that box has now, or from its own button
const changes = changelog($)
const versionOf = { controller: () => picks().controller?.short, display: () => picks().display?.short, bms: () => picks().pack?.short }
for (const button of document.querySelectorAll('[data-changes]')) button.addEventListener('click', () => {
  changes(button.dataset.changes, versionOf[button.dataset.changes]()?.match(/\d\.\d\d/)?.[0])
  document.querySelector('[data-panel=changes]').classList.add('on')
})
document.querySelector('[data-panel=changes]').addEventListener('click', () => { if (!$('changes').hidden) changes($('changes-part').value, $('changes-version').value) })

// Offer the controller files that this copy of the project holds, if the page is served from one, with the battery and
// display programs it lists, and start a ride with the newest controller that is on KingSong's main list. Without them, say so and point at the file chooser
async function offerLocal() {
  const [files, packs, screens, programs, batteries] = await Promise.all([available(), parts('bms'), parts('display'), displayFiles(), batteryFiles()])
  // KingSong's display program can be chosen if this copy of the project holds display files
  // a program's option says its standing and how that is known (status.js); the page starts with the newest controller program and the newest display program (the owner's choices)
  const offer = (id, list, start = preferred, words = item => ` · ${tag(item.name)}`) => { list.forEach(item => { const option = new Option(item.label + words(item), item.file); option.dataset.label = item.label; $(id).append(option) }); $(id).selectedIndex = start(list) }
  // the display runs KingSong's newest display program from the start, if this copy holds one (the owner's choice); else our emulated display
  offer('screen-file', programs, list => list.length ? 0 : -1)
  if (programs.length) { $('screen-kind').querySelector('[value=real]').disabled = false; $('screen-kind').value = 'real'; await chooseDisplay() }
  // the battery's program is only offered, with 2.19 first: a ride starts with the emulated packs
  offer('pack-file', batteries, list => list.length ? 0 : -1, () => ''); $('pack-kind').querySelector('[value=real]').disabled = !batteries.length
  const fill = (id, list, key) => list.forEach((item, k) => { const option = document.createElement('option'); option.value = key(item, k); option.textContent = item.label; $(id).append(option) })
  offer('version', files, () => $('version').length ? 0 : -1)      // a file chosen by hand meanwhile is the first entry
  $('standing').textContent = Object.values(WORDS).join(' ')
  fill('pack', packs, (item, k) => { picked.set(`pack ${k}`, item); return `pack ${k}` })
  fill('screen', screens, (item, k) => { picked.set(`screen ${k}`, item); return `screen ${k}` })
  showChoices()
  if (last) return                                   // a file chosen by hand rides already
  if (!files.length) { noProgram(); return }
  $('local').hidden = false
  $('own').textContent = 'Or choose another controller file:'
  $('ride').click()
}

// The wheel's buttons: the power button and the switch under the handle both work only while they are held
// Each has a button in the Controls panel and one in the corner by the speaker (`-near`), which work and show as one
function hold(id, message) {
  const both = [$(id), $(`${id}-near`)]
  const set = down => { if (!live?.ready || both[0].classList.contains('held') === down) return; for (const button of both) button.classList.toggle('held', down); live.worker.postMessage({ [message]: down }) }
  for (const button of both) {
    button.addEventListener('pointerdown', () => set(true))
    for (const end of ['pointerup', 'pointerleave', 'pointercancel']) button.addEventListener(end, () => set(false))
  }
  return set
}
const press = hold('power', 'button'), lift = hold('lift', 'lifted')
$('stand-near').addEventListener('click', () => $('stand').click())
// The battery's level is ours to set, at the start of a ride and during it: in the Charger panel and at each Battery box, all alike
for (const id of ['level', 'level4', 'fill']) $(id).addEventListener('input', () => {
  const percent = $(id).value
  for (const id of ['level', 'level4', 'fill']) { $(id).value = percent; $(`${id}-say`).textContent = `${percent} %` }
  live?.worker.postMessage({ level: percent / 100 })
})
$('stand').addEventListener('click', () => { if (live?.ready) { live.lean = 0; live.tip = 0; live.worker.postMessage({ [offered(state).act]: true }) } })
// its words follow the wheel: Stand it up, Park or Reset (corner.js)
function offer3() {
  const now = offered(state)
  for (const id of ['stand', 'stand-near']) { const b = $(id); if (b.textContent !== now.label) b.textContent = now.label; b.disabled = now.off; b.title = now.title }
}

// Sound: off until the speaker in the bottom left corner is pressed, as browsers ask. Beeps for the beeper's pin, the browser's voice for the messages
let speaker = null
const heard = new Heard()
// Sound on or off, from the speaker in the corner or from the beeper's box in the Architecture panel: both show the same
function setSound(on) {
  if (on && !speaker) { speaker = new Speaker($('speaker').value); speaker.beep(); speaker.routed.then(ok => { if (!ok) lostSpeaker() }); listSpeakers() }
  if (!on && speaker) { speaker.close(); speaker = null }
  $('sound').classList.toggle('on', on); $('sound').setAttribute('aria-pressed', on); $('sound').title = on ? 'Sound: on' : 'Sound: off'
  $('sound-on').checked = on; showChoices()
}
// The speakers this browser offers for the beeps. Their names come only once the browser has been allowed a microphone
async function listSpeakers() {
  const can = 'setSinkId' in (globalThis.AudioContext?.prototype ?? {}), before = $('speaker').value
  const found = outputs(can ? await navigator.mediaDevices?.enumerateDevices().catch(() => []) ?? [] : [])
  $('speaker').replaceChildren(...found.map(({ id, name }) => { const option = document.createElement('option'); option.value = id; option.textContent = name; return option }))
  if (found.some(f => f.id === before)) $('speaker').value = before
  $('speaker').disabled = found.length < 2
  const unnamed = found.length < 2 || found.some(f => /^Speaker \d+$/.test(f.name))
  $('speaker-ask').hidden = !can || !unnamed || !navigator.mediaDevices?.getUserMedia
  $('speaker-say').textContent = !can ? 'This browser cannot send sound to a chosen speaker.' : found.length < 2 ? 'The browser lists no other speaker yet.' : ''
}
// The chosen speaker could not be used: back to the usual one, and say so
function lostSpeaker() { $('speaker').value = ''; speaker?.route(''); $('speaker-say').textContent = 'That speaker could not be used: the beeps go to the default speaker.' }
$('sound').addEventListener('click', () => setSound(!speaker))
$('sound-on').addEventListener('change', () => setSound($('sound-on').checked))
$('speaker').addEventListener('change', async () => { if (speaker && !await speaker.route($('speaker').value)) lostSpeaker(); else if (speaker) speaker.beep() })
// A browser names the other speakers only once it may use a microphone: ask, let the microphone go at once, and list again
$('speaker-ask').addEventListener('click', async () => {
  try { const stream = await navigator.mediaDevices.getUserMedia({ audio: true }); for (const track of stream.getTracks()) track.stop(); await listSpeakers() }
  catch { $('speaker-say').textContent = 'Not allowed, so the browser lists no other speaker.' }
})
navigator.mediaDevices?.addEventListener?.('devicechange', listSpeakers); listSpeakers()

// The ride's keys work wherever the keyboard last was, except while words or numbers are being typed. A button, a list,
// a tick box or a slider that was used with the mouse gives the keyboard back at once, so that Space and the arrows go
// on riding and do not press or change that control again
const typing = target => Boolean(target?.closest?.('textarea, [contenteditable], input:not([type=checkbox], [type=radio], [type=range], [type=button], [type=file])'))
addEventListener('change', e => { if (e.target.matches?.('select, input[type=checkbox], input[type=radio], input[type=range]')) e.target.blur() })
addEventListener('click', e => { if (e.detail > 0) e.target.closest?.('button, summary')?.blur() })
addEventListener('keydown', e => {
  if (!live || typing(e.target)) return
  const key = keys.press(e)
  if (key === null) { letGo(); return }              // a browser shortcut
  if (!e.repeat) { if (['arrowup', 'w'].includes(key)) presses++; if (['arrowdown', 's'].includes(key)) presses--; if (key === 'p') press(true); if (key === 'l') lift(true); if (key === ' ' && live.ready) live.worker.postMessage({ upright: true }) }      // Space also brings a wheel up from its stand
  if ([' ', 'arrowup', 'arrowdown', 'arrowleft', 'arrowright'].includes(key)) e.preventDefault()
})
// Let go of every key and button of the ride: once the window has lost the keyboard or is out of sight, no release is heard
function letGo() { keys.clear(); presses = 0; press(false); lift(false) }
addEventListener('blur', letGo); document.addEventListener('visibilitychange', () => { if (document.hidden) letGo() })
addEventListener('keyup', e => { const key = keys.release(e.key); if (key === 'p') press(false); if (key === 'l') lift(false) })

// ---- music ---------------------------------------------------------------------------------------------------------------

// The Music panel (music.js): SoundCloud's own player, and what the bars on KingSong's display still need, each with a button
const player = new Player($('music-player'))
// Hold the wheel's power button as a finger would, until the wheel is on, or for ten seconds at most
function switchOn() {
  press(true)
  const until = performance.now() + 10_000, look = setInterval(() => { if (state.powered || performance.now() > until) { clearInterval(look); press(false) } }, 100)
}
// The window the panel is in: the one whose tab is shared
const panelView = () => $('music').ownerDocument.defaultView
const PUTS_RIGHT = {
  display: () => { $('screen-kind').value = 'real'; $('screen-kind').dispatchEvent(new Event('change', { bubbles: true })) },
  power: switchOn, light: () => microphone.lightUp(true), sound: () => microphone.choose('tab', panelView()),
}
$('music-mic').addEventListener('click', () => microphone.choose('live')); $('music-stop').addEventListener('click', () => microphone.choose('off'))
const freshNeeds = differs()
// With every picture: load the player when the panel is first seen, follow it into another window, and say what is missing
function showMusic() {
  if (player.follow() && microphone.mode === 'tab') microphone.choose('off')      // the shared tab is no longer the one that plays
  if ($('music').hidden) return
  player.open()
  const list = needs({ live: Boolean(live), ready: Boolean(live?.ready), real: Boolean(live?.real), offered: !$('screen-kind').querySelector('[value=real]').disabled,
    powered: Boolean(live && state.powered), light: remote.value('music'), sound: microphone.mode })
  const heard = list.at(-1), listening = heard.ok, why = !listening && live?.real && microphone.failure
  if (!freshNeeds(JSON.stringify([list, why]))) return
  $('music-needs-say').textContent = needed(list)
  $('music-needs').replaceChildren(...list.map(({ id, ok, text, act }) => {
    const item = document.createElement('li'), words = document.createElement('span')
    item.classList.toggle('ok', ok); words.textContent = id === 'sound' && why ? microphone.state.words : text; item.append(words)
    if (act) { const button = document.createElement('button'); button.className = 'pill small'; button.textContent = act; button.addEventListener('click', PUTS_RIGHT[id]); item.append(button) }
    return item
  }))
  $('music-mic').hidden = listening; $('music-mic').disabled = !live?.real; $('music-stop').hidden = !listening
}

let presses = 0                                      // new presses of the forward keys, less those of the back keys, since the last frame
let told = {}                                       // the lean last sent, and the worker it was sent to

// Move the rider's lean with the keys held down (keys.js), and tell the worker when it has changed
function steer(seconds) {
  const held = (...names) => names.some(n => keys.has(n))
  const ahead = (held('arrowup', 'w') ? 1 : 0) - (held('arrowdown', 's') ? 1 : 0), side = (held('arrowright', 'd') ? 1 : 0) - (held('arrowleft', 'a') ? 1 : 0)
  // nothing leans the rider while the wheel is still being made ready or stood up, and a rider who is off the wheel does not lean
  const off = live.busy || state.parked || (state.aboard === false && rider.mass)
  Object.assign(live, off ? { lean: 0, tip: 0 } : leaned(tapped(live, presses, held('shift')), { ahead, side, upright: held(' '), far: held('shift') }, seconds)); presses = 0
  const pushing = !off && ahead > 0                   // held forward: the rider leans on against pedals that tilt back; a lean only kept gives way
  const stopping = !off && held(' ')                  // Space held: the rider brings the wheel to a standstill
  if (told.worker === live.worker && told.lean === live.lean && told.tip === live.tip && told.stopping === stopping && told.pushing === pushing) return
  told = { worker: live.worker, lean: live.lean, tip: live.tip, stopping, pushing }
  live.worker.postMessage({ lean: live.lean / DEGREES, tip: live.tip / DEGREES, stopping, pushing })
}

// ---- every picture -------------------------------------------------------------------------------------------------------

let before = performance.now(), crashed = false             // whether the last picture was of a crash
function frame(now) {
  const seconds = Math.min(0.1, (now - before) / 1000); before = now
  scene.time += seconds
  if (live) steer(seconds)
  frames.add(now / 1000, ++pictures)
  // the display and the lights follow the controller's last message, the headlight its timer output
  // with KingSong's display program running, the dots and the strips are what that program sends to its pins
  const shown = live ? state.shown ?? null : null, real = live ? state.real ?? null : null
  const rows = real ? real.rows : dots(shown, scene.time), strips = real ? sides(real.strips) : lights(shown, scene.time)
  scene.shown = rows; scene.lights = strips; scene.braking = Boolean(shown?.braking)
  scene.headlight = live ? state.headlight ?? 0 : 0
  showReadings(); showPace()
  if (!$('charts').hidden) drawChart()
  if (!$('speed').hidden) showSpeed()
  if (!$('springs').hidden) { showSprings(); showTravel() }
  if (!$('shown').hidden) showDisplay(shown, rows, strips, real)
  showBuilt(now); showRemote(); showCharger(); showMusic(); microphone.wheel(state.time ?? 0, Boolean(live?.ready && state.powered))
  dress()
  const { crash } = state
  if (crash) { arrange(scene.parts, crash, figure); arrange(alone.parts, crash, null) } else if (crashed) { restored(scene.parts); restored(alone.parts) }
  crashed = Boolean(crash)
  // in a crash every part is where the engine has it; a fall without one is drawn lying on its side, with nobody on it
  const picture = crash ? { ...state, groups: groups(state, figure), view: watched(state), shades: shadows(state) } : lying(state, wheelModel)
  if (figure && !crash) crouch(scene.parts, figure, state.knees ?? 0)
  scene.draw(picture)
  // the wheel alone: the same ride and the same lights, drawn again without the rider
  if (!$('alone').hidden) { Object.assign(alone, { time: scene.time, hour: scene.hour, bumps: scene.bumps, shown: rows, lights: strips, braking: scene.braking, headlight: scene.headlight }); alone.draw(crash ? { ...picture, view: watched(state, true) } : picture) }
  requestAnimationFrame(frame)
}

offerLocal()
requestAnimationFrame(frame)
