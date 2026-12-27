// The desert to the right of the dirt road, in numbers only: dirt.js rides it, web/land.js draws the very same heights.
// It starts where the dirt road ends and goes on for ever to the right, ahead and behind. The first half metre is level; then the ground takes on
// its shape little by little, so that there is no edge to ride over. The shape is a handful of waves that cross each other: two
// long ones are low dunes, three short ones make it uneven. All of it is made up, and so is how much the sand holds a wheel back.

export const EDGE = 10                               // where the dirt road ends and the sand begins [m to the right of the paved road's middle]
export const LEVEL = 10.5                            // level until here (the dirt road's signs stand on this strip)
const WHOLE = 18                                     // from here on the dunes have their whole height
export const SOFT = 0.04                             // the sand's extra rolling resistance, as a part of the weight; the road's own is 0.01

// long: from crest to crest [m]; high: the crest above the middle [m]; way: the direction it runs in, from straight ahead to the right [rad]; at: shifts it [rad]
export const WAVES = [
  { long: 38, high: 0.24, way: 0.5, at: 0.4 }, { long: 23, high: 0.1, way: -0.9, at: 2.1 },
  { long: 7.5, high: 0.055, way: 1.2, at: 1.3 }, { long: 4.3, high: 0.04, way: 0.35, at: 0 }, { long: 3.1, high: 0.024, way: -0.6, at: 4.4 },
].map(w => ({ ...w, x: 2 * Math.PI / w.long * Math.cos(w.way), z: 2 * Math.PI / w.long * Math.sin(w.way) }))

// How much of the height there is at z, from 0 on the level strip to 1, and how fast that changes
function rising(z) {
  const t = Math.max(0, Math.min(1, (z - LEVEL) / (WHOLE - LEVEL)))
  return [t * t * (3 - 2 * t), 6 * t * (1 - t) / (WHOLE - LEVEL)]
}

// The ground there: its height [m] and its slopes ahead and to the right. waves: the first so many of them only, 2 for the dunes without the rest
export function desert(x, z, waves = WAVES.length) {
  const [part, grows] = rising(z)
  let high = 0, ahead = 0, right = 0
  if (part) for (let k = 0; k < waves; k++) {
    const w = WAVES[k], a = w.x * x + w.z * z + w.at, slope = w.high * Math.cos(a)
    high += w.high * Math.sin(a); ahead += slope * w.x; right += slope * w.z
  }
  return [high * part, ahead * part, right * part + high * grows]
}

// Patches of soft sand, strewn over the desert in a fixed pattern: at most one in each square of CELL metres, the same again every
// CELLS squares. PATCHES has four bytes for each square, which the picture reads as they are (web/scene.js): the patch's middle within
// the square, ahead and to the right (255: CELL), its radius (255: WIDEST) and how deep it is (255: 1; 0: no patch)
export const CELL = 16, CELLS = 64, WIDEST = 4
export const FIRM = 20                               // no patch nearer to the roads than this [m to the right]
export const RIM = 0.7                               // from a patch's edge inwards the sand gets softer over this far [m]
const SINKS = 0.08                                   // how far a wheel sinks into the deepest sand [m]
const SOME = 0.55                                    // the part of the squares that has a patch
export const PATCHES = new Uint8Array(CELLS * CELLS * 4)
for (let k = 0, seed = 16; k < CELLS * CELLS; k++) {
  const dice = () => { seed = Math.imul(seed ^ seed >>> 15, 1 | seed) + 0x6D2B79F5 | 0; let t = Math.imul(seed ^ seed >>> 14, 1540483477); return ((t ^ t >>> 13) >>> 0) / 2 ** 32 }
  const has = dice() < SOME, radius = 1.2 + 1.2 * dice(), place = () => (radius + (CELL - 2 * radius) * dice()) / CELL * 255, x = place(), z = place(), deep = 0.45 + 0.55 * dice()
  if (has) PATCHES.set([x, z, radius / WIDEST * 255, deep * 255].map(Math.round), 4 * k)
}

// The patch in the square that x, z is in: { x, z: its middle, radius [m], deep: 0 to 1 }, or null
export function patch(x, z) {
  if (z < FIRM) return null
  const i = Math.floor(x / CELL), j = Math.floor((z - FIRM) / CELL), at = 4 * ((j % CELLS) * CELLS + (i % CELLS + CELLS) % CELLS), deep = PATCHES[at + 3] / 255
  return deep ? { x: (i + PATCHES[at] / 255) * CELL, z: FIRM + (j + PATCHES[at + 1] / 255) * CELL, radius: PATCHES[at + 2] / 255 * WIDEST, deep } : null
}

// How soft the sand is at x, z, from 0, firm, to 1; and how fast that changes ahead and to the right
export function bog(x, z) {
  const p = patch(x, z); if (!p) return [0, 0, 0]
  const from = Math.hypot(x - p.x, z - p.z), t = Math.min(1, (p.radius - from) / RIM); if (t <= 0) return [0, 0, 0]
  const grows = t < 1 ? -p.deep * 6 * t * (1 - t) / RIM / from : 0
  return [p.deep * t * t * (3 - 2 * t), grows * (x - p.x), grows * (z - p.z)]
}

// The ground a wheel rides on there: the sand, and in a patch as far down as it sinks
export function bed(x, z) {
  const [high, ahead, right] = desert(x, z), [soft, on, off] = bog(x, z)
  return soft ? [high - SINKS * soft, ahead - SINKS * on, right - SINKS * off] : [high, ahead, right]
}

// How much sand this soft holds back a wheel that ploughs through it at this speed [m/s], as a part of the weight: some always, and more the faster
// it runs into it, up to PLOUGHED. A slow wheel gets through; in front of a fast one the sand has no time to give way
const SLOWLY = 0.12, FASTER = 1.2, PLOUGHED = 4
export const ploughs = (soft, speed) => soft * (SLOWLY + FASTER * Math.min(1, (speed / PLOUGHED) ** 2))
