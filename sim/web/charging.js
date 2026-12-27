// What the Charger panel says, worked out from the ride's state: whether the charger can be plugged in or taken out now and
// why not, and how the charging goes. The page's app.js puts the words in place; the Charger box of the Architecture drawing
// has the same controls and the same state. The rule itself is kept by the worker, which knows whether the wheel is parked.
import { CHARGERS, timeLeft } from '../engine/charger.js'
import { Battery, S16 } from '../engine/motor.js'

// One of the chargers by its id
export const kindOf = id => CHARGERS.find(kind => kind.id === id) ?? CHARGERS[0]

// What a charger can give, in words: both together, if there are two
export const gives = ({ volts, amps, count }) => count > 1 ? `${volts} V, ${count} × ${amps} A = ${count * amps} A` : `${volts} V, up to ${amps} A`

// Why the charger cannot be plugged in now, or '' if it can. The page's rule, not the program's: only on the stand.
// state: the ride's state as the worker posts it. ready: whether there is a ride whose wheel is made
export function refusal(state, ready) {
  if (!ready) return 'Wait until the wheel is ready.'
  if (state.plugged || state.parked) return ''
  if (state.fallen) return 'The wheel is down. Stand it up, then park it on its stand to charge.'
  if (Math.abs(state.kmh) >= 1) return 'The wheel is rolling. Stop, then park it on its stand to charge: hold the lift switch (L).'
  return 'The charger goes in only while the wheel is parked on its stand: hold the lift switch (L) to park it.'
}

// What KingSong's program does about the charger, in words, and whether something is wrong.
// state.stopped: the program holds pin C1 high, by which it stops the current. state.fault: the error it showed. The error numbers are in docs/troubleshooting.md
export function doing(state) {
  if (!state.plugged) return { text: 'no charger in', warn: false }
  const error = state.fault ?? 0, stopped = Boolean(state.stopped)
  const why = { 23: 'more than 12 A, or above 86 V', 24: 'your charge limit is reached', 25: 'a battery is too hot to charge' }[error]
  if (error) return { text: `error ${error}${why ? `: ${why}` : ''}. ${stopped ? 'It stopped the current' : 'The current is not stopped'}`, warn: error !== 24 }
  if (!state.powered) return { text: 'starting', warn: false }
  if (stopped) return { text: 'holds the current back', warn: false }          // as in the first second, while it measures its current sensor at rest
  return { text: state.charging > 0 ? 'lets the current through' : 'lets it through, none flows', warn: false }
}

// Seconds as hours and minutes, rounded up to a minute
export function clock(seconds) {
  const minutes = Math.ceil(seconds / 60)
  return minutes < 60 ? `${minutes} min` : `${Math.floor(minutes / 60)} h ${String(minutes % 60).padStart(2, '0')} min`
}

// How long until the battery is full, in words: while it charges, or, with the charger out, what the chosen one would take
export function remaining(state, kind) {
  const share = (state.batteries?.filter(b => b.fitted).length ?? 2) / 2                       // with one of the two batteries out: half the size, twice the resistance
  const battery = new Battery({ ...S16.battery, ampHours: S16.battery.ampHours * share, resistance: S16.battery.resistance / share }); battery.charge = state.level ?? 1
  const seconds = timeLeft({ volts: kind.volts, amps: kind.amps * kind.count }, battery)
  if (seconds === 0) return 'full'
  if (state.plugged && !(state.charging > 0)) return 'not charging'
  return seconds === null ? 'never: its voltage is too low' : `about ${clock(seconds)}`
}

// The rows of the panel: [name, text(state), whether it is a warning(state)]. chosen(): the charger picked
export const rows = chosen => [
  ['Charger', s => s.plugged ? 'plugged in' : 'not plugged in'],
  ['It can give', () => gives(chosen())],
  ['Current into the battery', s => `${(s.charging ?? 0).toFixed(1)} A`],
  ['Battery level', s => `${((s.level ?? 1) * 100).toFixed(2)} %`],
  ['Battery voltage', s => `${s.volts.toFixed(2)} V`],
  ['Time to full', s => remaining(s, chosen())],
  ['Motor', s => s.driven ? 'driving' : 'off'],
]
