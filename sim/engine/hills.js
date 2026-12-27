// The hills to the left of the paved road, in numbers only: dirt.js rides them, web/land.js draws the very same heights.
// Beside the road is a strip of level grass; from START on the ground rises, little by little, into long hills that go on for ever to the
// left, ahead and behind. Here and there, over whole slopes, lie moguls: short bumps in rows, each row shifted by half a bump, as on a ski slope.
// All of it is made up, and so is how much the grass holds a wheel back.

export const START = -12                             // where the ground begins to rise [m; negative: to the left of the paved road's middle]
const WHOLE = -54                                    // from here on the hills have their whole height
export const GRASS = 0.02, ROUGH = 0.035             // the grass's extra rolling resistance, as a part of the weight: on the level strip, and on the hills

// Waves as in desert.js. long: from crest to crest [m]; high: the crest above the middle [m]; way: the direction, from straight ahead to the right [rad]; at: shifts it [rad]
const wave = w => ({ ...w, x: 2 * Math.PI / w.long * Math.cos(w.way), z: 2 * Math.PI / w.long * Math.sin(w.way) })
export const HILLS = [{ long: 96, high: 2.6, way: 0.35, at: 1 }, { long: 61, high: 1.4, way: -0.8, at: 4 }, { long: 41, high: 0.6, way: 1.3, at: 2 }].map(wave)
export const MOGULS = { along: 4, across: 3.6, high: 0.12 }                // from one to the next in a row, from row to row but one [m], and the crest above the middle [m]
export const FIELDS = [{ long: 83, way: 1.1, at: 0.6 }, { long: 52, way: -0.4, at: 3 }].map(wave)                 // where the moguls are: where these two together are high
const MIDDLE = HILLS.reduce((sum, w) => sum + w.high, MOGULS.high)                   // the hills' middle height, so that no valley is lower than the road

const smooth = t => t <= 0 ? [0, 0] : t >= 1 ? [1, 0] : [t * t * (3 - 2 * t), 6 * t * (1 - t)]

// How much of the hills there is at z, from 0 on the strip to 1, and how fast that changes
const rising = z => { const [part, grows] = smooth((START - z) / (START - WHOLE)); return [part, -grows / (START - WHOLE)] }

// How much of the moguls there is at x, z, from 0 to 1, and how fast that changes ahead and to the right
export function field(x, z) {
  let sum = 0, ahead = 0, right = 0
  for (const w of FIELDS) { const a = w.x * x + w.z * z + w.at, c = Math.cos(a); sum += Math.sin(a); ahead += c * w.x; right += c * w.z }
  const [part, grows] = smooth(0.5 + 1.5 * sum)
  return [part, 1.5 * grows * ahead, 1.5 * grows * right]
}

// The ground there: its height [m] and its slopes ahead and to the right. bare: without the moguls
export function hills(x, z, bare = false) {
  const [part, grows] = rising(z); if (!part) return [0, 0, 0]
  let high = MIDDLE, ahead = 0, right = 0
  for (const w of HILLS) { const a = w.x * x + w.z * z + w.at, slope = w.high * Math.cos(a); high += w.high * Math.sin(a); ahead += slope * w.x; right += slope * w.z }
  if (!bare) {
    const [much, more, across] = field(x, z)
    if (much) {
      const k = 2 * Math.PI / MOGULS.along, q = 2 * Math.PI / MOGULS.across, bump = MOGULS.high * Math.cos(k * x) * Math.cos(q * z)
      high += much * bump
      ahead += more * bump - much * MOGULS.high * k * Math.sin(k * x) * Math.cos(q * z); right += across * bump - much * MOGULS.high * q * Math.cos(k * x) * Math.sin(q * z)
    }
  }
  return [high * part, ahead * part, right * part + high * grows]
}

// How much more the grass holds a wheel back at z
export const held = z => GRASS + (ROUGH - GRASS) * rising(z)[0]
