// The page: plays recorded rides in the 3D view, shows readings and charts, and can run a controller program live.
import { Scene } from './scene.js'
import { gltf } from './gltf.js'
import { Recording } from '../engine/recording.js'
import { available, bytes, parts } from './firmware.js'
import { dots, lights } from './screen.js'
import { sky } from './sky.js'
import { Meter } from './meter.js'
import { History } from './history.js'
import { spoken, Heard, Speaker } from './sound.js'
import { differs } from './pace.js'
import { Suspension, SPRUNG } from '../engine/suspension.js'

const $ = id => document.getElementById(id)
const scene = new Scene($('view'))
const DEGREES = 180 / Math.PI

let recording = null             // the ride being played
let time = 0, playing = true, rate = 1
let live = null                  // the worker that runs a controller program, and its latest state
// A wheel standing still and switched off: what is shown before a ride is chosen, and while a live one switches on
const STANDING = { x: 0, z: 0, heading: 0, roll: 0, pitch: 0, lean: 0, spin: 0, kmh: 0, torque: 0, amps: 0, volts: 84, driven: false, fallen: false, ground: 0 }
let state = { ...STANDING }

// ---- panels: open and close from the buttons, drag by the heading ------------------------------------------------------

for (const button of document.querySelectorAll('[data-panel]')) {
  const panel = $(button.dataset.panel), mark = () => button.classList.toggle('on', !panel.hidden)
  button.addEventListener('click', () => { panel.hidden = !panel.hidden; mark() })
  panel.querySelector('.close').addEventListener('click', () => { panel.hidden = true; mark() })
  mark()
  const heading = panel.querySelector('h2')
  heading.addEventListener('pointerdown', down => {
    if (down.target.closest('.close')) return
    const box = panel.getBoundingClientRect(), dx = down.clientX - box.left, dy = down.clientY - box.top
    panel.style.transform = 'none'; panel.style.right = 'auto'
    const move = e => { panel.style.left = `${Math.max(0, Math.min(innerWidth - 80, e.clientX - dx))}px`; panel.style.top = `${Math.max(0, Math.min(innerHeight - 60, e.clientY - dy))}px` }
    move(down); heading.setPointerCapture(down.pointerId)
    heading.addEventListener('pointermove', move)
    heading.addEventListener('pointerup', () => heading.removeEventListener('pointermove', move), { once: true })
  })
}

// ---- looking around ----------------------------------------------------------------------------------------------------

const view = $('view')
view.addEventListener('pointerdown', down => {
  view.setPointerCapture(down.pointerId)
  let x = down.clientX, y = down.clientY
  const move = e => { scene.around -= (e.clientX - x) * 0.006; scene.above = Math.max(0.02, Math.min(1.4, scene.above + (e.clientY - y) * 0.005)); x = e.clientX; y = e.clientY }
  view.addEventListener('pointermove', move)
  view.addEventListener('pointerup', () => view.removeEventListener('pointermove', move), { once: true })
})
view.addEventListener('wheel', e => { e.preventDefault(); scene.distance = Math.max(1.6, Math.min(30, scene.distance * Math.exp(e.deltaY * 0.001))) }, { passive: false })

// ---- rides ---------------------------------------------------------------------------------------------------------------

// Show a recording and start it from the beginning
function open(data, button) {
  stopLive()
  recording = Recording.from(data); time = 0; playing = true
  for (const other of document.querySelectorAll('#ride-list button')) other.classList.toggle('on', other === button)
  $('subtitle').textContent = `${data.about.title} · controller ${String(data.about.version).replace(/^(\d)/, '$1.')}`
  drawChart()
}

async function listRides() {
  const list = $('ride-list')
  try {
    const rides = await (await fetch('rides/index.json')).json()
    rides.forEach(ride => {
      const item = document.createElement('li'), button = document.createElement('button')
      button.innerHTML = `<b></b><small></small>`; button.querySelector('b').textContent = ride.title
      button.querySelector('small').textContent = `${ride.what} ${ride.seconds} s, controller ${String(ride.version).replace(/^(\d)/, '$1.')}.`
      button.addEventListener('click', async () => open(await (await fetch(`rides/${ride.file}`)).json(), button))
      item.append(button); list.append(item)
    })
  } catch {
    list.innerHTML = '<li class="quiet">No recorded rides here. Make them with <code>node sim/record.mjs</code>, and open this page through a web server.</li>'
  }
}

// ---- readings and charts -----------------------------------------------------------------------------------------------

const READINGS = [
  ['Speed', s => `${s.kmh.toFixed(1)} km/h`],
  ['Pedals tilted', s => `${(s.pitch * DEGREES).toFixed(1)}°`],
  ['Rider leaning', s => `${(s.lean * DEGREES).toFixed(1)}°`],
  ['Lean to the side', s => `${(s.roll * DEGREES).toFixed(1)}°`],
  ['Motor torque', s => `${s.torque.toFixed(0)} N·m`],
  ['Battery current', s => `${s.amps.toFixed(1)} A`],
  ['Battery voltage', s => `${s.volts.toFixed(1)} V`],
  ['Motor', s => s.fallen ? 'fallen' : s.driven ? 'driving' : 'off', s => s.fallen || !s.driven],
]
// A list of names and values in a panel: rows of [name, text(state), warn(state)]. Returns the function that fills it in
function readout(id, rows) {
  const cells = rows.map(([name]) => { const dt = document.createElement('dt'), dd = document.createElement('dd'); dt.textContent = name; $(id).append(dt, dd); return dd })
  const fresh = rows.map(() => differs())            // a cell is written only when its text changes
  return () => rows.forEach(([, text, warn], k) => { const words = text(state); if (fresh[k](words)) cells[k].textContent = words; cells[k].classList.toggle('warn', Boolean(warn?.(state))) })
}
const showReadings = readout('reading-list', READINGS)

// ---- how fast it runs ----------------------------------------------------------------------------------------------------

const frames = new Meter(2), pace = new Meter(3)
let pictures = 0
const showSpeed = readout('speed-list', [
  ['Ride against the clock', () => !live ? `recording, ${rate}×` : pace.rate === null ? 'measuring…' : `${pace.rate.toFixed(2)} × real time`, () => slow()],
  ['Pictures a second', () => frames.rate === null ? '…' : frames.rate.toFixed(0), () => frames.rate !== null && frames.rate < 30],
  ['Work for 20 ms of the ride', s => live && s.cost !== undefined ? `${s.cost.toFixed(1)} ms` : 'none', s => live && s.cost > 20],
  ["The wheel's time", s => live && s.time !== undefined ? `${s.time.toFixed(1)} s` : `${time.toFixed(1)} s`],
])
// Whether a live ride runs slower than the clock on the wall
const slow = () => Boolean(live) && pace.rate !== null && pace.rate < 0.9

function showPace() {
  $('slow').hidden = !slow()
  if (slow()) $('slow').textContent = `Slow motion: ${pace.rate.toFixed(2)} × real time`
  $('speed-say').textContent = !live ? 'A recorded ride is played back by the clock, so it always keeps time.'
    : pace.rate === null ? '' : slow() ? 'This computer cannot keep up, so the ride is shown in slow motion. What the wheel does is the same; only the watching is slow.'
    : 'The ride runs in real time.'
}

// ---- the display and the light strips ------------------------------------------------------------------------------------

const SCREENS = { 0: 'battery', 1: 'starting', 4: 'locked', 7: 'off', 9: 'switching off' }
const css = colour => `rgb(${colour.map(v => Math.round(Math.min(1, v) * 255)).join()})`

const freshDots = differs(), freshLeft = differs(), freshRight = differs()

// Draw the dots and the strips in the Display panel, and say in words what the controller's message holds. The dots and
// the strips are drawn again only when they change
function showDisplay(shown, rows, strips) {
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
  $('shown-text').textContent = !live ? 'A recorded ride does not hold what the display was told. Start a ride to see it.'
    : !shown ? (state.powered === false ? 'Switched off.' : 'No message from the controller yet.')
    : `Screen: ${SCREENS[shown.screen] ?? 'riding'}. ${shown.kmh} km/h, ${shown.volts} V, ${shown.amps} A, batteries ${shown.battery.join(' and ')} %.` +
      (shown.voice ? ` Voice: ${spoken(shown.voice)}` : '') + (shown.error ? ` Error ${shown.error}.` : '') + (flags.length ? ` Flags: ${flags.join(', ')}.` : '')
}

// ---- the suspension --------------------------------------------------------------------------------------------------------

// The page's own copy of the suspension: for the settings, the resting height, and the picture of a recorded ride
const sprung = new Suspension(SPRUNG)
const SETTINGS = [['stiffness', 1000, v => `${v} N/mm`], ['preload', 1, v => `${v} N`], ['compression', 1, v => `${v} N·s/m`], ['rebound', 1, v => `${v} N·s/m`]]
for (const [name, factor, text] of SETTINGS) {
  const set = () => { sprung[name] = $(name).value * factor; $(`${name}-value`).textContent = text($(name).value); live?.worker.postMessage({ suspension: { [name]: sprung[name] } }) }
  $(name).addEventListener('input', set); set()
}
$('road').addEventListener('change', () => { scene.bumps = $('road').value === 'bumps'; live?.worker.postMessage({ road: $('road').value }) })
const mm = metres => `${(metres * 1000).toFixed(0)} mm`
const showSprings = readout('spring-list', [
  ['Sag at rest', () => `${mm(sprung.sag)}, ${(sprung.sag / sprung.travel * 100).toFixed(0)} % of ${mm(sprung.travel)}`, () => sprung.sag <= 0 || sprung.sag >= sprung.travel],
  ['Pushed in now', s => mm(s.used ?? sprung.sag), s => s.used >= sprung.travel],
  ['Hit the stop', s => live ? `${s.hits ?? 0} times` : 'not in a recording', s => live && s.hits > 0],
])

// ---- the scene -------------------------------------------------------------------------------------------------------------

// What the wheel's light sensor is given for the time of day, as a part of its full reading. Made-up levels: the program
// lights the headlight in its automatic mode below about 0.27 and puts it out above about 0.32
const daylight = () => sky(Number($('hour').value)).dark ? 0.05 : 0.6
const setHour = () => { scene.hour = Number($('hour').value); const h = Math.floor(scene.hour) % 24, m = Math.round(scene.hour % 1 * 60)
  $('hour-value').textContent = `${String(h).padStart(2, '0')}:${String(m).padStart(2, '0')}`
  document.querySelector('.dusk').style.opacity = 1 - 0.7 * sky(scene.hour).light
  live?.worker.postMessage({ daylight: daylight() }) }
$('hour').addEventListener('input', setHour); setHour()

const CHARTS = [['kmh', 'Speed, km/h', '#ffb86b', 1], ['pitch', 'Pedals tilted, °', '#8ad7ff', DEGREES], ['amps', 'Battery current, A', '#ff7a8a', 1]]

const history = new History(60)                   // the last minute of a live ride, for the chart

// Three small line charts of the ride, one above the other, with a line at the moment being shown: a recorded ride whole,
// or the last minute of a live one
function drawChart() {
  const series = live ? history : recording, now = live ? history.start + history.duration : time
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

// ---- the bar at the bottom ---------------------------------------------------------------------------------------------

$('play').addEventListener('click', () => { if (recording && time >= recording.duration) time = 0; playing = !playing })
$('scrub').addEventListener('input', e => { if (recording) { time = e.target.value / 1000 * recording.duration; playing = false } })
$('rate').addEventListener('click', () => { rate = rate === 1 ? 0.25 : rate === 0.25 ? 2 : 1; $('rate').textContent = `${rate}×` })
$('export').addEventListener('click', () => {
  const link = document.createElement('a')
  link.href = URL.createObjectURL(new Blob([JSON.stringify(gltf())], { type: 'model/gltf+json' })); link.download = 'wheel-and-rider.gltf'; link.click()
})

// ---- riding it yourself --------------------------------------------------------------------------------------------------

const keys = new Set()
const banner = text => { $('banner').hidden = !text; $('banner').textContent = text ?? '' }

function stopLive() { if (live) { live.worker.terminate(); live = null; banner(null); $('live-state').textContent = 'Stopped.' } }

// What the chosen battery and display call themselves, for the worker
function chosenParts() {
  const pack = picked.get($('pack').value), screen = picked.get($('screen').value)
  return { pack: pack && `${pack.name}-${pack.compiled}-${pack.version[0]}.${String(pack.version[1]).padStart(2, '0')}`, display: screen?.version }
}
const picked = new Map()

// Start a live ride with a controller program: its name for the title, and its bytes
function startLive(name, firmware) {
  stopLive(); recording = null; playing = false; time = 0
  state = { ...STANDING, rise: sprung.travel - sprung.sag }      // not the last picture of the recorded ride
  for (const button of document.querySelectorAll('#ride-list button')) button.classList.remove('on')
  $('scrub').value = 0; $('clock').textContent = ''
  const worker = new Worker(new URL('./worker.js', import.meta.url), { type: 'module' })
  live = { worker, lean: 0, tip: 0 }; pace.clear(); history.clear(); for (const id of ['power', 'lift']) $(id).classList.remove('held')
  $('subtitle').textContent = `Live · ${name}`
  worker.onmessage = ({ data }) => {
    if (data.say) { $('live-state').textContent = data.say; banner(data.busy ? data.say : null) }
    if (data.state) {
      state = data.state
      pace.add(performance.now() / 1000, state.time); history.add(state)
      const fresh = heard.take({ beeps: state.beeps, voice: state.shown?.voice })
      if (speaker) { if (fresh.beeps) speaker.beep(fresh.beeps); if (fresh.voice) speaker.say(fresh.voice) }
    }
  }
  worker.onerror = error => { $('live-state').textContent = `It stopped: ${error.message}`; banner(null) }
  worker.postMessage({ firmware, parts: chosenParts(), suspension: Object.fromEntries(SETTINGS.map(([name]) => [name, sprung[name]])), road: $('road').value, daylight: daylight() })
}
$('firmware').addEventListener('change', async e => { const file = e.target.files[0]; if (file) startLive(file.name, new Uint8Array(await file.arrayBuffer())) })
$('ride').addEventListener('click', async () => { const option = $('version').selectedOptions[0]; if (option) startLive(option.textContent, await bytes(option.value)) })

// Offer the controller files that this copy of the project holds, if the page is served from one, with the battery and
// display programs it lists, and start a ride with the newest controller. Without them, show the recorded rides
async function offerLocal() {
  const [files, packs, screens] = await Promise.all([available(), parts('bms'), parts('display')])
  const fill = (id, list, key) => list.forEach((item, k) => { const option = document.createElement('option'); option.value = key(item, k); option.textContent = item.label; $(id).append(option) })
  fill('version', files, item => item.file)
  fill('pack', packs, (item, k) => { picked.set(`pack ${k}`, item); return `pack ${k}` })
  fill('screen', screens, (item, k) => { picked.set(`screen ${k}`, item); return `screen ${k}` })
  if (!files.length) { $('rides').hidden = false; document.querySelector('[data-panel=rides]').classList.add('on'); document.querySelector('#ride-list button')?.click(); return }
  $('local').hidden = false
  $('own').textContent = 'Or choose another decrypted controller file:'
  $('ride').click()
}

// The wheel's buttons: the power button and the switch under the handle both work only while they are held
function hold(id, message) {
  const set = down => { if (!live || $(id).classList.contains('held') === down) return; $(id).classList.toggle('held', down); live.worker.postMessage({ [message]: down }) }
  $(id).addEventListener('pointerdown', () => set(true))
  for (const end of ['pointerup', 'pointerleave', 'pointercancel']) $(id).addEventListener(end, () => set(false))
  return set
}
const press = hold('power', 'button'), lift = hold('lift', 'lifted')
$('stand').addEventListener('click', () => { if (live) { live.lean = 0; live.tip = 0; live.worker.postMessage({ stand: true }) } })

// Sound: off until the button is pressed, as browsers ask. Beeps for the beeper's pin, the browser's voice for the messages
let speaker = null
const heard = new Heard()
$('sound').addEventListener('click', () => { if (speaker) { speaker.close(); speaker = null } else { speaker = new Speaker(); speaker.beep() } $('sound').classList.toggle('on', Boolean(speaker)) })

addEventListener('keydown', e => {
  if (!live || e.target.closest?.('input, select')) return
  const key = e.key.toLowerCase()
  if (!e.repeat) { keys.add(key); if (key === 'p') press(true); if (key === 'l') lift(true) }
  if ([' ', 'arrowup', 'arrowdown', 'arrowleft', 'arrowright'].includes(key)) e.preventDefault()
})
addEventListener('keyup', e => { const key = e.key.toLowerCase(); keys.delete(key); if (key === 'p') press(false); if (key === 'l') lift(false) })

const LEAN = 20, TIP = 40                           // how far the keys lean the rider: forward and back, and to the side [degrees]

let told = {}                                       // the lean last sent, and the worker it was sent to

// Move the rider's lean with the keys held down, and tell the worker when it has changed
function steer(seconds) {
  const held = (...names) => names.some(n => keys.has(n))
  const ahead = (held('arrowup', 'w') ? 1 : 0) - (held('arrowdown', 's') ? 1 : 0), side = (held('arrowright', 'd') ? 1 : 0) - (held('arrowleft', 'a') ? 1 : 0)
  live.lean = Math.max(-LEAN, Math.min(LEAN, live.lean + ahead * 15 * seconds)); live.tip = side ? Math.max(-TIP, Math.min(TIP, live.tip + side * 50 * seconds)) : live.tip * Math.exp(-seconds * 4)
  if (held(' ')) { live.lean *= Math.exp(-seconds * 6) }
  if (told.worker === live.worker && told.lean === live.lean && told.tip === live.tip) return
  told = { worker: live.worker, lean: live.lean, tip: live.tip }
  live.worker.postMessage({ lean: live.lean / DEGREES, tip: live.tip / DEGREES })
}

// ---- every picture -------------------------------------------------------------------------------------------------------

let before = performance.now()
function frame(now) {
  const seconds = Math.min(0.1, (now - before) / 1000); before = now
  scene.time += seconds
  if (live) steer(seconds)
  else if (recording) {
    if (playing) { time += seconds * rate; if (time >= recording.duration) { time = recording.duration; playing = false } }
    state = { rise: sprung.travel - sprung.sag, ...recording.at(time) }
    $('scrub').value = time / recording.duration * 1000; $('clock').textContent = `${time.toFixed(1)} s`
  }
  document.querySelector('footer').hidden = !recording             // the bar is for recorded rides only
  $('play').textContent = playing ? '❚❚' : '▶'
  frames.add(now / 1000, ++pictures)
  // the display and the lights follow the controller's last message, the headlight its timer output
  const shown = live ? state.shown ?? null : null, rows = dots(shown, scene.time), strips = lights(shown, scene.time)
  scene.shown = rows; scene.lights = strips; scene.braking = Boolean(shown?.braking)
  scene.headlight = live ? state.headlight ?? 0 : 0
  showReadings(); showPace()
  if (!$('charts').hidden) drawChart()
  if (!$('speed').hidden) showSpeed()
  if (!$('springs').hidden) showSprings()
  if (!$('shown').hidden) showDisplay(shown, rows, strips)
  scene.draw(state)
  requestAnimationFrame(frame)
}

listRides().then(offerLocal)
requestAnimationFrame(frame)
