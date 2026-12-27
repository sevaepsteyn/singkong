// The choices that sit on the boxes of the Architecture drawing: which program the controller runs, what the display
// is, what the battery packs are or report as; and controls that work at once: the charger's plug, and for each battery the level and whether it is in the wheel. A box of architecture.js names its choice (`choice`) and the line of its name
// that shows it (`line`), which drawing.js makes a button. The controls themselves are in index.html, in the Architecture panel: one
// `<div class="choice" data-choice="…">` for each choice, shown in the card at the box when the box or its button is clicked.
//
// To put one more control on a box: add it inside that box's div in index.html. For a new choice: give the box
// `choice` and `line` in architecture.js, add a div with that name and a `<span id="note-…">` for its note, list it
// here, and have the page say what is picked and what the ride has (app.js, showChoices).
import { PARTS } from './architecture.js'

// Each choice, with the ids of its controls in the page
export const CHOICES = {
  controller: { controls: ['version', 'firmware'] },
  display: { controls: ['screen-kind', 'screen', 'screen-file'] },
  pack: { controls: ['pack-kind', 'pack', 'pack-file'] },
  microphone: { controls: ['microphone'] },         // one element, filled by microphone.js; it takes effect at once, not at the next ride
  charger: { controls: ['charger-kind', 'charger'] },   // works at once, in the ride that is running; the Charger panel has the same two
  battery3: { controls: ['level', 'fit3'] },      // the same: the level of both batteries, and this one taken out or put back
  battery4: { controls: ['level4', 'fit4'] },
  sound: { controls: ['sound-on', 'speaker'] },   // the same: the page's sound, and the speaker its beeps go to
}

// The boxes that carry a choice
export const carriers = choice => PARTS.filter(part => part.choice === choice)

const version = ([whole, hundredths]) => `${whole}.${String(hundredths).padStart(2, '0')}`

// A choice in words: { short: for the box, long: for a sentence }, or null if nothing is chosen.
// controller: { name }. display and pack: { kind: 'model', version: [whole, hundredths] or none } or { kind: 'real', file: its label }
export function label(choice, pick) {
  if (choice === 'controller') return pick.name ? { short: pick.name, long: pick.name } : null
  if (pick.kind === 'real') return pick.file ? { short: pick.file, long: `${choice === 'pack' ? 'Battery' : 'Display'} firmware ${pick.file}` } : null
  return pick.version ? { short: `emulated, as ${version(pick.version)}`, long: `emulated, reporting as ${version(pick.version)}` } : { short: 'emulated', long: 'emulated' }
}

// The charger's plug in words, for its box. kind: the one of engine/charger.js's CHARGERS that is in
export const plug = (plugged, kind) => { const words = plugged ? `${kind.short}: in` : 'not plugged in'; return { short: words, long: words } }

// The page's sound in words, for the beeper's box: its beeps are played here, or the sound is off
export const played = on => ({ short: on ? 'played here' : 'sound off', long: on ? 'played here' : 'sound off: the speaker button blinks' })

// A battery in words, for its box: its level from 0 to 1, as it is now, or that it is out of the wheel
export const charged = (level, fitted = true) => { const words = fitted ? `level ${Math.round(level * 100)} %` : 'not fitted'; return { short: words, long: words } }

// The button that takes the battery of this line out or puts it back: its words, whether it can be pressed, and why not.
// batteries: the worker's two. ready: a wheel is there. The worker keeps the last one in as well
export function taking(batteries, line, ready) {
  const own = batteries?.find(b => b.line === line), other = batteries?.find(b => b.line !== line), last = Boolean(own?.fitted && other && !other.fitted)
  return { text: own?.fitted === false ? 'Put it back' : 'Take it out', can: Boolean(ready && own) && !last, note: last ? 'The other battery is out. The last one stays in: without any, the wheel has no power.' : '' }
}

// What a choice's boxes show, and the note in the card. running: the label of what the ride has, or null with no
// ride. picked: the label of what is chosen now, or null. text null: the box keeps its own words
export function told(choice, { running, picked }) {
  if (running && picked && picked.long !== running.long) return { text: running.short, note: `Chosen: ${picked.long}. It applies from the next new ride.` }
  if (running) return { text: running.short, note: '' }
  if (picked) return { text: picked.short, note: 'It applies when a ride starts.' }
  if (choice === 'controller') return { text: 'no file yet: click here', note: 'No controller program was found here. Choose a controller file from your own copy.' }
  return { text: null, note: '' }
}

// A text cut to what a box of this width has room for at the size names are drawn, with a mark if it was cut
export function fit(text, width) {
  const room = Math.floor((width - 6) / 5.9)
  return text.length <= room ? text : `${text.slice(0, room - 1)}…`
}

// A list of the page (a select marked `data-list`) written out as buttons, so that all it offers is seen at once: pressing one
// picks it in the select, whose own `change` does the rest. The select stays the place where the choice is kept
export function spread(select) {
  const now = JSON.stringify([...select.options].map(option => [option.value, option.textContent, option.disabled]))
  const press = () => [...list.children].forEach((button, k) => button.setAttribute('aria-pressed', select.options[k].selected))
  const list = select.nextElementSibling?.classList.contains('list') ? select.nextElementSibling : select.ownerDocument.createElement('div')
  if (list.dataset.has === now) { press(); return }                 // the same list: its buttons, and the keyboard on one of them, stay
  list.dataset.has = now; list.className = 'list'; list.setAttribute('role', 'group'); list.setAttribute('aria-label', select.getAttribute('aria-label') ?? '')
  const buttons = [...select.options].map(option => {
    const button = select.ownerDocument.createElement('button')
    button.type = 'button'; button.textContent = option.textContent; button.disabled = option.disabled
    button.addEventListener('click', () => {
      if (option.selected) return
      select.value = option.value; press()
      select.dispatchEvent(new Event('change', { bubbles: true }))
    })
    return button
  })
  list.replaceChildren(...buttons); press()
  if (!list.parentNode) select.after(list)
}
