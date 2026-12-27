// The settings KingSong's app offers, as commands on the wheel's Bluetooth line and as the wheel's answers. Pure data and
// functions: the panel in app.js draws them and the worker passes the bytes on. The program in the simulated controller
// decides what a setting does and whether it takes it; the page only shows what the program says.
//
// The bytes are those of KingSong's app 1.3.9 (ConstantBle, BleDataParse). Settings with `newer` are not in that app: controller
// 2.55 handles them (08010350) and app 1.4.173 sends their command numbers, but its screens were not matched to them one by one.
// Left out: the lock and the passwords, the serial number, the ageing test, and starting an update.

// A command: AA 55, 14 data bytes, the number, 14 5A 5A
const command = (number, ...data) => [0xAA, 0x55, ...data, ...new Array(14 - data.length).fill(0), number, 0x14, 0x5A, 0x5A]
// The app sends 14 before the two 5A here as well, but the wheel answers this question only when that byte is 0: 08010350, case 6D
const unsealed = number => command(number).with(17, 0)
const word = v => [v & 0xFF, v >> 8 & 0xFF]
const at = (m, i) => m[i] | m[i + 1] << 8                       // two bytes, low byte first
const signed = v => v << 16 >> 16

export const GROUPS = ['Ride', 'Speed', 'Lights', 'Display and sound', 'Power', 'Wheel']

const ANGLE = 0x8A, ALARMS = ['alarm1', 'alarm2', 'alarm3', 'limit']
// The alarm command always carries all four speeds and the speed password, so it waits until the wheel has told them
const alarm = id => (value, known) => {
  const speeds = ALARMS.map(name => name === id ? value : known[name])
  if (speeds.includes(undefined) || !known.speedPassword) return []
  return [command(0x85, ...speeds.flatMap(word), ...[...known.speedPassword].map(c => c.charCodeAt(0)))]
}
// The headlight's mode and the voice go in one command
const lightAndVoice = (light, voice) => light === undefined || voice === undefined ? [] : [command(0x73, light, voice)]
const onOff = [[1, 'On'], [0, 'Off']]
const numbered = (from, to) => Array.from({ length: to - from + 1 }, (_, k) => [from + k, String(from + k)])
const STORED = 'Controller 2.55 keeps this value but does nothing else with it.'

// Each: id, group, name, kind with its choices or range, read: the command that asks for it, write(value, known): the
// commands that set it, given everything known so far. standing: the program takes it only (almost) standing still
export const SETTINGS = [
  { id: 'pitch', group: 'Ride', name: 'Pedal angle, front to back', kind: 'range', min: -10, max: 10, step: 0.1, unit: '°', standing: true,
    read: command(ANGLE, 0), write: v => [command(ANGLE, 1, 0, ...word(Math.round(v * 10)))] },
  { id: 'roll', group: 'Ride', name: 'Side angle where the motor stops', kind: 'range', min: 40, max: 70, step: 1, unit: '°', standing: true,
    read: command(ANGLE, 2), write: v => [command(ANGLE, 3, 0, ...word(Math.round(v * 10)))] },
  { id: 'mode', group: 'Ride', name: 'Ride mode', kind: 'choice', choices: [[0, 'Hard'], [1, 'Comfortable'], [2, 'Soft']], standing: true,
    write: v => [command(0x87, v, 0xE0)] },
  { id: 'strength', group: 'Ride', name: 'Pedal strength', kind: 'range', min: 0, max: 100, step: 1, unit: ' %', standing: true, newer: true,
    note: 'The program works with at least 20 %.', read: command(0x87, 0x9C), write: v => [command(0x87, 0x9C, 1, ...word(v))] },
  { id: 'assist', group: 'Ride', name: 'Acceleration assist', kind: 'range', min: 0, max: 100, step: 1, unit: ' %', standing: true, newer: true,
    read: command(0x87, 0x65), write: v => [command(0x87, 0x65, 1, ...word(v))] },

  ...[['alarm1', 'First alarm'], ['alarm2', 'Second alarm'], ['alarm3', 'Third alarm'], ['limit', 'Tilt-back']].map(([id, name]) => ({
    id, group: 'Speed', name, kind: 'range', min: 1, max: 60, step: 1, unit: ' km/h', standing: true, read: command(0x98), write: alarm(id) })),
  { id: 'load', group: 'Speed', name: 'Tilt-back by motor load', kind: 'range', min: 30, max: 90, step: 1, unit: ' %', standing: true, newer: true,
    read: command(ANGLE, 0x0C), write: v => [command(ANGLE, 0x0D, 0, ...word(v))] },

  { id: 'headlight', group: 'Lights', name: 'Headlight', kind: 'choice', choices: [[0x12, 'On'], [0x13, 'Off'], [0x14, 'Automatic']],
    write: (v, known) => lightAndVoice(v, known.voice) },
  { id: 'flash', group: 'Lights', name: 'Headlight flashes', kind: 'choice', choices: onOff, read: command(0x54), write: v => [command(0x53, v)] },
  { id: 'brightness', group: 'Lights', name: 'Headlight brightness', kind: 'range', min: 0, max: 100, step: 1, unit: ' %', newer: true,
    note: 'At 0 % the light still has a third of its brightness.',
    read: command(0x54, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xF2), write: v => [command(0x54, 0, 0, v, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0xF2)] },
  { id: 'ring', group: 'Lights', name: 'Side lights', kind: 'choice', choices: [[0, 'On'], [1, 'Off']], read: unsealed(0x6D), write: v => [command(0x6C, v)] },
  { id: 'colours', group: 'Lights', name: 'Side-light colours', kind: 'colours', count: 4, read: command(0x5B),
    write: v => [command(0x59, ...v.flatMap(c => [1, 3, 5].map(i => parseInt(c.slice(i, i + 2), 16))))] },
  { id: 'idleStyle', group: 'Lights', name: 'Style at a standstill', kind: 'choice', choices: numbered(0, 9), newer: true, read: command(0x51, 0, 3), write: v => [command(0x50, 0, 3, v)] },
  { id: 'rideStyle', group: 'Lights', name: 'Style while riding', kind: 'choice', choices: numbered(0, 9), newer: true, read: command(0x51, 0, 6), write: v => [command(0x50, 0, 6, v)] },
  { id: 'pattern', group: 'Lights', name: 'Light mode', kind: 'choice', choices: [[0, 'Annular 1'], [1, 'Annular 2'], [2, 'Annular 3'], [3, 'Annular 4']], note: STORED,
    read: command(0x51), write: v => [command(0x50, v)] },
  { id: 'music', group: 'Lights', name: 'Music spectrum', kind: 'choice', choices: onOff, read: command(0x80), write: v => [command(0x7D, v)] },
  { id: 'musicPattern', group: 'Lights', name: 'Spectrum mode', kind: 'choice', choices: [[0, 'Automatic'], [1, 'Beating'], [2, 'Flashing'], [3, 'Alternate']], note: STORED,
    read: command(0x96), write: v => [command(0x97, v)] },

  { id: 'voice', group: 'Display and sound', name: 'Voice messages', kind: 'choice', choices: [[0, 'Voice'], [1, 'Beeps']],
    write: (v, known) => lightAndVoice(known.headlight, v) },
  { id: 'language', group: 'Display and sound', name: 'Voice language', kind: 'choice', choices: [[0, 'English'], [1, 'Chinese']], read: command(0x6A), write: v => [command(0x69, v)] },
  { id: 'bluetoothMusic', group: 'Display and sound', name: 'Bluetooth music', kind: 'choice', choices: onOff, read: command(0x57), write: v => [command(0x56, v)] },
  { id: 'miles', group: 'Display and sound', name: 'Speed on the display', kind: 'choice', choices: [[0, 'km/h'], [1, 'mph']], standing: true, newer: true,
    read: command(ANGLE, 0x0A), write: v => [command(ANGLE, 0x0B, 0, ...word(v))] },

  { id: 'idle', group: 'Power', name: 'Switch off when idle', kind: 'range', min: 0, max: 240, step: 1, unit: ' min', note: '0 means never.',
    read: command(0x3F), write: v => [command(0x3F, 1, 0, ...word(Math.round(v * 60)))] },
  { id: 'lift', group: 'Power', name: 'Lift switch', kind: 'choice', choices: onOff, read: command(0x81), write: v => [command(0x7E, v)] },
]

// Buttons: one command each, with nothing to read back. again: afterwards every setting is asked for once more
export const ACTIONS = [
  { id: 'beep', group: 'Display and sound', name: 'Beep', bytes: command(0x88) },
  { id: 'louder', group: 'Display and sound', name: 'Volume +', bytes: command(0x95, 0xFF) },
  { id: 'quieter', group: 'Display and sound', name: 'Volume −', bytes: command(0x95, 0, 0xFF) },
  { id: 'next', group: 'Display and sound', name: 'Next track', bytes: command(0x95, 0, 0, 0xFF) },
  { id: 'previous', group: 'Display and sound', name: 'Previous track', bytes: command(0x95, 0, 0, 0, 0xFF) },
  { id: 'off', group: 'Power', name: 'Switch off', bytes: command(0x40) },
  { id: 'calibrate', group: 'Wheel', name: 'Level calibration', bytes: command(0x89),
    says: 'If the wheel stands still, the program restarts and switches off. At the next press of the power button it calibrates, for about nine seconds, and switches itself off again; press once more to ride.' },
  { id: 'factory', group: 'Wheel', name: 'Factory settings', bytes: command(0x66), again: true },
]

export const setting = id => SETTINGS.find(s => s.id === id)
export const action = id => ACTIONS.find(a => a.id === id)

// What the app does first: 9B, after which the wheel sends its status over and over, then a question for every setting. The
// ride mode, the headlight and the voice have no question of their own: they come with the status messages A9 and B9
export function opening() {
  const all = [command(0x9B), command(0x99), ...SETTINGS.map(s => s.read).filter(Boolean)]
  return [...new Map(all.map(bytes => [bytes.join(), bytes])).values()]
}

// The angle command's questions and answers by sub-command: an even number asks, the odd one after it sets, both answer
const ANGLES = { 0: m => ({ pitch: signed(at(m, 4)) / 10 }), 2: m => ({ roll: signed(at(m, 4)) / 10 }), 0x0A: m => ({ miles: at(m, 4) }), 0x0C: m => ({ load: at(m, 4) }) }
const colour = (m, i) => `#${m.slice(i, i + 3).map(b => b.toString(16).padStart(2, '0')).join('')}`
const speeds = m => Object.fromEntries(ALARMS.map((id, k) => [id, at(m, 4 + 2 * k)]))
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

// Whether two values of a setting are the same
export const same = (a, b) => String(a) === String(b)
