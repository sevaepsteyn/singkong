// The sky and the light for a time of day: where the sun is, and the colours the view paints with. Our own simple picture
// of a day: the sun rises at 6, is straight overhead at 12 and sets at 18, everywhere and all year.

const DAY = { sunLight: [1, 0.95, 0.85], haze: [0.75, 0.85, 0.95], mid: [0.45, 0.65, 0.92], zenith: [0.2, 0.42, 0.8], low: [0.35, 0.37, 0.42], high: [0.6, 0.68, 0.85], ground: 3.2, stars: 0 }
const DUSK = { sunLight: [1, 0.62, 0.42], haze: [0.86, 0.42, 0.38], mid: [0.42, 0.24, 0.46], zenith: [0.07, 0.08, 0.17], low: [0.16, 0.13, 0.22], high: [0.42, 0.44, 0.7], ground: 1, stars: 0.6 }
const NIGHT = { sunLight: [0.1, 0.12, 0.2], haze: [0.05, 0.06, 0.12], mid: [0.03, 0.04, 0.1], zenith: [0.01, 0.015, 0.05], low: [0.05, 0.05, 0.09], high: [0.12, 0.14, 0.24], ground: 0.45, stars: 1 }

const smooth = (from, to, x) => { const t = Math.max(0, Math.min(1, (x - from) / (to - from))); return t * t * (3 - 2 * t) }

// hour: 0 to 24, and it goes round. Returns sun (the direction to it; y is up), the colours of the sun's light, of the sky
// at the horizon (haze), above it (mid) and overhead (zenith), of the light from below and above (low, high), how bright
// the ground is, how many stars show (0 to 1), how much daylight there is (light, 0 to 1), and whether it is dark
export function sky(hour) {
  const h = (hour % 24 + 24) % 24, a = (h - 6) / 12 * Math.PI, up = Math.sin(a), along = Math.cos(a)
  const day = smooth(0.1, 0.45, up), night = smooth(0.05, -0.2, up), dusk = 1 - day - night
  const mix = name => DAY[name].map((v, k) => v * day + DUSK[name][k] * dusk + NIGHT[name][k] * night)
  const blend = name => DAY[name] * day + DUSK[name] * dusk + NIGHT[name] * night
  return { sun: [-0.581 * along, up, 0.814 * along].map((v, k, all) => v / Math.hypot(...all)),
    sunLight: mix('sunLight'), haze: mix('haze'), mid: mix('mid'), zenith: mix('zenith'), low: mix('low'), high: mix('high'),
    ground: blend('ground'), stars: Math.min(1, blend('stars')), light: day, dark: up < 0.05 }
}
