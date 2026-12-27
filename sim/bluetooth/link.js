// The simulator's end of the link to a real radio: between a simulated wheel's Bluetooth line and a socket to the relay
// (page.mjs), which has the Swift helper behind it. The page's worker uses it; it needs neither Node nor a browser, only
// something that opens a socket with the browser's WebSocket interface (send, close, onopen, onmessage, onclose, onerror).
// Over the socket go the helper's own lines: in, "advertising NAME", "subscribed P MOST", "unsubscribed P", "read P" and
// "write P HEX" (P is the phone's number); out, "send HEX" for the phone and "log JSON", a record for the audit log, which
// the relay writes to the file. The rules are the live wheel's: the bridge holds the update command (70) back, and every
// write is logged. Nothing of the wheel is saved. docs/bluetooth-feasibility.md, section 12.
import { Bridge } from './bridge.js'
import { Audit } from './audit.js'

const hex = bytes => bytes.map(b => b.toString(16).padStart(2, '0')).join('')
const NUMBER = /^[0-9]{1,6}$/, HEX = /^([0-9a-f]{2}){1,600}$/i

// The socket's address for a key as run.sh page prints it: the port, a dot, and the run's token. Always this computer;
// nothing for anything that is not such a key, so that a page cannot be sent to another place
export function address(key) {
  const found = /^([0-9]{1,5})\.([0-9a-f]{32})$/.exec(String(key).trim())
  return found && Number(found[1]) > 0 && Number(found[1]) < 65536 ? `ws://127.0.0.1:${Number(found[1])}/?token=${found[2]}` : null
}

export class Link {
  #socket = null; #bridge = null; #audit = null; #board = null
  #time = 0; #phones = new Set(); #told = ''; #toldAt = -Infinity; #on = false
  status = { state: 'off', name: null, phones: 0, writes: 0, held: 0, fromPhone: 0, toPhone: 0, last: '', why: '' }

  // open(url): gives a socket. tell(status): called when the state changes, and a few times a second while bytes pass.
  // note(name, by): counts for the Architecture panel, radioIn and radioOut. about: what the session's line in the audit
  // log should say of the wheel (controller, serial). inbox: the queue into the wheel's line, if others write there too (inbox.js):
  // whoever made it attaches it to the board and steps it, after this link's step()
  constructor({ open, tell = null, note = null, clock = () => new Date(), about = {}, inbox = null }) { Object.assign(this, { open, tell, note, clock, about, inbox }) }

  // The board, at each power-on
  attach(board) {
    const again = this.#board && this.#board !== board
    this.#board = board
    this.#bridge?.attach(board)
    if (again) this.#audit?.event('power-on', null, this.#time)
    this.#on = board.powered
  }

  // A byte the controller put on its Bluetooth line. With no link it goes nowhere, as before
  heard(byte) { this.#bridge?.heard(byte) }

  // Open the socket. Only when it is open does the wheel get a Bluetooth module to talk to
  connect(url) {
    this.disconnect(true)
    if (!this.#board) { Object.assign(this.status, { state: 'off', why: 'start a ride first' }); return this.#say() }
    if (!url) { Object.assign(this.status, { state: 'no helper', why: 'that is not a key. Paste the one that sim/bluetooth/run.sh page printed, then switch Phone link off and on.' }); return this.#say() }
    Object.assign(this.status, { state: 'connecting', name: null, phones: 0, writes: 0, held: 0, fromPhone: 0, toPhone: 0, last: '', why: '' }); this.#say()
    let socket
    try { socket = this.open(url) } catch (error) { return this.#lost('the socket could not be opened') }
    this.#socket = socket
    socket.onopen = () => {
      if (socket !== this.#socket) return
      this.#bridge = new Bridge(this.#board, { wire: false, inbox: this.inbox, report: (what, bytes) => {
        if (what === 'held back') { this.status.held++; this.status.last = `Held back, not passed to the wheel: ${hex(bytes).slice(32, 34).toUpperCase()}, the command that starts a controller update` }
        else if (what.startsWith('dropped')) this.status.last = 'A write was dropped: too many were waiting'
      } })
      this.#audit = new Audit({ append: line => socket.send('log ' + line), clock: this.clock })
      this.#audit.session({ mode: 'page', ...this.about, flash: 'not kept: the page saves nothing', held: ['70'] })
      this.status.state = 'connected'; this.#say()
    }
    socket.onmessage = ({ data }) => { if (socket === this.#socket) this.#line(data) }
    socket.onerror = () => {}
    socket.onclose = () => { if (socket === this.#socket) this.#lost(this.#bridge ? 'the helper went away' : 'nothing answers, or it refused the key. Check that sim/bluetooth/run.sh page is still running and that no other page uses it, paste the key it printed last, then switch Phone link off and on.') }
  }

  // Close the link: the wheel's line is as it was before, with nothing on it
  disconnect(quiet = false) {
    const socket = this.#socket
    if (socket) {
      this.#audit?.close(this.#time)
      this.#socket = null
      try { socket.close() } catch {}
    }
    this.#bridge?.close(); this.#bridge = this.#audit = null; this.#phones.clear()
    Object.assign(this.status, { state: 'off', phones: 0, why: '' })
    if (!quiet) this.#say()
  }

  #lost(why) {
    this.#socket = null; this.#bridge?.close(); this.#bridge = this.#audit = null; this.#phones.clear()
    Object.assign(this.status, { state: 'no helper', phones: 0, why }); this.#say()
  }

  // One line from the relay. Anything that is not one of the helper's lines is ignored
  #line(data) {
    if (typeof data !== 'string' || data.length > 1300 || !this.#bridge) return
    const [word, first, rest] = data.split(' ')
    if (word === 'advertising') { this.status.name = data.slice(12, 60); return this.#say() }
    if (!NUMBER.test(first ?? '')) return
    const phone = Number(first)
    if (word === 'write' && HEX.test(rest ?? '')) {
      const bytes = rest.match(/../g).map(h => parseInt(h, 16))
      this.status.writes++; this.status.fromPhone += bytes.length; this.note?.('radioIn', bytes.length)
      this.#audit.write(phone, bytes, this.#bridge.write(bytes), this.#time)
    }
    else if (word === 'subscribed') { this.#phones.add(phone); this.#audit.event('subscribed', phone, this.#time, { most: Number(rest) || null }) }
    else if (word === 'unsubscribed') { this.#phones.delete(phone); this.#audit.event('unsubscribed', phone, this.#time) }
    else if (word === 'read') this.#audit.event('read', phone, this.#time)
    else return
    this.status.phones = this.#phones.size; this.status.state = this.#phones.size ? 'phone' : 'connected'
    if (word !== 'write') this.#say()
  }

  // After each piece of the wheel's time: what the controller has for the phone goes to the socket
  step(time) {
    this.#time = time
    if (!this.#bridge) return
    for (const message of this.#bridge.step()) {
      this.#audit.fromWheel(message, time)
      if (!this.#phones.size) continue
      this.#socket.send('send ' + hex(message))
      this.status.toPhone += message.length; this.note?.('radioOut', message.length)
    }
    this.#audit.tick(time)
    if (this.#on && !this.#board.powered) this.#audit.event('power-off', null, time)
    this.#on = this.#board.powered
    if (time - this.#toldAt >= 0.25) this.#say()
  }

  // Tell the page, if anything is different from the last time
  #say() {
    const now = JSON.stringify(this.status)
    if (now === this.#told) return
    this.#told = now; this.#toldAt = this.#time
    this.tell?.({ ...this.status })
  }
}
