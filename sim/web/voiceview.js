// What the voice chip's card shows under its numbers: how a number gets there, and the numbers whose use is known (sound.js).
import { NUMBERS } from './sound.js'

const HOW = [
  "Wired to pins A0 and A1 of the display's chip. The controller's firmware picks a number and puts it into one message to the display. The display firmware sends it on as pulses: A1 high, then A0 high three times for 2 ms times the number, as long between, then A1 low.",
  'With the emulated display there are no such pins, and the number is taken from the message.',
]
const KNOWN = { run: 'Run', part: 'Run in part', read: 'Read' }

// home: the document that makes the elements
export function numbers(home) {
  const add = (parent, name, kind, text = '') => { const element = home.createElement(name); element.className = kind; element.textContent = text; parent.append(element); return element }
  const root = home.createElement('div'); root.className = 'voices'
  for (const text of HOW) add(root, 'p', '', text)
  const table = add(root, 'table', ''), head = add(add(table, 'thead', ''), 'tr', ''), body = add(table, 'tbody', '')
  for (const text of ['No.', 'Sent when', 'Known']) add(head, 'th', '', text)
  for (const [number, { when, known }] of Object.entries(NUMBERS)) { const row = add(body, 'tr', ''); for (const text of [number, when, KNOWN[known]]) add(row, 'td', '', text) }
  add(root, 'p', 'legend', "Run: the controller's program sent it for this in the simulator; in part: only for charging faults (10) and the speed alarm (11). Read: only read in its code. The app uses 17 to 20 for volume and track keys, and can choose another number for an event. The words spoken are not known.")
  return root
}
