// Draws the Wheel settings panel from the list in settings.js: a folding group of controls for each group there. What is
// known and what is sent is kept by remote.js; this file only shows it. The panel can be moved to a window of its own, so
// its elements are held here and never looked up.
import { GROUPS, SETTINGS, ACTIONS, same } from './settings.js'
import { travelled, metres } from './remote.js'

const ABSENT = 'This controller version does not have it.'
const REFUSED = 'The wheel did not take this.', STANDING = ' It takes it only at a standstill.', NEW = ' A new wheel also refuses high speeds.'

// An element with its properties and what is in it
const make = (tag, props = {}, ...inside) => { const e = Object.assign(document.createElement(tag), props); e.append(...inside); return e }

// One setting's control. change(value) is called when the user has chosen. Returns its elements and show(value), which
// shows what the wheel has: null while that is not known
function control(one, change) {
  const label = `${one.name}`
  if (one.kind === 'colours') {
    const inputs = Array.from({ length: one.count }, (_, k) => make('input', { type: 'color', ariaLabel: `${label} ${k + 1}` }))
    for (const input of inputs) input.addEventListener('change', () => change(inputs.map(i => i.value)))
    return { element: make('div', { className: 'row' }, label, make('span', { className: 'colours' }, ...inputs)), inputs, show: v => { if (v) inputs.forEach((input, k) => { input.value = v[k] }) } }
  }
  if (one.kind === 'choice') {
    const select = make('select', { className: 'pill small' }, ...one.choices.map(([value, text]) => make('option', { value, textContent: text })))
    select.addEventListener('change', () => change(Number(select.value)))
    return { element: make('label', { className: 'row' }, label, select), inputs: [select], show: v => { select.value = v ?? '' } }
  }
  const digits = one.step < 1 ? 1 : 0, text = v => `${Number(v).toFixed(Number.isInteger(Number(v)) ? digits : 1)}${one.unit}`
  const range = make('input', { type: 'range', min: one.min, max: one.max, step: one.step }), output = make('output', { textContent: '…' })
  range.value = (one.min + one.max) / 2                // in the middle until it is known
  let moving = false                                 // while the slider is being moved, what the wheel has does not pull it back
  range.addEventListener('input', () => { moving = true; output.textContent = text(range.value) })
  range.addEventListener('change', () => { moving = false; change(Number(range.value)) })
  return { element: make('label', { className: 'row' }, label, output, range), inputs: [range], show: v => { if (moving) return; output.textContent = v === null ? '…' : text(v); if (v !== null) range.value = v } }
}

// Fill `place` with the controls. remote: a Remote; time(): the wheel's time now. Returns update(on), to be called with every
// picture while the panel is open: on is whether the wheel can take a command now
export function controls(place, remote, time) {
  const rows = [], buttons = []
  GROUPS.forEach((group, k) => {
    const box = make('details', { open: k === 0 }, make('summary', { textContent: group }))
    for (const one of SETTINGS.filter(s => s.group === group)) {
      const made = control(one, value => remote.set(one.id, value, time())), word = make('p', { className: 'quiet word', textContent: one.note ?? '' })
      box.append(made.element, word)
      rows.push({ one, made, word, shown: undefined, said: '', on: null })
    }
    const own = ACTIONS.filter(a => a.group === group)
    const line = make('p'), says = make('p', { className: 'quiet word' })
    for (const act of own) {
      const button = make('button', { className: 'pill small', textContent: act.name })
      button.addEventListener('click', () => { remote.press(act.id); says.textContent = act.says ?? '' })
      buttons.push(button); line.append(button, ' ')
    }
    if (own.length) box.append(line, says)
    place.append(box)
  })
  let was = null
  return on => {
    if (on !== was) { was = on; for (const button of buttons) button.disabled = !on }
    for (const row of rows) {
      const value = remote.value(row.one.id) ?? null, word = remote.word(row.one.id) || (on && value === null && remote.known.pitch !== undefined ? 'absent' : ''), usable = on && value !== null
      // after a refusal the control is put back to what the wheel has, though that did not change
      if (row.shown === undefined || !same(value, row.shown) || word !== row.said) { row.shown = value; row.made.show(value) }
      if (word !== row.said) { row.said = word; row.word.textContent = word === 'refused' ? REFUSED + (row.one.standing ? STANDING : '') + (row.one.capped ? NEW : '') : word === 'absent' ? ABSENT : row.one.note ?? ''; row.word.classList.toggle('refused', word === 'refused') }
      if (usable !== row.on) { row.on = usable; for (const input of row.made.inputs) input.disabled = !usable }
    }
  }
}

// Fill `place` with the wheel's counters and a field for the odometer. set(metres) is called when another one was typed in. Returns
// show(distance), for what store.js reads, and answer({ metres, done }), for what came of setting it
export function counters(place, set) {
  const rows = { total: 'Odometer', trip: 'This trip, since it was switched on', top: 'Top speed of this trip', on: 'Time switched on, this trip', all: 'Time switched on, in all' }
  const outputs = Object.fromEntries(Object.keys(rows).map(id => [id, make('output', { textContent: '…' })])), caps = make('p', { className: 'quiet' }), says = make('p', { className: 'quiet word' })
  const field = make('input', { type: 'text', inputMode: 'decimal', size: 9, ariaLabel: 'New odometer in km' }), button = make('button', { className: 'pill small', textContent: 'Set' })
  const say = (text, refused) => { says.textContent = text; says.classList.toggle('refused', refused) }
  const go = () => { const m = metres(field.value); if (m === null) say('Type a distance from 0 to 999,999 km.', true); else { say('Setting it…', false); set(m) } }
  button.addEventListener('click', go); field.addEventListener('keydown', event => { if (event.key === 'Enter') go() })
  const row = id => make('p', { className: 'row' }, rows[id], outputs[id])
  place.append(make('details', { open: true }, make('summary', { textContent: 'Distance' }), row('total'), make('p', { className: 'row' }, 'Set the odometer, km', make('span', {}, field, ' ', button)), says, caps,
    make('p', { className: 'quiet' }, "A real wheel does not offer this: no command of KingSong's program sets the odometer, only the factory settings put it to 0. Here it is written into the simulated chip's flash. If the wheel is on, it is started again."),
    row('trip'), row('top'), row('on'), row('all')))
  let was = ''
  return {
    show(distance) { const words = travelled(distance), all = JSON.stringify(words); if (all === was) return; was = all; for (const id in rows) outputs[id].textContent = words[id]; caps.textContent = words.caps; field.disabled = button.disabled = !distance },
    answer({ metres: m, done }) { if (done) { field.value = ''; say(`Set to ${m / 1000} km.`, false) } else say('Not set. The wheel must be off, resting on its stand, or balancing at a standstill, with no charger in and the lift switch let go.', true) },
  }
}
