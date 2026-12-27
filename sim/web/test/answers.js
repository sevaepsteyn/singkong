// For the tests: the settings as a phone would learn them, asked of KingSong's program on its Bluetooth line. The page does not use
// this; it is the second opinion on store.js, which reads the same from memory. The bytes are those of KingSong's app
// 1.3.9 (ConstantBle asks, BleDataParse reads the answers). Not a test itself.
const command = (number, ...data) => [0xAA, 0x55, ...data, ...new Array(14 - data.length).fill(0), number, 0x14, 0x5A, 0x5A]
// The app sends 14 before the two 5A here as well, but the wheel answers this question only when that byte is 0: 08010350, case 6D
const unsealed = number => command(number).with(17, 0)
const at = (m, i) => m[i] | m[i + 1] << 8                       // two bytes, low byte first
const signed = v => v << 16 >> 16
const ANGLE = 0x8A, SPEEDS = ['alarm1', 'alarm2', 'alarm3', 'limit']

// The question for each setting. The ride mode, the headlight and the voice have none of their own: they come with the
// status messages A9 and B9, which the wheel sends over and over after 9B
export const QUESTIONS = {
  pitch: command(ANGLE, 0), roll: command(ANGLE, 2), strength: command(0x87, 0x9C), assist: command(0x87, 0x65), load: command(ANGLE, 0x0C),
  ...Object.fromEntries(SPEEDS.map(id => [id, command(0x98)])), speedPassword: command(0x99),
  flash: command(0x54), brightness: command(0x54, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xF2), ring: unsealed(0x6D), colours: command(0x5B),
  idleStyle: command(0x51, 0, 3), rideStyle: command(0x51, 0, 6), pattern: command(0x51), music: command(0x80), musicPattern: command(0x96),
  language: command(0x6A), bluetoothMusic: command(0x57), miles: command(ANGLE, 0x0A), idle: command(0x3F), lift: command(0x81),
}
export const STATUS = command(0x9B)

// The angle command's questions and answers by sub-command: an even number asks, the odd one after it sets, both answer
const ANGLES = { 0: m => ({ pitch: signed(at(m, 4)) / 10 }), 2: m => ({ roll: signed(at(m, 4)) / 10 }), 0x0A: m => ({ miles: at(m, 4) }), 0x0C: m => ({ load: at(m, 4) }) }
const colour = (m, i) => `#${m.slice(i, i + 3).map(b => b.toString(16).padStart(2, '0')).join('')}`
const speeds = m => Object.fromEntries(SPEEDS.map((id, k) => [id, at(m, 4 + 2 * k)]))
const ANSWERS = {
  0x3F: m => ({ idle: at(m, 4) / 60 }),
  0x4A: m => ({ music: m[2] }), 0x4C: m => ({ lift: m[2] }), 0x4D: m => ({ musicPattern: m[2] }),
  0x52: m => m[3] === 0 ? { pattern: m[2] } : m[3] === 3 ? { idleStyle: m[4] } : m[3] === 6 ? { rideStyle: m[4] } : {},
  0x54: m => m[15] === 0xF2 ? { brightness: m[4] } : {}, 0x55: m => ({ flash: m[2] }), 0x58: m => ({ bluetoothMusic: m[2] }),
  0x5C: m => ({ colours: [2, 5, 8, 11].map(i => colour(m, i)) }), 0x6B: m => ({ language: m[2] }), 0x6E: m => ({ ring: m[2] }),
  0x87: m => m[2] === 0x9C ? { strength: at(m, 4) } : m[2] === 0x65 ? { assist: at(m, 4) } : {},
  0x8A: m => ANGLES[m[2] & ~1]?.(m) ?? {},
  0xA2: m => ({ mode: m[4] }), 0xA4: speeds, 0xB5: speeds, 0xE7: m => ({ speedPassword: String.fromCharCode(...m.slice(2, 8)) }),
  0xA9: m => m[15] === 0xE0 ? { mode: m[14] } : {}, 0xB9: m => ({ headlight: m[10], voice: m[11] }),
}

// What one message from the wheel says about the settings: { id: value }, empty for any other message
export function take(message) {
  if (message.length !== 20 || message[0] !== 0xAA || message[1] !== 0x55) return {}
  return ANSWERS[message[16]]?.(message) ?? {}
}
