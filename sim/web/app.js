// The page: plays recorded rides in the 3D view, shows readings and charts, and can run a controller program live.
import { Scene } from './scene.js'
import { gltf } from './gltf.js'
import { Recording } from '../engine/recording.js'
import { available, bytes } from './firmware.js'

const $ = id => document.getElementById(id)
const scene = new Scene($('view'))
const DEGREES = 180 / Math.PI

let recording = null             // the ride being played
let time = 0, playing = true, rate = 1
let live = null                  // the worker that runs a controller program, and its latest state
// A wheel standing still and switched off: what is shown before a ride is chosen, and while a live one switches on
const STANDING = { x: 0, z: 0, heading: 0, roll: 0, pitch: 0, lean: 0, spin: 0, kmh: 0, torque: 0, amps: 0, volts: 84, driven: false, fallen: false }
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
    rides.forEach((ride, k) => {
      const item = document.createElement('li'), button = document.createElement('button')
      button.innerHTML = `<b></b><small></small>`; button.querySelector('b').textContent = ride.title
      button.querySelector('small').textContent = `${ride.what} ${ride.seconds} s, controller ${String(ride.version).replace(/^(\d)/, '$1.')}.`
      button.addEventListener('click', async () => open(await (await fetch(`rides/${ride.file}`)).json(), button))
      item.append(button); list.append(item)
      if (k === 0) button.click()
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
const cells = READINGS.map(([name]) => { const dt = document.createElement('dt'), dd = document.createElement('dd'); dt.textContent = name; $('reading-list').append(dt, dd); return dd })

function showReadings() { READINGS.forEach(([, text, warn], k) => { cells[k].textContent = text(state); cells[k].classList.toggle('warn', Boolean(warn?.(state))) }) }

const CHARTS = [['kmh', 'Speed, km/h', '#ffb86b', 1], ['pitch', 'Pedals tilted, °', '#8ad7ff', DEGREES], ['amps', 'Battery current, A', '#ff7a8a', 1]]

// Three small line charts of the ride, one above the other, with a line at the moment being shown
function drawChart() {
  const canvas = $('chart'), c = canvas.getContext('2d'), wide = canvas.width, high = canvas.height / CHARTS.length
  c.clearRect(0, 0, canvas.width, canvas.height)
  if (!recording) return
  c.font = '22px system-ui, sans-serif'
  CHARTS.forEach(([field, title, colour, factor], k) => {
    let [low, top] = recording.range(field).map(x => x * factor); low = Math.min(low, 0); top = Math.max(top, 0); if (top - low < 1e-9) top = low + 1
    const x = t => 10 + t / recording.duration * (wide - 20), y = value => k * high + high - 14 - (value * factor - low) / (top - low) * (high - 50)
    c.strokeStyle = '#ffffff30'; c.lineWidth = 1; c.beginPath(); c.moveTo(10, y(0)); c.lineTo(wide - 10, y(0)); c.stroke()
    c.strokeStyle = colour; c.lineWidth = 3; c.beginPath()
    for (let i = 0; i < recording.length; i++) { const row = recording.row(i); i ? c.lineTo(x(row.time), y(row[field])) : c.moveTo(x(row.time), y(row[field])) }
    c.stroke()
    c.fillStyle = '#fff9f0c0'; c.fillText(`${title}   ${low.toFixed(0)} to ${top.toFixed(0)}`, 12, k * high + 26)
  })
  c.strokeStyle = '#fff9f0'; c.lineWidth = 2; c.beginPath(); const at = 10 + time / recording.duration * (wide - 20); c.moveTo(at, 0); c.lineTo(at, canvas.height); c.stroke()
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

// Start a live ride with a controller program: its name for the title, and its bytes
function startLive(name, firmware) {
  stopLive(); recording = null; playing = false; time = 0
  state = { ...STANDING }                          // not the last picture of the recorded ride
  for (const button of document.querySelectorAll('#ride-list button')) button.classList.remove('on')
  $('scrub').value = 0; $('clock').textContent = ''
  const worker = new Worker(new URL('./worker.js', import.meta.url), { type: 'module' })
  live = { worker, lean: 0, tip: 0 }
  $('subtitle').textContent = `Live · ${name}`
  worker.onmessage = ({ data }) => {
    if (data.say) { $('live-state').textContent = data.say; banner(data.busy ? data.say : null) }
    if (data.state) {
      state = data.state
      // how fast the wheel's time runs against the clock on the wall, over the last two seconds or more
      const now = performance.now() / 1000
      if (!live.since) live.since = [now, state.time]
      else if (now - live.since[0] >= 2) { live.pace = (state.time - live.since[1]) / (now - live.since[0]); live.since = [now, state.time]; window.pace = live.pace
        if (live.pace < 0.9) $('live-state').textContent = `Riding in slow motion, at ${live.pace.toFixed(1)} of real speed: this computer cannot keep up.` }
    }
  }
  worker.onerror = error => { $('live-state').textContent = `It stopped: ${error.message}`; banner(null) }
  worker.postMessage({ firmware })
}
$('firmware').addEventListener('change', async e => { const file = e.target.files[0]; if (file) startLive(file.name, new Uint8Array(await file.arrayBuffer())) })
$('ride').addEventListener('click', async () => { const option = $('version').selectedOptions[0]; if (option) startLive(option.textContent, await bytes(option.value)) })

// Offer the controller files that this copy of the project holds, if the page is served from one
async function offerLocal() {
  const files = await available()
  if (!files.length) return
  for (const { file, label } of files) { const option = document.createElement('option'); option.value = file; option.textContent = label; $('version').append(option) }
  $('local').hidden = false
  $('own').textContent = 'Or choose another decrypted controller file:'
}
addEventListener('keydown', e => { if (live && !e.repeat) keys.add(e.key.toLowerCase()); if (live && [' ', 'arrowup', 'arrowdown'].includes(e.key.toLowerCase())) e.preventDefault() })
addEventListener('keyup', e => keys.delete(e.key.toLowerCase()))

// Move the rider's lean with the keys held down, and tell the worker
function steer(seconds) {
  const held = (...names) => names.some(n => keys.has(n))
  const ahead = (held('arrowup', 'w') ? 1 : 0) - (held('arrowdown', 's') ? 1 : 0), side = (held('arrowright', 'd') ? 1 : 0) - (held('arrowleft', 'a') ? 1 : 0)
  live.lean = Math.max(-8, Math.min(8, live.lean + ahead * 6 * seconds)); live.tip = side ? Math.max(-25, Math.min(25, live.tip + side * 40 * seconds)) : live.tip * Math.exp(-seconds * 4)
  if (held(' ')) { live.lean *= Math.exp(-seconds * 6) }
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
    state = recording.at(time)
    $('scrub').value = time / recording.duration * 1000; $('clock').textContent = `${time.toFixed(1)} s`
    if (!$('charts').hidden) drawChart()
  }
  $('play').textContent = live ? '●' : playing ? '❚❚' : '▶'
  showReadings()
  scene.draw(state)
  requestAnimationFrame(frame)
}

listRides()
offerLocal()
requestAnimationFrame(frame)
