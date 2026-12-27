// What the Readings panel says of three things that KingSong's program keeps for itself: the speed limit it works with now, how hard
// it drives the motor, and its fault and warning bits. store.js reads them (dials()); this file only puts them into words. A row says
// nothing while the program does not run, or while the figure would be an old one.
// The numbers and their meanings are those of docs/troubleshooting.md; the bits are the same in all 20 versions (docs/controller/reference.md,
// "The limit now, the motor drive and the warning bits").

export const NOTHING = '–'
const LOW = 'the battery is low (from 70 V down the limit falls)'

// number → [what it means, what is heard], in the words of docs/troubleshooting.md
const WARNINGS = {
  1: ['Motor position sensor', '3 beeps every 4 s, or a voice'], 2: ['Motor overloaded or blocked'], 3: ['Motor overloaded: its current limit is being lowered'],
  5: ['Motor current sensors wrong', '1 beep every 4 s'], 6: ['Motor driver protection tripped', '1 beep every 4 s'], 7: ['Motion sensor does not answer', '1 beep every 4 s'], 8: ['Voltage calibration damaged'],
  17: ['Motor position sensor', '3 beeps every 4 s, or a voice'], 18: ['Too much motor load: the pedals tilt back. Slow down', '4 quick beeps, again and again'], 19: ['Wheel spinning freely: the motor is stopped'],
  20: ['Too much battery current', '3 beeps every 6 s'], 21: ['Motor too hot', '1 beep every 2 s, or a voice'], 22: ['Motor electronics too hot', '3 beeps every 4 s, or a voice'],
  23: ['Charging stopped: too much current or voltage', '2 beeps every 3 s, or a voice'], 24: ['Charging stopped: your charge limit is reached'], 25: ['Charging stopped: a battery is too hot to charge', '2 beeps every 3 s, or a voice'],
  26: ['Battery warning', '2 beeps about every 0.6 s, or a voice'], 27: ['A battery does not answer', '2 beeps about every 0.6 s, or a voice'], 28: ['Serial number not valid', 'beeps all the time'],
  29: ['Battery below 60 V while riding'], 31: ['Voltage above 95 V'], 32: ['Lift switch active since switching on'], 35: ['Battery is not an S16 type'],
}
// How these sound was read in all 20 versions; the others only in 2.55, so for an older version they are given without a sound
const EVERYWHERE = [1, 5, 6, 17, 18, 20, 22]

// One warning in plain words
export function warning(number, version) {
  const [means, sound] = WARNINGS[number] ?? ['The meaning of this number is not known']
  return `${number}: ${means}.${sound && (version === '2.55' || EVERYWHERE.includes(number)) ? ` Heard as ${sound}.` : ''}`
}

const kmh = v => `${v.toFixed(Number.isInteger(Math.round(v * 10) / 10) ? 0 : 1)}`

// The rows, from what store.dials() gave (null: not known, or off) and whether the program drives the motor
export function limitNow(d, driven) {
  if (!d || !driven) return NOTHING                  // it works the limit out only while it balances: before that memory holds an old one
  return d.limit === null ? 'none, tilt-back is off' : `${kmh(d.limit)} km/h${lowered(d) ? ` (set ${d.set})` : ''}`
}
export const driveNow = d => !d ? NOTHING : `${Math.round(d.drive)} % (tilts at ${d.tilts})`
export const warningsNow = d => !d ? NOTHING : d.warnings.length ? d.warnings.join(', ') : 'none'
export const lowered = d => Boolean(d) && d.limit !== null && d.limit < d.set - 0.05
export const overloaded = d => Boolean(d) && d.drive > d.tilts

// The fuller words, a line each; none when there is nothing to explain
export function explained(d, driven) {
  if (!d) return []
  const lines = d.warnings.map(n => warning(n, d.version))
  if (driven && lowered(d)) {
    const why = [d.low && LOW, d.warnings.includes(17) && 'the motor position sensor has a fault'].filter(Boolean)
    lines.unshift(`Speed limit ${kmh(d.limit)}, not ${d.set} km/h: ${why.length ? why.join(', and ') : d.limit === d.top ? 'this version goes no higher, whatever is set' : 'lowered by the program, likely for a cold battery'}. The pedals tilt back from ${kmh(d.limit + 4)} km/h.`)
  }
  if (driven && overloaded(d) && !d.warnings.includes(18)) lines.push(`Motor driven above ${d.tilts} % of its full drive: the pedals tilt back.`)
  return lines
}
