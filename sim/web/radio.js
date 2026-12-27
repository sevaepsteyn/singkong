// The page's control for the phone link: a switch, a box for the key that sim/bluetooth/run.sh page prints, and a line
// that says how the link stands. It only talks to the ride's worker, which holds the link itself (bluetooth/link.js):
// { radio: { key } } switches it on, { radio: {} } off, and the worker answers with { radio: status }.
// Everything of it is inside the one element it is given.

const count = n => n.toLocaleString('en-US')

// How the link stands, in words, from the worker's status (or nothing yet)
export function words(status) {
  if (!status || status.state === 'off') return 'Off.' + (status?.why ? ` (${status.why})` : '')
  if (status.state === 'connecting') return 'Looking for the helper on this computer…'
  if (status.state === 'no helper') return `No helper: ${status.why}`
  const air = status.name ? `On the air as ${status.name}. ` : ''
  if (status.state === 'connected') return `${air}No phone is connected yet: look for the wheel in the app.`
  const who = status.phones === 1 ? 'A phone is connected' : `${status.phones} phones are connected`
  return `${air}${who}: ${count(status.writes)} writes (${count(status.fromPhone)} bytes) from it, ${count(status.toPhone)} bytes to it.` + (status.last ? ` ${status.last}.` : '')
}

// How to switch the link on: shown under the state until the helper is there. The command stands apart, to be copied
export const COMMAND = 'sim/bluetooth/run.sh page'
export const STEPS = [
  ['To connect a phone app to this wheel, run this in a terminal, in the project\'s top folder:', COMMAND],
  ['It prints a key and an address. Paste the key in the box above, or open the address: the key is then filled in.'],
  ['When the ride has started, switch on Phone link. Then look for the wheel in the phone app.'],
  ['Leave the terminal running. Each start prints a new key.']]

// The key in what was typed or pasted: the key itself, or the whole address with the key in it
export const keyIn = typed => keyFrom(typed) || String(typed).trim()

// What to do about a key that cannot be right, or nothing if it looks like one. Whether it is this run's only the helper knows
export function problem(key) {
  if (/^[0-9]{1,5}\.[0-9a-f]{32}$/.test(key)) return ''
  return (key ? 'That is not a whole key.' : 'The key is missing.') + ` Run ${COMMAND} in a terminal, paste the key it prints in the box, and switch on again.`
}

// Whether the drawing should show the phone as a live link: only while the helper is there
export const linked = status => status?.state === 'connected' || status?.state === 'phone'

// The key in the page's address, after "#radio=": the port, a dot and 32 letters and digits; or nothing
export function keyFrom(hash) {
  const found = /[#&]radio=([0-9]{1,5}\.[0-9a-f]{32})(&|$)/.exec(String(hash))
  return found ? found[1] : ''
}

export class Radio {
  #switch; #key; #state; #steps; #send; #changed; #linked = false

  // element: where the control goes. send(message): to the ride's worker; false if there is no ride. changed(on): the helper
  // came or went, for the drawing (and for anything else that should stand aside while a real phone is connected)
  constructor(element, { send, changed = null }) {
    this.#send = send; this.#changed = changed
    const label = element.appendChild(document.createElement('label'))
    this.#switch = label.appendChild(document.createElement('input')); this.#switch.type = 'checkbox'
    label.appendChild(document.createTextNode('Phone link'))
    this.#key = label.appendChild(document.createElement('input')); this.#key.type = 'text'; this.#key.placeholder = 'paste the key here'
    this.#key.spellcheck = false; this.#key.autocomplete = 'off'; this.#key.setAttribute('aria-label', 'The key that run.sh page printed')
    this.#key.value = keyFrom(globalThis.location?.hash ?? '')
    this.#state = element.appendChild(document.createElement('p'))
    this.#steps = element.appendChild(document.createElement('ol'))
    for (const [text, command] of STEPS) {
      const step = this.#steps.appendChild(document.createElement('li')); step.textContent = text
      if (command) step.appendChild(document.createElement('code')).textContent = command
    }
    this.#switch.addEventListener('change', () => this.#switched())
    for (const kind of ['keydown', 'keyup']) this.#key.addEventListener(kind, event => event.stopPropagation())        // typing a key must not lean the rider
    this.take(null)
  }

  // The switch was moved. A key that cannot be right goes no further: the line says what to do, and the switch goes back
  #switched() {
    if (!this.#switch.checked) return this.#send({ radio: {} })
    const key = keyIn(this.#key.value), wrong = problem(key)
    if (wrong) { this.#switch.checked = false; this.#state.textContent = wrong; return }
    this.#key.value = key
    this.#state.textContent = 'Switching on…'                        // until the worker answers: an earlier complaint must not stay
    if (this.#send({ radio: { key } }) === false) { this.#switch.checked = false; this.#state.textContent = 'No ride is running yet. Start one, then switch on again.' }
  }

  // The worker's word on how the link stands
  take(status) {
    this.#state.textContent = words(status); this.#state.className = linked(status) ? 'live' : ''
    this.#steps.hidden = linked(status)
    if (status && status.state === 'off') this.#switch.checked = false
    const on = linked(status)
    if (on !== this.#linked) { this.#linked = on; this.#changed?.(on) }
  }

  // A new ride: its worker's link is off
  reset() { this.#switch.checked = false; this.take(null) }
}
