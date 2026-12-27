// The wheel's settings and counters, read straight from the simulated chip's memory: no Bluetooth, and nothing is written here. KingSong's
// program keeps one block of 272 bytes, twice in flash and once in RAM as its working copy (docs/controller/reference.md,
// "Where the settings are kept"). While the wheel is on, the working copy says what the program works with now; while it is off, flash
// says what it kept. So a change by a real phone, or a factory reset, is seen here like any other.
//
// Where the block lies in RAM differs from version to version, so each controller file is known by its checksum: the 20 files
// from 2.37 to 2.55, each checked against the program's own answers (test/store.test.js). For any other file, nothing is read.

import { record } from './odometer.js'

// By CRC-32 of the decrypted file: the version, the block in RAM, and the headlight's mode, which is outside the block
export const PROGRAMS = {
  0x27807A98: ['2.37', 0x2000315C, 0x20000378],
  0xDF0E6EC3: ['2.38', 0x2000315C, 0x20000378],
  0xB5C0BD44: ['2.39', 0x20003160, 0x20000378],
  0x80123F79: ['2.40', 0x2000315C, 0x20000378],
  0x506E7236: ['2.41', 0x20003164, 0x20000378],
  0x51788A03: ['2.42', 0x20003178, 0x2000037C],
  0xA3418B5E: ['2.43', 0x20003178, 0x2000037C],
  0x440FFE24: ['2.44', 0x20003178, 0x2000037C],
  0x8EF3516D: ['2.45', 0x20003184, 0x20000388],
  0x54E1C11B: ['2.46', 0x20003184, 0x20000388],
  0x59ACF1D8: ['2.47', 0x20003184, 0x20000388],
  0xF396F619: ['2.48 (PB)', 0x20003184, 0x20000388],
  0x47C6B126: ['2.48 (Pdb)', 0x20003184, 0x20000388],
  0x8DDCABBA: ['2.49', 0x20003184, 0x20000388],
  0x0A436C85: ['2.50', 0x20003184, 0x20000388],
  0xC857B91C: ['2.51', 0x20003184, 0x20000388],
  0x5D3F87DB: ['2.52', 0x20003184, 0x20000388],
  0xD6068D7D: ['2.53', 0x20003184, 0x20000388],
  0x8AB7ED8F: ['2.54', 0x200031B8, 0x200003A8],
  0x292E943D: ['2.55', 0x200031BC, 0x200003AC],
}

const FLASH = 0x0803C000                             // the first of the two copies in flash
const SIZE = 0x108                                   // the block without the sum that follows it in flash
const FIRST = 0x5465, LAST = 0x20220430              // what the program writes in the first two bytes and the last four

// The counters: metres and seconds, and the top speed in thousandths of a km/h; each 4 bytes, this far before the block in all 20 versions
const COUNTERS = 0x98, TOTAL = 4, TRIP = 8, ON = 0xC, ALL = 0x14, TOP = 0x18
// What the program works with now, as KingSong's own table of named values gives the addresses in each version (analysis/controller/*/params.json):
// the speed limit (g_winespeed_lv, 0.001 km/h) with a byte before it that says a low battery lowers it; the motor drive (VectorVol,
// 30,000 = full), before the block, with the last four warning bits 8 bytes on; and the first 32 warning bits (allwarnbit), before the block.
// Read from memory because the program sends them on the Bluetooth line (F5, F6) only once a phone has connected, and the bits one at a time
const LOWERED = -0x18, LAST_BITS = 8, WARNINGS = 0x3C
const HOURS = 0x0803A000                             // how long each earlier power-on lasted, 2 bytes each, in tens of seconds

const signed = v => v << 16 >> 16
const colour = b => `#${b.map(v => v.toString(16).padStart(2, '0')).join('')}`
const text = b => String.fromCharCode(...b)

// Each setting's place in the block, counted from its start. byte(i), word(i) and bytes(i, n) read there
const PLACES = {
  pitch: b => signed(b.word(0x12)) / 10, roll: b => signed(b.word(0x14)) / 10, mode: b => b.byte(0x1E),
  alarm1: b => b.word(0x4E), alarm2: b => b.word(0x50), alarm3: b => b.word(0x52), limit: b => b.word(0x54),
  bluetoothMusic: b => b.word(0x56), voice: b => b.word(0x5C), language: b => b.word(0x74), ring: b => b.word(0x76), pattern: b => b.word(0x78),
  brightness: b => b.byte(0x7B), colours: b => [0x80, 0x84, 0x88, 0x8C].map(i => colour(b.bytes(i, 3))),
  idle: b => b.word(0xA0) / 60, lift: b => b.word(0xA2), music: b => b.word(0xA4), musicPattern: b => b.word(0xAC), miles: b => b.byte(0xAF),
  idleStyle: b => b.byte(0xC0), rideStyle: b => b.byte(0xC3),
  // not controls of the panel, but it needs them: the speed password goes along with every alarm; with a connection
  // password the program takes no commands until a phone has logged in; and the lock is worth knowing of
  speedPassword: b => text(b.bytes(0xA6, 6)), lock: b => b.word(0x90), password: b => b.bytes(0x92, 4).every(v => v >= 0x30 && v <= 0x39),
}

// These came with 2.54. The versions before it hold 0 there and take no command for them
const NEWER = { strength: b => b.word(0x46), assist: b => b.word(0x48), load: b => b.word(0x4A) }

// The names of the settings that a version holds in RAM: those of the block, and the headlight's mode and flashing
export const held = version => [...Object.keys(PLACES), ...version >= '2.54' ? Object.keys(NEWER) : [], 'headlight', 'flash']

// The checksum of a file, as in zip files (CRC-32)
export function crc32(bytes) {
  let c = ~0
  for (const byte of bytes) { c ^= byte; for (let k = 0; k < 8; k++) c = c & 1 ? c >>> 1 ^ 0xEDB88320 : c >>> 1 }
  return ~c >>> 0
}

// The highest alarm or tilt-back speed that this version's program takes from a phone [km/h]: `below` until the odometer is past
// `over` metres, from then on `above`, which hangs on the sixth character of the serial number (08019c38 and 0800dfcc in 2.55)
export function speeds(version, serial) {
  const [below, over] = version >= '2.54' ? [50, 5000] : version >= '2.52' ? [40, 5000] : version >= '2.46' ? [40, 2000] : [33, 2000]
  return { below, over, above: '34'.includes(serial[5]) ? 60 : 50 }
}

export class Store {
  #block; #light

  // program: the bytes of the controller file
  constructor(program) { [this.version = null, this.#block, this.#light] = PROGRAMS[crc32(program)] ?? [] }

  // Whether this program's block is known
  get known() { return this.version !== null }

  // The settings the wheel has now, as { id: value }, without those this version does not have; null if they are not known: another program, or one that has not loaded
  // them yet after power-on. board: the simulated board, which is only looked at
  read(board) {
    if (!this.known) return null
    const { core } = board.machine, on = board.powered, start = on ? this.#block : FLASH
    if (core.read16(start) !== FIRST || core.read32(start + SIZE - 4) >>> 0 !== LAST) return null
    const b = { byte: i => core.read8(start + i), word: i => core.read16(start + i), bytes: (i, n) => Array.from({ length: n }, (_, k) => core.read8(start + i + k)) }
    const all = Object.fromEntries(Object.entries({ ...PLACES, ...this.version >= '2.54' && NEWER }).map(([id, at]) => [id, at(b)]))
    // these two do not outlast a power-off, so they are known only while the wheel is on
    if (on) { all.headlight = core.read8(this.#light); all.flash = b.byte(0x7A) & 0xF }
    return all
  }

  // What the program works with now (dials.js puts it into words): the speed limit in force in km/h, null if tilt-back is turned off; the one
  // that is set; whether a low battery lowers it (low); the highest this version uses (top); the motor drive and the drive from which the pedals
  // tilt back, in % of full; and the numbers of the warnings that are on. null while the wheel is off, or if the settings are not known
  dials(board) {
    if (!this.known || !board.powered) return null
    const { core } = board.machine, block = this.#block, { version } = this, own = version >= '2.54'
    if (core.read16(block) !== FIRST || core.read32(block + SIZE - 4) >>> 0 !== LAST) return null
    const at = own ? 0x200001F4 : 0x200001EC, drive = block - (version < '2.39' ? 0xCC : 0xD0), now = core.read32(at) / 1000, top = own ? 75 : version >= '2.46' ? 55 : 50
    const bits = [core.read32(block - WARNINGS), core.read8(drive + LAST_BITS) & 0xF], warnings = []
    for (let n = 0; n < 36; n++) if (bits[n >> 5] >>> (n & 31) & 1) warnings.push(n + 1)
    return { version, limit: own && now > top ? null : Math.min(now, top), set: core.read16(block + 0x54), low: core.read8(at + LOWERED) === 1, top,
      drive: Math.min(100, core.read32(drive) / 300), tilts: own ? core.read16(block + 0x4A) : 86, warnings }
  }

  // The wheel's counters: odometer and trip in metres, seconds switched on this time (on) and ever (all), top speed this time in km/h,
  // and the speeds it takes (caps). While it is off only what flash holds: the odometer and `all`. null as read()
  counters(board) {
    if (!this.read(board)) return null
    const { core } = board.machine, on = board.powered, settings = on ? this.#block : FLASH, start = this.#block - COUNTERS
    const caps = speeds(this.version, text(Array.from({ length: 17 }, (_, i) => core.read8(settings + 0x62 + i))))
    if (on) return { odometer: core.read32(start + TOTAL) >>> 0, trip: core.read32(start + TRIP) >>> 0, on: core.read32(start + ON) >>> 0, all: core.read32(start + ALL) >>> 0, top: core.read32(start + TOP) / 1000, caps }
    const saved = record(core); let all = core.read16(FLASH + 0x5E) + core.read16(FLASH + 0x60) * 65536
    for (let k = 0; k < 0x400 && core.read16(HOURS + 2 * k) !== 0xFFFF; k++) all += core.read16(HOURS + 2 * k) * 10
    return { odometer: saved ? new DataView(new Uint8Array(saved).buffer).getUint32(4, true) : 0, all, caps }
  }
}
