// The audit log of what a phone writes to the simulated wheel: what each write is, one record for each, and a summary.
// The names come from KingSong's older app (the builders in its ConstantBle), from docs/app.md and from
// docs/controller/reference.md; what is not in them is called "not known" and is treated as something that may change
// the wheel. Nothing here needs Node: the caller gives the function that appends a line.

const hex = bytes => bytes.map(b => b.toString(16).padStart(2, '0')).join(' ')
const HEX = n => n.toString(16).toUpperCase().padStart(2, '0')
const text = bytes => String.fromCharCode(...bytes.filter(c => c > 31 && c < 127))
const two = n => String(n).padStart(2, '0')
const word = (bytes, at) => bytes[at] | bytes[at + 1] << 8

// KingSong's checksum on the commands that carry one: CRC-16, polynomial 1021, over bytes 2 to 17, high byte first
export function crc(data) {
  let c = 0
  for (const x of data) { c ^= x << 8; for (let i = 0; i < 8; i++) c = (c & 0x8000 ? c << 1 ^ 0x1021 : c << 1) & 0xFFFF }
  return c
}

// Each command that ends 14 5A 5A: its name, and what it changes (nothing if it only asks). A function decides by the bytes
const set = (kind, b) => b[2] === 1 || b[2] === 3 ? kind : b[2] === 0 || b[2] === 2 ? null : 'not known'
const PLAIN = {
  0x00: ['Empty command: a keep-alive (the iPhone app writes it once a second)', null],
  0x1B: ['Display: a question passed on by the controller (BB, 02 or 03 in the first byte)', null],
  0x1D: ['Display update: a message passed on to the display', 'update'],
  0x3F: ['Idle time before power-off: read or set', b => b[2] === 1 ? 'settings' : null],
  0x40: ['Switch the wheel off', 'power-off'],
  0x41: ['Set the connection password', 'password'], 0x42: ['Clear the connection password', 'password'],
  0x44: ['Log in with the connection password', 'password'], 0x45: ['Ask whether a connection password is set', null],
  0x47: ['Unlock once', 'lock'], 0x48: ['Old mode: read (older wheels)', null], 0x4A: ['Voice on or off: read (older wheels)', null],
  0x50: ['Side light pattern: set', 'settings'], 0x51: ['Side light pattern: read', null],
  0x53: ['Headlight mode: set', 'settings'], 0x54: ['Headlight mode: read', null],
  0x56: ['Bluetooth music on or off: set', 'settings'], 0x57: ['Bluetooth music on or off: read', null],
  0x59: ['Side light colours: set', 'settings'], 0x5B: ['Side light colours: read', null],
  0x5D: ['Lock on or off', 'lock'], 0x5E: ['Read the lock (the wheel answers with a challenge)', null],
  0x60: ['Set the serial number (older command)', 'serial number'], 0x61: ['Set the serial number', 'serial number'],
  0x63: ['Read the serial number', null],
  0x65: ['Factory settings (older command)', 'reset'], 0x66: ['Factory settings', 'reset'], 0x67: ['Test mode', 'test mode'],
  0x69: ['Voice language: set', 'settings'], 0x6A: ['Voice language: read', null],
  0x6C: ['Ring light on or off: set', 'settings'], 0x6D: ['Ring light on or off: read', null],
  0x70: ['Start a controller update', 'update'], 0x73: ['Voice and light on or off', 'settings'],
  0x74: ['Battery 1: read information', null], 0x75: ['Battery 2: read information', null],
  0x76: ['Battery 1: clear faults', 'battery'], 0x77: ['Battery 2: clear faults', 'battery'],
  0x78: ['Battery 1: switch off', 'battery'], 0x79: ['Battery 2: switch off', 'battery'],
  0x7A: ['Battery update (in 2.55; the older app used the number to clear battery 1\'s cycle count)', 'update'], 0x7B: ['Battery 2: clear the cycle count (older app; 2.55 ignores it)', 'battery'],
  0x7C: ['Ageing test mode', 'test mode'], 0x7D: ['Music light on or off: set', 'settings'],
  0x7E: ['Lift switch on or off: set', 'settings'], 0x7F: ['Lift switch calibration', 'calibration'],
  0x80: ['Music light on or off: read', null], 0x81: ['Lift switch on or off: read', null],
  0x82: ['Ride mode settings: set', 'settings'], 0x83: ['Ride mode settings: set', 'settings'], 0x84: ['Ride mode settings: set', 'settings'],
  0x85: ['Speed alarms and tilt-back speed: set', 'settings'], 0x87: ['Ride mode: set', 'settings'],
  0x88: ['Beep', 'sound'], 0x89: ['Level calibration', 'calibration'],
  0x8A: ['Balance angles and other settings, by number: read or set', b => set('settings', b)],
  0x8B: ['Scooter settings: read or set', 'not known'],
  0x92: ['Ride mode settings: read', null], 0x93: ['Ride mode settings: read', null], 0x94: ['Ride mode settings: read', null],
  0x95: ['Volume and music keys; voice messages', 'sound'],
  0x96: ['Music light pattern: read', null], 0x97: ['Music light pattern: set', 'settings'],
  0x98: ['Speed alarms and tilt-back speed: read', null], 0x99: ['Speed password: read', null], 0x9A: ['Speed password: set', 'password'],
  0x9B: ['Model request; starts the status messages', null],
  0xE1: ['Battery 1: serial number', b => b.slice(2, 16).some(Boolean) ? 'battery' : null], 0xE2: ['Battery 2: serial number', b => b.slice(2, 16).some(Boolean) ? 'battery' : null],
  0xE5: ['Battery 1: version', null], 0xE6: ['Battery 2: version', null],
  0xF6: ['Total riding time: read or set', b => b[2] ? 'settings' : null],
}
// The commands that carry a sub-command in byte 17 and a checksum
const SUMMED = {
  0x1D: 'Display update: a message passed on to the display', 0x7A: 'Battery update',
  0x74: 'Battery 1: a battery command', 0x75: 'Battery 2: a battery command', 0x76: 'Battery 1: a battery command', 0x77: 'Battery 2: a battery command',
  0xE3: 'Battery 1: a battery command', 0xE4: 'Battery 2: a battery command', 0xF9: 'Controller clock and more',
}

// What a write from the phone is: its form, number, name, the fields we can read, and what it changes
export function describe(bytes) {
  const bad = why => ({ form: 'malformed', why, command: null, sub: null, name: 'Not a command', fields: '', changes: 'not known' })
  if (bytes.length !== 20) return bad(`${bytes.length} bytes, not 20`)
  if (bytes[0] !== 0xAA || bytes[1] !== 0x55) return bad('does not start AA 55')
  const n = bytes[16], payload = bytes.slice(2, 16)
  const data = () => { let end = payload.length; while (end && !payload[end - 1]) end--; return end ? `data ${hex(payload.slice(0, end))}` : '' }
  if (bytes[17] === 0x14 && bytes[18] === 0x5A && bytes[19] === 0x5A) {
    const [name, what] = PLAIN[n] ?? ['Not known', 'not known']
    return { form: 'plain', command: HEX(n), sub: null, name, fields: plainFields(n, bytes) ?? data(), changes: typeof what === 'function' ? what(bytes) : what }
  }
  const sub = bytes[17], sum = crc(bytes.slice(2, 18)), checksum = bytes[18] === sum >> 8 && bytes[19] === (sum & 255)
  let name = SUMMED[n] ?? 'Not known', fields = data(), changes = 'not known'
  if (n === 0xF9 && sub === 0x01) {
    const sets = payload.some(Boolean)
    name = 'Controller clock: read or set'; changes = sets ? 'clock' : null
    fields = sets ? `sets ${word(bytes, 4)}-${two(bytes[6])}-${two(bytes[7])} ${two(bytes[8])}:${two(bytes[9])}:${two(bytes[10])}` : 'read'
  } else if ((n === 0xE3 || n === 0xE4) && sub === 0xB2) {
    name += ': date and time'; changes = 'clock'
    fields = `sets ${2000 + bytes[2]}-${two(bytes[3])}-${two(bytes[4])} ${two(bytes[5])}:${two(bytes[6])}:${two(bytes[7])}`
  } else if (n === 0x1D) {
    changes = 'update'; fields = `display message ${HEX(sub + 0xA0 & 255)}` + (sub === 0x10 ? ': puts the display into update mode' : '') + (fields ? ', ' + fields : '')
  } else if (n === 0x7A) {
    changes = 'update'; fields = `step ${HEX(sub)}` + (sub === 0x10 ? ': start' : '') + (fields ? ', ' + fields : '')
  } else if ((n === 0xE3 || n === 0xE4) && sub === 0xFF) {
    name += ': maintenance (FF)'; changes = bytes[2] === 0x50 ? 'update' : 'battery'
    if (bytes[2] === 0x50) fields = 'argument 50: the battery restarts into update mode'
  } else if ((n === 0x74 || n === 0x75) && sub === 0x01) {
    name += ': the unlock code'; changes = 'battery'; fields = `code "${text(payload)}"`
  }
  return { form: 'summed', command: HEX(n), sub: HEX(sub), name, fields, changes, checksum }
}

// The fields of the commands whose layout we know, or nothing
function plainFields(n, b) {
  if (n === 0x3F) return b[2] === 1 ? `set to ${word(b, 4)} s` : 'read'
  if (n === 0x41) return `new "${text(b.slice(2, 6))}", old "${text(b.slice(6, 10))}"`
  if (n === 0x42 || n === 0x44) return `password "${text(b.slice(2, 16))}"`
  if (n === 0x47) return `reply "${text(b.slice(10, 16))}"`
  if (n === 0x5D) return b[2] ? 'lock' : `unlock, reply "${text(b.slice(10, 16))}"`
  if (n === 0x60 || n === 0x61) return `"${text([...b.slice(2, 16), ...b.slice(17)])}"`
  if (n === 0x85) return `alarms ${word(b, 2)}, ${word(b, 4)}, ${word(b, 6)} km/h, tilt-back ${word(b, 8)} km/h, password "${text(b.slice(10, 16))}"`
  if (n === 0x87) return `mode ${b[2]}`
  if (n === 0x8A) return `number ${b[2]}` + (word(b, 4) ? `, value ${word(b, 4) << 16 >> 16}` : '')
  if (n === 0x9A) return `password "${text(b.slice(2, 16))}"`
  return null
}

// Is this message from the wheel one of the status messages that come all the time, not an answer?
export function isStatus(message) {
  if (message[0] !== 0xAA || message[1] !== 0x55) return false
  const n = message[16]
  if (message.length === 20) return [0xA9, 0xB9, 0xF5, 0xF6, 0xC9].includes(n)
  return (n === 0xF1 || n === 0xF2) && (message[17] === 0xD0 || message[17] === 0xD1)
}

// The answers that carry another number than their question (controller 2.55, run)
const ANSWERED_BY = { 0x9B: [0xBB], 0x63: [0xB3], 0x45: [0x46], 0x44: [0x46], 0x41: [0x43], 0x42: [0x43], 0x5E: [0x5F], 0x5D: [0x5F], 0x47: [0x5F], 0x85: [0xA4], 0x98: [0xB5], 0x99: [0xE7] }

// Is this message the answer to this write? The same number (and sub-command, or settings number), or the one known for it
export function answers(write, message) {
  const d = describe(write)
  if (d.form === 'malformed' || message.length < 20 || message[0] !== 0xAA || message[1] !== 0x55) return false
  const n = write[16], m = message[16]
  if (ANSWERED_BY[n]?.includes(m)) return true
  if (m !== n) return false
  if (n === 0x7A || n === 0x1D) return true                    // an update step is answered with another step number
  if (d.form === 'summed') return message[17] === write[17]
  if (n === 0x8A) return message[2] === write[2]
  return true
}

// Writes records as lines of JSON through `append`. Times given to its methods are seconds on one clock that only goes
// forward: the wheel's time for the live wheel, the helper's for the replay. `clock()` gives the date for the record.
// wait: seconds after which a write counts as unanswered. seconds: the name of the time field in the records
export class Audit {
  #pending = []                      // writes waiting for an answer or for the time to run out
  #held = null                       // an unanswered write that the next same one may be folded into
  #id = null; #writes = 0; #status = 0; #last = null

  constructor({ append, clock = () => new Date(), wait = 0.5, seconds = 'wheel' }) { Object.assign(this, { append, clock, wait, seconds }) }

  #emit(record) { this.append(JSON.stringify(record)) }
  #stamp(at) { return { time: this.clock().toISOString(), [this.seconds]: at === null ? null : +at.toFixed(3), session: this.#id } }

  // A new session: a run of the helper. `about` says what ran
  session(about) {
    if (this.#id) this.close(null)
    const time = this.clock().toISOString()
    this.#id = time.replace(/[-:.TZ]/g, '').slice(0, 17); this.#writes = 0; this.#status = 0
    this.#emit({ time, session: this.#id, event: 'session', ...about })
  }

  // Something other than a write: subscribed, unsubscribed, read. phone: its number in this session
  event(kind, phone, at, more = {}) { this.#flush(); this.#emit({ ...this.#stamp(at), phone, event: kind, ...more }) }

  // A write from the phone. bridge: 'passed', 'held', or 'replay' when a recording answers
  write(phone, bytes, bridge, at) {
    const d = describe(bytes); this.#writes++; this.#last = d.command
    const record = { ...this.#stamp(at), phone, event: 'write', bytes: hex(bytes), command: d.command, sub: d.sub, name: d.name, fields: d.fields, changes: d.changes, bridge }
    if (d.form === 'malformed') record.malformed = d.why
    if (d.checksum === false) record.checksum = 'wrong'
    const waiting = { record, raw: [...bytes], at, answer: [] }
    if (bridge === 'held') { record.answer = 'not passed on'; this.#done(waiting) } else this.#pending.push(waiting)
  }

  // A whole message from the wheel (or, in the replay, the recording's answer). Status messages are only counted
  fromWheel(message, at) {
    if (isStatus(message)) { this.#status++; return }
    const asked = this.#pending.find(p => answers(p.raw, message))
    const kind = message.length >= 20 ? HEX(message[16]) : null
    if (asked) asked.answer.push({ kind, bytes: hex(message), after: +(at - asked.at).toFixed(3) })
    else { this.#flush(); this.#emit({ ...this.#stamp(at), event: 'wheel', kind, bytes: hex(message), after: this.#last, note: 'a message that is not a status message and answers no waiting write' }) }
  }

  // Call often: writes that are answered, or have waited long enough, become records, in the order they were written
  tick(at) {
    while (this.#pending.length && (this.#pending[0].answer.length || at - this.#pending[0].at >= this.wait)) this.#done(this.#pending.shift())
    if (this.#held && at - this.#held.lastAt > 30) this.#flush()
  }

  // The end of the session: nothing is left waiting
  close(at) {
    if (!this.#id) return
    for (const waiting of this.#pending.splice(0)) this.#done(waiting, at !== null && at - waiting.at < this.wait ? 'none before the end' : undefined)
    this.#flush()
    this.#emit({ ...this.#stamp(at), event: 'end', writes: this.#writes, status: this.#status })
    this.#id = null
  }

  // One write is finished: fold it into the one before if both are the same and unanswered, else write it out
  #done(waiting, none = `none in ${this.wait} s`) {
    const { record } = waiting
    if (record.answer === undefined) record.answer = waiting.answer.length ? waiting.answer : none
    const foldable = typeof record.answer === 'string' && record.bridge !== 'held' && record.changes === null   // only questions that got no answer
    const held = this.#held
    if (foldable && held && held.record.bytes === record.bytes && held.record.phone === record.phone && held.record.bridge === record.bridge && held.record.answer === record.answer && held.record.count < 100) {
      held.record.count++; held.record.until = record[this.seconds]; held.record.untilTime = record.time; held.lastAt = waiting.at
      return
    }
    this.#flush()
    record.count = 1
    if (foldable) this.#held = { record, lastAt: waiting.at }; else this.#emit(record)
  }

  #flush() { if (this.#held) { this.#emit(this.#held.record); this.#held = null } }
}

// A summary of the log's records for people: sessions, commands by kind with counts, and in full everything that changes
// the wheel or may, was held back, or was malformed
export function summary(records) {
  const sessions = records.filter(r => r.event === 'session'), writes = records.filter(r => r.event === 'write')
  const out = [`${sessions.length} session${sessions.length === 1 ? '' : 's'}` + (sessions.length ? `, ${sessions[0].time} to ${records.at(-1).time}` : ''),
               `${writes.reduce((n, r) => n + r.count, 0)} writes from the phone, in ${writes.length} records`, '']
  const events = {}
  for (const r of records) if (!['write', 'session', 'end'].includes(r.event)) events[r.event] = (events[r.event] ?? 0) + 1
  out.push('Other events: ' + (Object.entries(events).map(([k, n]) => `${k} ${n}`).join(', ') || 'none'), '')
  out.push('Commands by kind (number, times written, times answered, what it is):')
  const kinds = new Map()
  for (const r of writes) {
    const key = r.command === null ? 'malformed' : r.command + (r.sub ? ` ${r.sub}` : '')
    const k = kinds.get(key) ?? { n: 0, answered: 0, name: r.name }
    k.n += r.count; if (Array.isArray(r.answer)) k.answered += r.count
    kinds.set(key, k)
  }
  for (const [key, k] of [...kinds].sort((a, b) => a[0] < b[0] ? -1 : 1)) out.push(`  ${key.padEnd(9)} ${String(k.n).padStart(5)}  ${String(k.answered).padStart(5)} answered   ${k.name}`)
  out.push('', 'Changes to the wheel, and what may be one (held back, malformed and unknown commands included), in full:')
  const listed = writes.filter(r => r.changes !== null || r.bridge === 'held' || r.malformed)
  if (!listed.length) out.push('  none')
  for (const r of listed) {
    const answer = Array.isArray(r.answer) ? 'answer ' + r.answer.map(a => `${a.kind}: ${a.bytes}`).join('; ') : r.answer
    out.push(`  ${r.time}  phone ${r.phone}  [${r.changes ?? 'held'}] ${r.name}${r.fields ? ': ' + r.fields : ''}${r.malformed ? ' (' + r.malformed + ')' : ''}` +
             `${r.count > 1 ? `  ×${r.count} until ${r.untilTime}` : ''}  |  ${r.bytes}  |  ${r.bridge}  |  ${answer}`)
  }
  return out.join('\n')
}
