// The rider somebody enters in the Rider panel: what may be entered, in metric and in US units, and how it is kept between
// visits. Heights in metres and weights in kilograms, whatever they were typed in. No page here: app.js has the fields.

import { RIDERS } from '../engine/rider.js'

const INCH = 0.0254, POUND = 0.45359237              // in metres and in kilograms: exact, by definition
const KEY = 'ks-sim-rider'                           // where the browser keeps the custom rider

// What may be entered, lowest and highest: height [m] and mass [kg]. Made up: wide enough for nearly every adult, and no
// wider than the figure and the ride were looked at with. The words give the US limits rounded inwards
export const LIMITS = { height: [1.4, 2.1], mass: [40, 150] }
const WORDS = { height: 'The height must be between 140 and 210 cm (4 ft 8 in to 6 ft 10 in).', mass: 'The weight must be between 40 and 150 kg (89 to 330 lb).' }
const LOAD = 120                                     // the load KingSong gives for the S16 Pro [kg]

// Between the units: a height as feet and inches, with inches to a tenth, and back; a weight as pounds and back
export function feet(height) { const tenths = Math.round(height / INCH * 10); return { feet: Math.floor(tenths / 120), inches: tenths % 120 / 10 } }
export const metres = (feet, inches) => (feet * 12 + inches) * INCH
export const pounds = mass => mass / POUND
export const kilograms = pounds => pounds * POUND

// The number in a field, NaN if there is none: an empty field is not a 0
export const number = text => String(text).trim() === '' ? NaN : Number(String(text).trim().replace(',', '.'))

// What is wrong with a height or a mass, in plain words, or null if it may be used. A hair is allowed for the rounding of units
export function refused(name, value) {
  const [low, high] = LIMITS[name]
  return value >= low - 1e-9 && value <= high + 1e-9 ? null : WORDS[name]
}

// What to say of a rider that may be used but is more than KingSong allows for, or null
export const heavy = rider => rider.mass > LOAD ? `More than the ${LOAD} kg (264 lb) KingSong gives as the wheel's load.` : null

// How a rider is named where two custom ones must be told apart
export const named = rider => rider.custom ? `${rider.name}, ${(rider.height * 100).toFixed(0)} cm, ${rider.mass.toFixed(1)} kg` : rider.name

// Whether two riders ride and look the same
export const same = (a, b) => a.mass === b.mass && a.height === b.height && a.build === b.build

// Keep the custom rider in the browser, and find it again. store: the browser's localStorage, or null. What is found is
// not trusted: anything missing or outside the limits gives the rider Custom starts as
export function keep(store, { build, mass, height }) { try { store?.setItem(KEY, JSON.stringify({ build, mass, height })) } catch { /* full, or not allowed: it is not remembered */ } }
export function found(store) {
  const first = RIDERS.find(r => r.custom)
  try {
    const { build, mass, height } = JSON.parse(store?.getItem(KEY))
    const sound = ['female', 'male'].includes(build) && [mass, height].every(Number.isFinite) && !refused('mass', mass) && !refused('height', height)
    return sound ? { ...first, build, mass, height } : first
  } catch { return first }
}
