// The state behind the Wheel settings panel: what the wheel's memory holds, what was sent, and whether the program took it.
// No page and no worker here, so that it can be tested alone. Times are seconds of the wheel's time.
import { setting, action, same } from './settings.js'
import { FURTHEST } from './odometer.js'

const WAIT = 1.5                                     // how long a change has to show in the wheel's memory

export class Remote {
  known = {}                                         // what the wheel holds: { id: value }, as store.js reads it; empty while not known
  #send; #changes = new Map()                        // id: { value, time, refused }

  // send(commands): gives a list of commands to the wheel
  constructor(send) { this.#send = send }

  forget() { this.known = {}; this.#changes.clear() }

  // What the wheel's memory holds now, or null if that cannot be read
  has(settings) {
    this.known = settings ?? {}
    for (const [id, change] of this.#changes) if (same(this.known[id], change.value)) this.#changes.delete(id)
  }

  // Call this with every picture of the ride: a change that has not shown by now was not taken. Switching off ends the waiting.
  // The worker tells only of what has changed, so a value put back to what the wheel held all along never shows: it holds it
  tick(time, powered) {
    if (!powered) this.#changes.clear()
    for (const [id, change] of this.#changes) if (!change.refused && time - change.time > WAIT) { if (same(this.known[id], change.value)) this.#changes.delete(id); else change.refused = true }
  }

  // A control was changed: send it
  set(id, value, time) {
    const commands = setting(id).write(value, this.known)
    this.#changes.set(id, { value, time, refused: !commands.length })
    if (commands.length) this.#send(commands)
  }

  // A button was pressed
  press(id) { this.#send([action(id).bytes]) }

  // How the last change of a setting stands: 'sent', 'refused', or nothing to say
  word(id) { const change = this.#changes.get(id); return !change ? '' : change.refused ? 'refused' : 'sent' }
  // The value to show: the one just chosen while it is on its way, else what the wheel holds
  value(id) { const change = this.#changes.get(id); return change && !change.refused ? change.value : this.known[id] }
}

// What the panel says above its controls. riding: a ride is there; state: its last picture; version: the program's, null if store.js
// does not know its memory, undefined before the first look; known: what the wheel holds
export function sentence({ riding, state, version, known }) {
  if (!riding) return 'No ride is running.'
  if (state.time === undefined) return 'The ride is starting…'
  if (version === undefined) return 'Reading the settings…'
  const off = 'The wheel is switched off. Hold the power button for two seconds to switch it on.'
  if (version === null) return `${state.powered ? '' : off + ' '}Where this controller program keeps its settings is not known here, so they cannot be shown or changed. The buttons work.`
  if (!state.powered) return `${off} These are the settings saved in its flash memory; they can be changed only while it is on.`
  return 'Read from the memory of the simulated chip.' + (known.lock ? ' The wheel is locked.' : '')
    + (known.password ? ' It has a connection password: until a phone has logged in, the program takes no changes.' : '')
}

const time = s => s < 60 ? `${s} s` : s < 3600 ? `${Math.floor(s / 60)} min ${s % 60} s` : `${Math.floor(s / 3600)} h ${Math.floor(s % 3600 / 60)} min`

// The wheel's counters in words. distance: as store.js gives it, or null. Those of this power-on are there only while the wheel is on
export function travelled(distance) {
  if (!distance) return { total: '…', trip: '…', on: '…', top: '…', all: '…', caps: '' }
  const { odometer, trip, on, all, top, caps } = distance, off = 'switched off', past = odometer > caps.over
  const now = `the program takes alarms and tilt-back up to ${past ? caps.above : caps.below} km/h.`
  return { total: `${(odometer / 1000).toFixed(odometer < 1e5 ? 2 : 1)} km`, trip: trip === undefined ? off : `${(trip / 1000).toFixed(2)} km`, on: on === undefined ? off : time(on),
    top: top === undefined ? off : `${top.toFixed(1)} km/h`, all: time(all),
    caps: past ? `Past ${caps.over / 1000} km ${now}` : `Up to ${caps.over / 1000} km ${now}${caps.above > caps.below ? ` Past that, up to ${caps.above}.` : ''}` }
}

// What was typed as an odometer in km, in whole metres; null if it is not a distance the page sets
export function metres(typed) {
  const m = typed.trim() === '' ? NaN : Math.round(Number(typed.replace(',', '.')) * 1000)
  return m >= 0 && m <= FURTHEST ? m : null
}
