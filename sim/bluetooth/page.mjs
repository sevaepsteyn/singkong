// The radio for the simulator's 3D page (for a wheel in the terminal, see live.mjs): starts the Swift helper (helper/main.swift, with --pipe) and passes its lines to
// and from the page's worker over a WebSocket on this computer only. The wheel is the one in the page (sim/web/): this
// program runs no simulator. docs/bluetooth-feasibility.md, section 12.
//   sim/bluetooth/run.sh page [--port 8377] [--page http://localhost:8000/sim/web/] [--name KSN-S16P-SIM] [--seconds N]
// It prints this run's key, which is the port and a token, and the address to open: the page's, with the key after "#radio=".
// Who may connect: only a page served from this computer (the Origin header), asked for under this computer's own name,
// with this run's token, and only one page at a time (websocket.mjs). From the page come "send HEX", which goes to the
// phone, and "log JSON", a record of the audit log, which is added to the file. Nothing else is taken.
// A write that arrives while no page is connected cannot reach a wheel; it is put in the audit log here.
// --helper FILE  another program in the helper's place; --audit FILE, --log FILE; --token T (the tests use these)
import { spawn } from 'node:child_process'
import { createServer } from 'node:http'
import { randomBytes } from 'node:crypto'
import { existsSync, mkdirSync, appendFileSync } from 'node:fs'
import { join, dirname } from 'node:path'
import { fileURLToPath } from 'node:url'
import { createInterface } from 'node:readline'
import { allowed, accept, frame, Frames } from './websocket.mjs'
import { describe } from './audit.js'

const HERE = dirname(fileURLToPath(import.meta.url))
const args = process.argv.slice(2), option = name => args.includes(name) ? args[args.indexOf(name) + 1] : undefined
const program = option('--helper') ?? join(HERE, 'build/wheel'), auditFile = option('--audit') ?? join(HERE, 'log/audit.jsonl')
const name = option('--name') ?? 'KSN-S16P-SIM', token = option('--token') ?? randomBytes(16).toString('hex')
if (!existsSync(program)) { console.error('The helper is not built: run sim/bluetooth/run.sh build'); process.exit(1) }
mkdirSync(dirname(auditFile), { recursive: true })
const say = text => console.error(text)
const HEX = /^([0-9a-f]{2}){1,600}$/i

// The audit log: the page's records as they come, one line each
let session = null                                 // the page's session that has not ended yet
function log(record) { appendFileSync(auditFile, JSON.stringify(record) + '\n') }
// The page went away without ending its session: end it here, so that the log says so
function ended(note) { if (session) { log({ time: new Date().toISOString(), session, event: 'end', note }); session = null } }

// The helper, and what it last said, for a page that connects later
const words = ['--pipe', '--name', name, '--log', option('--log') ?? join(HERE, 'build/helper.log')]
const helper = program.endsWith('.mjs') ? spawn(process.execPath, [program, ...words], { stdio: ['pipe', 'pipe', 'pipe'] }) : spawn(program, words, { stdio: ['pipe', 'pipe', 'pipe'] })
let advertising = null, page = null
const phones = new Map()                           // number -> its "subscribed" line
createInterface({ input: helper.stdout }).on('line', line => {
  const [word, first, rest] = line.split(' ')
  if (word === 'advertising') { advertising = line; say(`On the air as "${line.slice(12)}".`) }
  else if (word === 'subscribed') { phones.set(first, line); say(`Phone ${first} is connected and listening.`) }
  else if (word === 'unsubscribed') { phones.delete(first); say(`Phone ${first} has gone.`) }
  if (page) page.write(frame(line))
  else if (word === 'write') {
    const bytes = (rest ?? '').match(/../g)?.map(h => parseInt(h, 16)) ?? [], d = describe(bytes)
    log({ time: new Date().toISOString(), session: null, phone: Number(first), event: 'write', bytes: bytes.map(b => b.toString(16).padStart(2, '0')).join(' '),
      command: d.command, sub: d.sub, name: d.name, fields: d.fields, changes: d.changes, bridge: 'no page', answer: 'not passed on: no page was connected', count: 1 })
    say('A phone wrote, but no page is connected: logged, and not answered.')
  }
})
createInterface({ input: helper.stderr }).on('line', line => { if (/not let|switched off|cannot|could not/.test(line)) say('Helper: ' + line.trim()) })
helper.on('exit', code => { say(`The helper stopped (${code}).`); finish(code ?? 1) })

// One line from the page
function fromPage(text) {
  if (text.startsWith('send ') && HEX.test(text.slice(5))) helper.stdin.write(text + '\n')
  else if (text.startsWith('log ')) {
    let record
    try { record = JSON.parse(text.slice(4)) } catch { return }
    if (!record || typeof record !== 'object' || Array.isArray(record) || typeof record.event !== 'string') return
    log(record)
    if (record.event === 'session') session = record.session ?? null
    else if (record.event === 'end') session = null
  }
}

const server = createServer((request, response) => { response.writeHead(426, { 'Content-Type': 'text/plain' }); response.end('This is the socket for the simulator\'s page, not a page.\n') })
server.on('upgrade', (request, socket) => {
  const { origin, host, upgrade, 'sec-websocket-key': key } = request.headers
  const door = allowed({ origin, host, url: request.url, token, busy: Boolean(page) })
  if (!door.ok || String(upgrade).toLowerCase() !== 'websocket' || !key) {
    const status = door.ok ? 400 : door.status, why = door.ok ? 'not a WebSocket request' : door.why
    say(`Refused a connection from ${origin ?? 'no origin'}: ${why}.`)
    socket.end(`HTTP/1.1 ${status} Refused\r\nContent-Type: text/plain\r\nConnection: close\r\n\r\n${why}\n`)
    return
  }
  socket.write(`HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Accept: ${accept(key)}\r\n\r\n`)
  page = socket
  say(`The page at ${origin} is connected.`)
  if (advertising) socket.write(frame(advertising))
  for (const line of phones.values()) socket.write(frame(line))
  const frames = new Frames({ most: 16384 })
  const gone = () => { if (page === socket) { page = null; ended('the page went away'); say('The page has gone.') } }
  socket.on('data', bytes => {
    for (const got of frames.take(bytes)) {
      if (got.text !== undefined) fromPage(got.text)
      else if (got.ping) socket.write(frame(got.ping.toString(), { code: 10 }))
      else if (got.close) { socket.end(frame('', { code: 8 })); gone() }
    }
  })
  socket.on('end', () => { socket.end(); gone() }); socket.on('close', gone); socket.on('error', gone)
})
server.on('error', error => { console.error(error.code === 'EADDRINUSE' ? 'That port is taken: is run.sh page running already? --port N chooses another.' : String(error)); helper.stdin.end(); process.exit(1) })
server.listen(Number(option('--port') ?? 8377), '127.0.0.1', () => {
  const { port } = server.address(), address = option('--page') ?? 'http://localhost:8000/sim/web/'
  console.log(`key ${port}.${token}`)
  say(`Listening on 127.0.0.1:${port}, for the simulator's page only.\nOpen  ${address}#radio=${port}.${token}\nand switch on "Phone link" in the Controls panel. Or paste the key ${port}.${token} there.\nThe audit log: ${auditFile}\nCtrl-C stops; the helper stops with it.`)
})

let done = false
function finish(code) {
  if (done) return
  done = true
  ended('the relay stopped')
  page?.destroy(); server.close()
  helper.removeAllListeners('exit'); helper.stdin.end()
  setTimeout(() => process.exit(code), 300)
}
process.on('SIGINT', () => finish(0)); process.on('SIGTERM', () => finish(0))
if (option('--seconds')) setTimeout(() => finish(0), Number(option('--seconds')) * 1000)
