// What the display would show for a live-status message from the controller: the 16 x 16 dots and the light strips.
// The rules are the ones read in KingSong's display program 1.13 (docs/display/overview.md): which screen, which number,
// which light comes first. The drawing is ours: our own digits, our own padlock, our own colours for riding and standing.
// The real font, pictures, moving effects and colours are not copied here, and music mode is left out.
// A status is what engine/display.js gives: Display.status.

export const SIGNS = {
  0: '.##. #..# #..# #..# #..# #..# .##.', 1: '..#. .##. ..#. ..#. ..#. ..#. .###', 2: '.##. #..# ...# ..#. .#.. #... ####',
  3: '###. ...# ...# .##. ...# ...# ###.', 4: '#..# #..# #..# #### ...# ...# ...#', 5: '#### #... ###. ...# ...# #..# .##.',
  6: '.##. #... #... ###. #..# #..# .##.', 7: '#### ...# ...# ..#. ..#. .#.. .#..', 8: '.##. #..# #..# .##. #..# #..# .##.',
  9: '.##. #..# #..# .### ...# ...# .##.', E: '#### #... #... ###. #... #... ####', V: '#..# #..# #..# #..# #..# .##. .##.',
  A: '.##. #..# #..# #### #..# #..# #..#', '%': '#..# ...# ..#. ..#. .#.. #... #..#',
}
const PADLOCK = ['......####......', '.....#....#.....', '.....#....#.....', '.....#....#.....', '....########....', '....#......#....',
  '....#..##..#....', '....#..##..#....', '....#......#....', '....########....']

// Rows of '#' and '.' as numbers: bit 0 is the left column, as in the display's own memory
const bits = line => [...line].reduce((row, sign, column) => sign === '#' ? row | 1 << column : row, 0)

// Up to three signs in the middle of the screen, in rows 3 to 9. Returns 16 rows of 16 bits
export function text(signs) {
  const rows = new Uint16Array(16), list = [...String(signs)].slice(0, 3), left = (16 - list.length * 5 + 1) >> 1
  list.forEach((sign, k) => { (SIGNS[sign]?.split(' ') ?? []).forEach((line, y) => { rows[3 + y] |= bits(line) << left + k * 5 }) })
  return rows
}

// The picture for a status at a time [s]: 16 rows of 16 bits
export function dots(status, time = 0) {
  if (!status || status.screen === 7) return new Uint16Array(16)
  const { screen, kmh, volts, amps, error, battery, percent, page, padlock, warning, miles } = status
  if (screen === 1 || screen === 9) return text('16')                              // starting and switching off
  if (screen === 4) { const rows = new Uint16Array(16); if (padlock) PADLOCK.forEach((line, y) => { rows[3 + y] = bits(line) }); return rows }
  const full = Math.round((battery[0] + battery[1]) / 2)
  let rows
  if (screen === 0) rows = text(percent ? (full < 100 ? `${full}%` : full) : `${volts}V`)
  else if (error && kmh === 0) rows = text(`E${error % 100}`)
  else rows = text(page % 3 === 1 ? `${volts}V` : page % 3 === 2 ? `${amps}A` : miles ? Math.floor(kmh * 62 / 100) : kmh)
  // the battery bar: two rows along the bottom, 14 dots when full; a battery warning blinks it once a second
  if (!warning || time % 1 < 0.5) { const bar = (1 << Math.max(1, Math.round(full / 100 * 14))) - 1 << 1; rows[14] = bar; rows[15] = bar }
  return rows
}

const DARK = [0, 0, 0]

// The colour of the strips on each side for a status at a time [s]: { left, right }, each red, green, blue from 0 to 1.
// Which of the two turning bits is the left side is not known: the first is taken as left
export function lights(status, time = 0) {
  if (!status) return { left: DARK, right: DARK }
  const wave = 0.5 + 0.5 * Math.sin(2 * Math.PI * time), by = (colour, level) => colour.map(v => v * level)
  let base
  if (status.lightsOff) base = DARK
  else if (status.screen === 1 || status.screen === 9) base = [0.8, 0.38, 0.19]
  else if (status.alarm) base = [0.25 + 0.75 * wave, 0, 0]                          // the third alarm speed: red, fading in and out
  else if (status.kmh > 1) base = [0.1, 0.8, 1]
  else if (status.error) base = [1, 0.05, 0.05]
  else if (status.charging) base = by([0.1, 1, 0.3], 0.5 + 0.5 * wave)
  else base = by([0.25, 0.35, 1], 0.6 + 0.3 * Math.sin(time))
  // braking and turning are drawn on top, even with the lights switched off
  if (status.braking) return { left: [1, 0.1, 0], right: [1, 0.1, 0] }
  const blink = time * 1.5 % 1 < 0.5, amber = [1, 0.6, 0]
  return { left: status.turning[0] && blink ? amber : base, right: status.turning[1] && blink ? amber : base }
}
