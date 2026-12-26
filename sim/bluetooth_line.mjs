// What KingSong's controller program puts on its Bluetooth line (serial line 1), run in the simulator: what it sends before a
// phone has said anything, what it asks of the Bluetooth module, what a phone's command starts, and how a command must arrive.
// The findings are in docs/bluetooth-feasibility.md. It exits with 1 if a result differs from that page.
//   node sim/bluetooth_line.mjs [controller file]        (about four minutes)
import { prepared } from './engine/test/jobs.js'
import { Board } from './engine/board.js'

const file = process.argv[2] ?? 'KS-S16Pt_v255-decrypted.bin'
const hex = bytes => bytes.map(b => b.toString(16).padStart(2, '0')).join(' ')
const text = s => [...s].map(c => c.charCodeAt(0))
// A phone's 20-byte command with nothing in it but its number
const command = n => [0xAA, 0x55, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, n, 0x14, 0x5A, 0x5A]
const ASK = 'bc 01 00 00 13 00'                       // the controller's question to the module: what is your name?

// A wheel switched on with the button, standing still. module(board): what the Bluetooth module answers to the question, or
// nothing. Returns the board and the list of [seconds, byte] that left on the line; the list goes on growing as the board runs
function wheel(module) {
  const board = new Board(prepared(file).flash), out = []
  board.machine.parts.serial1.sent = byte => {
    out.push([board.time, byte])
    if (module && hex(out.slice(-6).map(x => x[1])) === ASK) board.phone(module(board))
  }
  board.hall(1, 0, 1); board.button(true); board.run(1.5); board.button(false)
  return { board, out }
}

// The bytes as messages: a new one starts after 20 ms of quiet. Each is [seconds, bytes]
function messages(out) {
  const list = []
  for (const [t, byte] of out) { const last = list.at(-1); if (last && t - last.end < 0.02) { last[1].push(byte); last.end = t } else { const m = [t, [byte]]; m.end = t; list.push(m) } }
  return list
}

// The messages of one kind among the 20-byte ones and the longer battery pages: byte 16 is the kind
const kind = (list, n) => list.filter(([, b]) => b[0] === 0xAA && b[1] === 0x55 && b[16] === n)

const found = {}

// 1. No module and no phone: 20 s
{
  const { board, out } = wheel(); board.run(18.5)
  const list = messages(out)
  found.alone = { asks: list.filter(([, b]) => hex(b) === ASK).length, firstAsk: +list[0][0].toFixed(1),
                  at: list.filter(([, b]) => String.fromCharCode(...b).startsWith('AT+')).map(([, b]) => String.fromCharCode(...b.filter(c => c > 31))).at(0),
                  status: kind(list, 0xA9).length }
}
// 2. A module with the wrong name: the controller sets the name it wants
{
  const { board, out } = wheel(() => [0xBC, 0, 0, 0, 0x13, ...text('WRONGNAME-0000')]); board.run(4)
  const set = messages(out).find(([, b]) => b[0] === 0xBC && b[4] === 0x12)
  found.sets = set ? String.fromCharCode(...set[1].slice(5)) : null
}
// 3. A module with that name, then a phone: command 9B, 100 s, then commands whole, two at once and in pieces
{
  const { board, out } = wheel(() => [0xBC, 0, 0, 0, 0x13, ...text(found.sets ?? ''), 0]); board.run(8.5)
  found.named = { asks: messages(out).length, status: kind(messages(out), 0xA9).length }
  let from = out.length
  board.phone(command(0x63)); board.run(0.6)
  found.serialOnly = { answer: kind(messages(out.slice(from)), 0xB3).length, status: kind(messages(out.slice(from)), 0xA9).length }
  from = out.length; const start = board.time
  board.phone(command(0x9B)); board.run(100)
  const list = messages(out.slice(from))
  found.stream = { name: String.fromCharCode(...kind(list, 0xBB)[0][1].slice(2, 16).filter(c => c > 31)), firstAfter: +(list[0][0] - start).toFixed(3),
                   bytesPerSecond: Math.round((out.length - from) / 100), lastTenSeconds: kind(list.filter(([t]) => t - start > 90), 0xA9).length,
                   everySeconds: Object.fromEntries([0xA9, 0xB9, 0xF5, 0xF6, 0xC9, 0xF1, 0xF2].map(n => [n.toString(16), +(100 / kind(list, n).length).toFixed(2)])),
                   lengths: [...new Set(list.map(([, b]) => b.length))].sort((a, b) => a - b) }
  // Count the serial-number answers by their bytes, not as messages: an answer can follow a status message with no pause
  const answers = bytes => bytes.filter((b, k) => b === 0xAA && bytes[k + 1] === 0x55 && bytes[k + 16] === 0xB3).length
  const tried = (feed) => { const n = out.length; feed(); board.run(0.6); return answers(out.slice(n).map(x => x[1])) }
  const c = command(0x63)
  found.arrival = { whole: tried(() => board.phone(c)),
                    twoShortGap: tried(() => { board.phone(c); board.run(0.002); board.phone(c) }),
                    twoNoGap: tried(() => board.phone([...c, ...c])),
                    piecesWithGap: tried(() => { board.phone(c.slice(0, 7)); board.run(0.05); board.phone(c.slice(7)) }) }
}

console.log(JSON.stringify(found, null, 1))
// What docs/bluetooth-feasibility.md says, for 2.55
const expected = { alone: { asks: 10, firstAsk: 0.8, at: 'AT+ULKTE', status: 0 }, sets: 'KSN-S16P-', named: { asks: 2, status: 0 },
                   serialOnly: { answer: 1, status: 0 }, arrival: { whole: 1, twoShortGap: 2, twoNoGap: 0, piecesWithGap: 0 } }
if (file.includes('_v255')) {
  const s = found.stream
  const same = Object.keys(expected).every(k => JSON.stringify(found[k]) === JSON.stringify(expected[k]))
    && s.name === 'KS-S16P-0255' && s.lastTenSeconds === 20 && s.bytesPerSecond > 365 && s.bytesPerSecond < 385 && s.everySeconds.a9 === 0.5
  if (!same) { console.error('differs from docs/bluetooth-feasibility.md'); process.exit(1) }
  console.log('as docs/bluetooth-feasibility.md says')
}
