// For the tests of the Wheel settings panel: one of KingSong's controller programs on a board with a display, the queue into its serial
// line 1, and the store that reads its settings. Nothing answers on that line; what the program says there is only
// overheard, in `said` and `answers`. Not a test itself.
import { files, image } from '../../engine/test/versions.js'
import { prepared } from '../../engine/test/made.js'
import { Board } from '../../engine/board.js'
import { Display, connect } from '../../engine/display.js'
import { Inbox } from '../../bluetooth/inbox.js'
import { Store } from '../store.js'
import { SETTINGS, setting, action } from '../settings.js'
import { take, QUESTIONS, STATUS } from './answers.js'

export const file = files.find(f => f.includes('_v255')), skip = !file && 'needs the controller files'

// A wheel standing upright and switched on. Without a motor, as it only has to take commands
export function wheel({ name = file, flash = prepared(name).flash, display = new Display(), inbox = new Inbox() } = {}) {
  const board = new Board(flash), store = new Store(image(name)), said = [], answers = {}
  let open = [], last = 0
  // A pause of a millisecond ends a message
  const close = () => { if (open.length) { said.push(open); Object.assign(answers, take(open)); open = [] } }
  board.machine.parts.serial1.sent = byte => { if (board.time - last > 0.001) close(); open.push(byte); last = board.time }
  connect(board, display); inbox.attach(board); board.hall(1, 0, 1)
  const run = seconds => { for (let i = 0; i < Math.round(seconds / 0.02); i++) { board.run(0.02); if (board.time - last > 0.001) close(); inbox.step() } }
  const send = commands => { for (const bytes of commands) inbox.put(bytes) }
  board.button(true); run(1.5); board.button(false); run(2.5)
  return { board, store, inbox, said, answers, run, send, get has() { return store.read(board) },
           read: (a, n = 2) => n === 1 ? board.machine.core.read8(a) : board.machine.core.read16(a) }
}

// For each setting a value other than the one after a reset. On a new wheel, versions up to 2.45 take no speed above 32 km/h
export const CHANGES = {
  pitch: 2.5, roll: 60, mode: 2, strength: 70, assist: 40, alarm1: 25, alarm2: 27, alarm3: 29, limit: 31, load: 70,
  headlight: 0x12, flash: 1, brightness: 40, ring: 1, colours: ['#102030', '#405060', '#708090', '#a0b0c0'], idleStyle: 5, rideStyle: 7, pattern: 1,
  music: 0, musicPattern: 2, voice: 1, language: 1, bluetoothMusic: 0, miles: 1, idle: 30, lift: 0,
}

// One version's settings, for store.test.js: what the store reads next to what the program answers a phone, before and after every
// setting is changed; what is read when the wheel is off; and commands sent close to the program's question for the
// Bluetooth module's name, which nothing answers. Returns plain data
export function settle(name) {
  const w = wheel({ name }), ids = [...SETTINGS.map(s => s.id), 'speedPassword']
  // Every setting by both ways: { id: [what the program answers, what the store reads] }
  const both = () => {
    for (const id in w.answers) delete w.answers[id]
    w.send([STATUS, ...new Map(Object.values(QUESTIONS).map(q => [String(q), q])).values()]); w.run(2.2)
    const has = w.has; return Object.fromEntries(ids.map(id => [id, [w.answers[id] ?? null, has[id] ?? null]]))
  }
  // Commands around the program's own question (BC, on its line every 0.8 s): each sets another idle time, so many seconds
  // after the question's first byte
  const line = w.board.machine.parts.serial1, listening = line.sent; let asked = 0
  line.sent = byte => { if (byte === 0xBC) asked = w.board.time; listening(byte) }
  const taken = [0, 0.0003, 0.001, 0.005, 0.4].map((delay, k) => {
    const before = asked
    while (asked === before) w.board.run(0.0001)
    w.board.run(delay); w.send(setting('idle').write(2 + k)); w.inbox.step(); w.run(0.1)
    return w.has.idle === 2 + k
  })
  const others = w.said.filter(m => m[0] !== 0xBC && m[16] !== 0x3F).length
  const before = both()
  for (const s of SETTINGS) { w.send(s.write(CHANGES[s.id], w.has)); w.run(0.1) }
  const after = both()
  w.send([action('off').bytes]); w.run(3)
  return { version: w.store.version, taken, others, before, after, off: w.board.powered ? null : w.has }
}
