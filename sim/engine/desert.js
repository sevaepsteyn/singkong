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
