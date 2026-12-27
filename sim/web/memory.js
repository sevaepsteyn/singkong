// What lies in the memory of an emulated chip, for the Flash and RAM cards of the Architecture panel: its flash page by page and its RAM.
// It only looks. The worker reads it while such a card is open; memoryview.js draws it.
//
// The places in flash are those of docs/controller/reference.md ("Where the settings are kept", "The odometer", "Chip") and
// docs/display/reference.md ("Layout"). How the program divides RAM is read from the program file itself: the linker's
// table in it says which bytes are given starting values and which are cleared, and the stack is the end of the cleared part.
import { crc32, PROGRAMS } from './store.js'
import { crc16 } from './odometer.js'

export const START = 0x08000000, PAGE = 0x800, FLASH = 0x40000       // flash's address, a page's bytes, and as much of it as the programs use the addresses of: 256 KB
export const RAM = 0x20000000, CELL = 0x100          // RAM's address, and the bytes of one square in its map
export const BASES = { controller: 0x08008000, display: 0x08004000 }  // where each program lies
const BLOCK = 0x110, SPOT = 0x98                     // the settings block's bytes; the counters start this far before it, in all 20 versions
const RECORD = 20
const MARK = 0x55AAAA55                              // written before an update: the bootloader is likely to look for it

export const hex = address => address.toString(16).toUpperCase().padStart(8, '0')

// How a program uses RAM, from its file: { values: bytes with starting values, cleared: bytes set to 0 at the start, top: where RAM in use ends and
// the main stack starts, start: the first instruction }. values and cleared are null if the linker's table is not found
export function layout(image, base) {
  const v = new DataView(image.buffer, image.byteOffset, image.length), word = at => v.getUint32(at, true)
  const found = { values: null, cleared: null, top: word(0), start: (word(4) & ~1) >>> 0 }
  // from, to, size, routine; twice: the packed values, then the zeros (as in tools/ram_values.py)
  for (let at = image.length - 32 & ~3; at >= 0; at -= 4) {
    if (word(at) !== base + at + 32 || word(at + 4) !== RAM || word(at + 20) !== RAM + word(at + 8) || word(at + 12) >= base + 0x1000) continue
    Object.assign(found, { values: word(at + 8), cleared: word(at + 24) }); break
  }
  return found
}

// The parts of a chip's flash in order, without a gap: { id, name, first, size, what }. length: the program file's bytes
export function regions(kind, length) {
  const base = BASES[kind], after = base + Math.ceil(length / PAGE) * PAGE
  const list = [
    ['boot', 'Bootloader', START, `KingSong does not publish it, and it was not seen: empty here, and the program is started without it.`],
    ['program', kind === 'controller' ? 'Controller firmware' : 'Display firmware', base, `The file, ${length.toLocaleString('en-US')} bytes.`],
    ['free', 'Free', after, 'Nothing that the program is known to use.'],
  ]
  if (kind === 'controller') list.push(
    ['hours', 'Time switched on', 0x0803A000, 'One number of 2 bytes for each time the wheel was on, in tens of seconds. While the wheel is off, the Wheel settings panel adds them to its time in all.'],
    ['hours2', 'Cleared once', 0x0803A800, 'A new wheel clears this page at the end of its first power-on. What it is for is not known.'],
    ['values', 'Saved values', 0x0803B000, "Two pages that take turns. Nine numbers, written at the end of a new wheel's first power-on: likely what it measured of its motion sensor."],
    ['settings', 'Settings', 0x0803C000, `The wheel's settings, ${BLOCK} bytes: speeds, colours, serial number, lock and password. The program saves a change here, but the headlight's mode and flashing are not kept. The Wheel settings panel reads this copy while the wheel is off.`],
    ['settings2', 'Settings, second copy', 0x0803C800, 'The same once more, in case the first is damaged.'],
    ['mark', 'Update mark', 0x0803D000, 'A mark is written here when a phone starts an update. The bootloader is likely to look for it.'],
    ['free2', 'Free', 0x0803D800, 'Nothing that the program is known to use.'],
    ['odometer', 'Odometer', 0x0803E000, 'Two pages that take turns. Distance and energy, added at a stop after 14.4 m or more. While the wheel is off, the Wheel settings panel reads it here. An odometer set there is written here by the page, as the program has no command for it.'],
    ['odometer2', 'Odometer, second copy', 0x0803F000, 'The same once more.'])
  else list.push(
    ['colours', 'Light colours', 0x0803C000, 'Used by versions 1.11 and 1.12 only, for the colours of the lights.'],
    ['mark', 'Update mark', 0x0803D000, 'A mark is written here when an update starts. The bootloader is likely to look for it.'],
    ['free2', 'Free', 0x0803D800, 'Nothing that the program is known to use.'])
  return list.map(([id, name, first, what], k) => ({ id, name, first, size: (list[k + 1]?.[2] ?? START + FLASH) - first, what }))
}

// What is in a part of flash now, in words, or '' for nothing to add
export function holds(id, first, core) {
  const word = at => core.read32(at) >>> 0, half = at => core.read16(at), blank = (at, n) => { for (let k = 0; k < n; k += 4) if (word(at + k) !== 0xFFFFFFFF) return false; return true }
  if (id === 'boot') return blank(first, PAGE) ? 'Empty' : 'Holds something'
  if (id === 'mark') return word(first) === MARK ? 'The mark is there' : blank(first, PAGE) ? 'Empty: no update was started' : 'Holds something else'
  if (id === 'hours') { let n = 0; while (n < PAGE / 2 && half(first + 2 * n) !== 0xFFFF) n++; return n ? `${n} number${n > 1 ? 's' : ''}` : 'Empty' }
  if (/^settings/.test(id)) {
    if (half(first) !== 0x5465 || word(first + 0x104) !== 0x20220430) return 'No settings yet'
    const other = id === 'settings' ? first + PAGE : first - PAGE
    for (let k = 0; k < BLOCK; k += 4) if (word(first + k) !== word(other + k)) return 'The two copies differ'
    return 'The two copies are the same'
  }
  if (/^(odometer|values)/.test(id)) {
    const page = [first, first + PAGE].find(at => half(at) === 0) ?? [first, first + PAGE].find(at => half(at) === 0xEEEE)
    if (page === undefined) return 'Empty'
    const which = page === first ? 'first' : 'second'
    if (id === 'values') { let n = 0; for (let at = page + 4; at < page + PAGE && word(at) !== 0xFFFFFFFF; at += 4) n++; return `${n} number${n === 1 ? '' : 's'} in the ${which} page` }
    let n = 0, last = null
    for (let at = page + 4; at + RECORD <= page + PAGE && half(at) !== 0xFFFF; at += RECORD) { n++; last = at }
    if (last === null) return `No record yet, ${which} page in use`
    const bytes = Array.from({ length: RECORD }, (_, k) => core.read8(last + k)), good = crc16(bytes.slice(0, 16)) === half(last + 16)
    return `${n} record${n > 1 ? 's' : ''} in the ${which} page, the last ${good ? `${(word(last + 4) / 1000).toFixed(2)} km` : 'damaged'}`
  }
  return ''
}

// How deep the main stack has been: bytes from its top to the deepest place that is no longer 0. All of it is 0 at the start, so
// this is the least it can have been. gap: so many bytes of 0 are taken as never used
export function depth(core, top, gap = 256) {
  let deepest = top
  for (let at = top - 4; at >= RAM && deepest - at <= gap; at -= 4) if (core.read32(at)) deepest = at
  return top - deepest
}

// The watch over one chip's memory. Its counts go on over a power-off, as long as the ride lasts
class Watch {
  constructor(kind, image) {
    this.kind = kind; this.length = image.length; this.map = regions(kind, image.length); this.layout = layout(image, BASES[kind])
    const [version, block, light] = kind === 'controller' ? PROGRAMS[crc32(image)] ?? [] : []
    Object.assign(this, { version: version ?? null, block: block ?? null, light: light ?? null })       // where the settings and the headlight's mode are in RAM, for a program that is known
    const pages = FLASH / PAGE
    this.writes = new Array(pages).fill(0); this.erases = new Array(pages).fill(0); this.last = new Array(pages).fill(null); this.used = new Array(pages).fill(0); this.byPage = new Array(pages).fill(false)
  }

  // Look at this machine from now on. The flash controller does its finished work through its `memory`: that is where it is counted
  attach(machine, now) {
    this.machine = machine; this.core = machine.core; this.stale = new Set(this.used.keys()); this.before = null
    const { flash } = machine.parts, { memory } = flash
    flash.memory = { read16: address => memory.read16(address), load: (address, bytes) => {
      memory.load(address, bytes)
      const page = Math.floor((address - START) / PAGE)
      if (!(page in this.used)) return
      if (bytes.length === flash.page) this.erases[page]++; else this.writes[page]++
      this.last[page] = now(); this.byPage[page] = false; this.stale.add(page)
    } }
  }

  // The simulator's page itself put something there, past the program
  put(first, size, time) { for (let page = (first - START) / PAGE; page < (first - START + size) / PAGE; page++) { this.last[page] = time; this.byPage[page] = true; this.stale.add(page) } }

  // Everything a card shows, as plain data
  look(time) {
    const { core, layout: { values, cleared, top, start }, block } = this
    for (const page of this.stale) { let n = 0; const from = page * PAGE; for (let k = 0; k < PAGE; k++) if (core.flash.getUint8(from + k) !== 0xFF) n++; this.used[page] = n }
    this.stale.clear()
    const cells = [], now = [], sum = at => { let s = 0, any = 0; for (let k = 0; k < CELL; k += 4) { const w = core.read32(at + k); s = Math.imul(s, 31) + w | 0; any |= w } return [s, any !== 0] }
    for (let at = RAM, k = 0; at < top; at += CELL, k++) { const [s, any] = sum(at); now.push(s); cells.push(this.before && this.before[k] !== s ? 2 : any ? 1 : 0) }
    this.before = now
    // four counters whose places are known in every version, read as they are (docs/controller/reference.md, "The odometer")
    const at = block - SPOT, named = block && core.read16(block) === 0x5465 ? [['Odometer', at + 4, 'm'], ['Trip', at + 8, 'm'], ['Switched on for', at + 0xC, 's'], ['Switched on in all', at + 0x14, 's']].map(([name, address, unit]) => [name, address, `${(core.read32(address) >>> 0).toLocaleString('en-US')} ${unit}`]) : []
    return { kind: this.kind, time, power: this.machine.off ? 'off' : core.steps ? 'on' : 'never', length: this.length, map: this.map.map(part => ({ ...part, now: holds(part.id, part.first, core) })),
      used: [...this.used], writes: [...this.writes], erases: [...this.erases], last: [...this.last], byPage: [...this.byPage],
      ram: { values, cleared, top, start, cells: cells.join(''), stack: depth(core, top), version: this.version, block, light: this.light, named } }
  }
}

export class Memories {
  #chips = {}

  // The ride's programs: the controller's file, and the display's if that runs
  constructor(controller, display = null) {
    this.#chips.controller = new Watch('controller', controller)
    if (display) this.#chips.display = new Watch('display', display)
  }

  // The chips after a power-on. now(): the ride's time [s]
  attach(machines, now) { for (const [kind, machine] of Object.entries(machines)) if (machine) this.#chips[kind]?.attach(machine, now) }

  // The page set the odometer in flash (odometer.js, wind)
  wound(time) { this.#chips.controller.put(0x0803E000, 0x2000, time) }

  look(time) { return Object.values(this.#chips).filter(chip => chip.core).map(chip => chip.look(time)) }
}
