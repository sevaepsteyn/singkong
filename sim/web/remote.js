// The state behind the App settings panel: what the wheel has said, what to ask it next, and whether it took a change.
// No page and no worker here, so that it can be tested alone. Times are seconds of the wheel's time.
import { SETTINGS, setting, action, opening, take, same } from './settings.js'

const AGAIN = 2                                      // unanswered questions are asked again after this long
const WAIT = 1.5                                     // how long the wheel has to say the new value: the slowest come with a status message
const AFTER_ALL = 1                                  // after an action that changes everything, wait this long before asking

export class Remote {
  known = {}                                         // what the wheel said last: { id: value }, and speedPassword
  #send; #asked = -Infinity; #changes = new Map()    // id: { value, time, refused }

  // send(commands): gives a list of commands to the wheel
  constructor(send) { this.#send = send }

  forget() { this.known = {}; this.#asked = -Infinity; this.#changes.clear() }

  // Messages from the wheel, as they came
  heard(messages) {
    for (const message of messages) Object.assign(this.known, take(message))
    for (const [id, change] of this.#changes) if (same(this.known[id], change.value)) this.#changes.delete(id)
  }

  // Call this with every picture of the ride. While the panel is open and the wheel is on, it asks for what is not known
  tick(time, { open, powered }) {
    if (!powered) { this.forget(); return }
    for (const change of this.#changes.values()) if (time - change.time > WAIT) change.refused = true
    if (!open || time - this.#asked < AGAIN) return
    const missing = new Set(SETTINGS.filter(s => this.known[s.id] === undefined).map(s => String(s.read ?? '')))
    if (!missing.size) return
    // 9B starts the status messages, which carry the settings that have no question of their own; 99 asks for the speed password
    const [status, password, ...questions] = opening()
    this.#asked = time
    this.#send([...missing.has('') ? [status] : [], ...this.known.speedPassword ? [] : [password], ...questions.filter(q => missing.has(String(q)))])
  }

  // A control was changed: send it, and ask the wheel what it has now
  set(id, value, time) {
    const one = setting(id), commands = one.write(value, this.known)
    this.#changes.set(id, { value, time, refused: !commands.length })
    if (commands.length) this.#send([...commands, ...one.read ? [one.read] : []])
  }

  // A button was pressed
  press(id, time) {
    const one = action(id)
    this.#send([one.bytes])
    if (one.again) { this.forget(); this.#asked = time + AFTER_ALL - AGAIN }
  }

  // How the last change of a setting stands: 'sent', 'refused', or nothing to say
  word(id) { const change = this.#changes.get(id); return !change ? '' : change.refused ? 'refused' : 'sent' }
  // The value to show: the one just chosen while it is on its way, else what the wheel said
  value(id) { const change = this.#changes.get(id); return change && !change.refused ? change.value : this.known[id] }
}
