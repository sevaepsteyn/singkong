// The page's control for the phone link: a switch, a box for the key that sim/bluetooth/run.sh page prints, and a line
// that says how the link stands. It only talks to the ride's worker, which holds the link itself (bluetooth/link.js):
// { radio: { key } } switches it on, { radio: {} } off, and the worker answers with { radio: status }.
// Everything of it is inside the one element it is given.

const count = n => n.toLocaleString('en-US')

// How the link stands, in words, from the worker's status (or nothing yet)
export function words(status) {
  if (!status || status.state === 'off') return 'Off. Start sim/bluetooth/run.sh page in a terminal, paste the key it prints, and switch on: a phone app can then connect to this wheel.' + (status?.why ? ` (${status.why})` : '')
  if (status.state === 'connecting') return 'Looking for the helper on this computer…'
  if (status.state === 'no helper') return `No helper: ${status.why}`
  const air = status.name ? `On the air as ${status.name}. ` : ''
  if (status.state === 'connected') return `${air}No phone is connected yet: look for the wheel in the app.`
  const who = status.phones === 1 ? 'A phone is connected' : `${status.phones} phones are connected`
  return `${air}${who}: ${count(status.writes)} writes (${count(status.fromPhone)} bytes) from it, ${count(status.toPhone)} bytes to it.` + (status.last ? ` ${status.last}.` : '')
}

// Whether the drawing should show the phone as a live link: only while the helper is there
export const linked = status => status?.state === 'connected' || status?.state === 'phone'

// The key in the page's address, after "#radio=": the port, a dot and 32 letters and digits; or nothing
export function keyFrom(hash) {
  const found = /[#&]radio=([0-9]{1,5}\.[0-9a-f]{32})(&|$)/.exec(String(hash))
  return found ? found[1] : ''
}

export class Radio {
  #switch; #key; #state; #send; #changed; #linked = false

  // element: where the control goes. send(message): to the ride's worker, if there is a ride. changed(on): the helper
  // came or went, for the drawing (and for anything else that should stand aside while a real phone is connected)
  constructor(element, { send, changed = null }) {
    this.#send = send; this.#changed = changed
    const label = element.appendChild(document.createElement('label'))
    this.#switch = label.appendChild(document.createElement('input')); this.#switch.type = 'checkbox'
    label.appendChild(document.createTextNode('Phone link'))
    this.#key = label.appendChild(document.createElement('input')); this.#key.type = 'text'; this.#key.placeholder = 'key from run.sh page'
    this.#key.spellcheck = false; this.#key.autocomplete = 'off'; this.#key.setAttribute('aria-label', 'The key that run.sh page printed')
    this.#key.value = keyFrom(globalThis.location?.hash ?? '')
    this.#state = element.appendChild(document.createElement('p'))
    this.#switch.addEventListener('change', () => this.#send({ radio: this.#switch.checked ? { key: this.#key.value } : {} }))
    for (const kind of ['keydown', 'keyup']) this.#key.addEventListener(kind, event => event.stopPropagation())        // typing a key must not lean the rider
    this.take(null)
  }

  // The worker's word on how the link stands
  take(status) {
    this.#state.textContent = words(status); this.#state.className = linked(status) ? 'live' : ''
    if (status && status.state === 'off') this.#switch.checked = false
    const on = linked(status)
    if (on !== this.#linked) { this.#linked = on; this.#changed?.(on) }
  }

  // A new ride: its worker's link is off
  reset() { this.#switch.checked = false; this.take(null) }
}
