// The phone link in the page's own worker (sim/web/worker.js), run whole in a Node thread with controller 2.55: the
// worker opens a socket only when asked and only to this computer, KingSong's iPhone app's opening writes are answered by
// the wheel that the page shows, and what a phone does is seen in the page's own state: the padlock and the power.
// The socket is a stand-in (page-host.js). Takes about half a minute. Run: node --test sim/bluetooth/test/worker-link.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { Worker } from 'node:worker_threads'
import { files, image } from '../../engine/test/versions.js'

const file = files.find(f => f.includes('_v255'))
const opening = JSON.parse(readFileSync(new URL('./iphone-opening.json', import.meta.url))).writes.map(w => w.replace(/\s+/g, ''))
const command = (n, data = '') => 'aa55' + data.padEnd(28, '0') + n + '145a5a'
const TOKEN = '0123456789abcdef0123456789abcdef'

test('the page\'s worker joins its wheel to the socket: a phone is answered, counted, and seen to act on the wheel', { skip: !file && 'needs the decrypted controller file of 2.55', timeout: 60_000 }, async () => {
  const worker = new Worker(new URL('./page-host.js', import.meta.url))
  const got = { state: null, states: 0, settings: null, sockets: [], sent: [], radio: [], samples: [], closed: 0 }
  let check = null
  const until = met => new Promise(done => { check = () => { if (met()) { check = null; done() } }; check() })
  worker.on('message', data => {
    if (data.state) { got.state = data.state; got.states++ }
    if (data.settings !== undefined) got.settings = data.settings
    if (data.socket) got.sockets.push(data.socket)
    if (data.socketSent) got.sent.push(data.socketSent)
    if (data.socketClosed) got.closed++
    if (data.radio) got.radio.push(data.radio)
    if (data.activity) got.samples.push(data.activity)
    check?.()
  })
  const failed = new Promise((_, fail) => worker.on('error', fail))
  // Wait for something, but not for ever: say what did not come
  const wait = (met, what = String(met)) => { let timer; return Promise.race([failed, until(met), new Promise((_, fail) => { timer = setTimeout(() => fail(new Error(`never came: ${what}; radio ${JSON.stringify(got.radio.map(r => [r.state, r.why]))}, sockets ${got.sockets.length}, states ${got.states}`)), 60_000) })]).finally(() => clearTimeout(timer)) }
  const sends = () => got.sent.filter(l => l.startsWith('send ')).map(l => l.slice(5).match(/../g).map(h => parseInt(h, 16)))
  const kind = n => sends().filter(m => m.length === 20 && m[16] === n)
  try {
    worker.postMessage({ radio: { key: `8377.${TOKEN}` } })                     // before any ride: refused, in words
    await wait(() => got.radio.length === 1)
    assert.deepEqual([got.radio[0].state, got.radio[0].why, got.sockets.length], ['off', 'start a ride first', 0])

    worker.postMessage({ on: true, firmware: new Uint8Array(image(file)), name: file, rider: { mass: 80, height: 1.75 } })
    await wait(() => got.states >= 20)
    assert.deepEqual([got.sockets.length, got.sent.length], [0, 0], 'no socket is opened unless the page asks')

    worker.postMessage({ radio: { key: 'http://example.com/' } })
    await wait(() => got.radio.length === 2)
    assert.deepEqual([got.radio[1].state, got.sockets.length], ['no helper', 0], 'what is not a key opens nothing')

    worker.postMessage({ radio: { key: `8377.${TOKEN}` } }); worker.postMessage({ watch: true })
    await wait(() => got.sockets.length === 1)
    assert.equal(got.sockets[0], `ws://127.0.0.1:8377/?token=${TOKEN}`)
    worker.postMessage({ socketOpen: true }); worker.postMessage({ socketIn: 'advertising KSN-S16P-SIM' }); worker.postMessage({ socketIn: 'subscribed 1 182' })
    await wait(() => got.radio.at(-1).state === 'phone')
    for (const write of opening) { worker.postMessage({ socketIn: `write 1 ${write}` }); const n = got.states; await wait(() => got.states >= n + 3) }
    await wait(() => kind(0xA9).length >= 3)
    assert.equal(String.fromCharCode(...kind(0xBB)[0].slice(2, 14)), 'KS-S16P-0255')
    assert.equal(String.fromCharCode(...kind(0xB3)[0].slice(2, 16), ...kind(0xB3)[0].slice(17)), 'KSSE63SIMULATED00', 'the page\'s wheel has the made-up serial number')
    const session = JSON.parse(got.sent.find(l => l.startsWith('log ')).slice(4))
    assert.deepEqual([session.event, session.mode, session.controller, session.serial], ['session', 'page', file, 'KSSE63SIMULATED00'])
    assert.equal(got.settings, null, 'the settings are read only while their panel is open')

    // the same bytes are counted for the Architecture panel
    await wait(() => got.samples.length >= 2 && got.samples.at(-1).counts.radioOut > 0 && got.samples.at(-1).counts.radioIn >= 28 * 20 && got.samples.at(-1).counts.serial1In >= 28 * 20)
    await wait(() => got.radio.at(-1).writes === 28 && got.radio.at(-1).toPhone > 0)
    const sample = got.samples.at(-1), status = got.radio.at(-1)
    assert.ok(sample.counts.radioIn >= 28 * 20 && sample.counts.serial1In >= 28 * 20, `${sample.counts.radioIn}, ${sample.counts.serial1In}`)
    assert.deepEqual([status.fromPhone, status.writes], [28 * 20, 28])
    assert.ok(sample.counts.serial1Out > sample.counts.radioOut, `${sample.counts.serial1Out}, ${sample.counts.radioOut}: ` + 'the line carries more than the phone gets: the talk with the module stays on this side')

    // the Wheel settings panel works beside the phone: it sees what the phone changes, and its own changes are taken
    worker.postMessage({ settings: true }); await wait(() => got.settings?.idle === 10, 'the settings')
    worker.postMessage({ socketIn: `write 1 ${command('3f', '0100' + '0807')}` })                                // 1,800 s
    await wait(() => got.settings.idle === 30, 'the phone\'s change in the panel')
    const asked = kind(0x3F).length
    worker.postMessage({ socketIn: `write 1 ${command('3f')}` }); worker.postMessage({ commands: [command('3f', '0100' + 'b004').match(/../g).map(h => parseInt(h, 16))] }); worker.postMessage({ socketIn: `write 1 ${command('3f')}` })
    await wait(() => got.settings.idle === 20 && kind(0x3F).length === asked + 3, 'the panel\'s change between two questions of the phone')
    assert.deepEqual(kind(0x3F).slice(asked).map(m => m[4] | m[5] << 8), [1800, 1200, 1200])

    // the phone locks the wheel, tries an update, and switches the wheel off: the page's own state shows it
    assert.equal(got.state.shown.padlock, false)
    worker.postMessage({ lifted: true })                                        // by the handle: the motor stops, as the lock wants
    await wait(() => got.state.driven === false, 'the motor off after lifting')
    worker.postMessage({ socketIn: `write 1 ${command('5d', '01')}` })
    await wait(() => got.state.shown?.padlock === true, 'the padlock on the page\'s display')
    await wait(() => got.settings.lock === 1, 'the lock in the panel\'s settings')
    assert.equal(got.state.driven, false, 'a locked wheel does not drive its motor')
    worker.postMessage({ socketIn: `write 1 ${command('70')}` })
    await wait(() => got.radio.at(-1).held === 1)
    assert.match(got.radio.at(-1).last, /Held back/)
    assert.equal(got.state.powered, true)
    worker.postMessage({ socketIn: `write 1 ${command('40')}` })
    await wait(() => got.state.powered === false)

    worker.postMessage({ radio: {} })
    await wait(() => got.closed === 1 && got.radio.at(-1).state === 'off')
    const logs = got.sent.filter(l => l.startsWith('log ')).map(l => JSON.parse(l.slice(4)))
    assert.equal(logs.at(-1).event, 'end')
    assert.deepEqual(logs.filter(l => l.event === 'write' && l.changes === 'update').map(l => [l.command, l.bridge]), [['70', 'held']])
    assert.ok(logs.some(l => l.event === 'power-off'))
  } finally { await worker.terminate() }
})
