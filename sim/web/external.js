// What lies in the external flash, for its card in the Architecture panel: how full each block is and the records of its two logs,
// read by engine/ridelog.js. It only looks. The worker calls it while the card is open; externalview.js draws it.
import { rides, events, EVENTS, EVENT_MARK, RIDES, RIDE_MARK, RECORD } from '../engine/ridelog.js'

export const BLOCK = 0x10000                         // the chip is erased in blocks of 64 KB: one square each in the card's map
const RIDES_SHOWN = 50, EVENTS_SHOWN = 60            // the newest of each log that are sent to the page

// The parts of the chip in order, as the program uses them (docs/controller/reference.md, "The external flash")
export const parts = size => {
  const list = [
    { id: 'events', first: EVENTS, name: 'Event log', what: 'What happened and the state of the wheel at that moment: switched on, started balancing, warnings, a motor cut-off, switched off. Room for 32,768 records.' },
    { id: 'mark', first: EVENT_MARK, name: 'Mark of the event log', what: 'Four bytes, written only when a phone has the log cleared. The program never reads them.' },
    { id: 'free', first: EVENT_MARK + BLOCK, name: 'Not used', what: '' },
    { id: 'rides', first: RIDES, name: 'Ride log', what: 'One record for each time the wheel was switched off with its button or by itself. Room for 32,768.' },
    { id: 'mark2', first: RIDE_MARK, name: 'Mark of the ride log', what: 'The same for this log.' },
    { id: 'free2', first: RIDE_MARK + BLOCK, name: 'Not used', what: '' },
  ]
  return list.map((part, i) => ({ ...part, size: (list[i + 1]?.first ?? size) - part.first }))
}

// What the card shows of a chip (engine/extflash.js). counts: its totals in this ride, as counters.js has them
export function look(chip, counts) {
  const used = new Array(chip.size / BLOCK).fill(0), log = { rides: rides(chip), events: events(chip) }
  for (const [name, base] of [['rides', RIDES], ['events', EVENTS]]) for (const { slot } of log[name]) used[(base + slot * RECORD) / BLOCK | 0] += RECORD
  for (const mark of [EVENT_MARK, RIDE_MARK]) if (!chip.blank(mark / BLOCK)) used[mark / BLOCK] += 4
  // the records of kind 0 are the state every 0.42 s before a cut-off: counted, not listed
  const told = log.events.filter(e => e.kind)
  return { kind: 'external', size: chip.size, used, busy: chip.busy, map: parts(chip.size), totals: { rides: log.rides.length, events: told.length, states: log.events.length - told.length },
    rides: log.rides.slice(-RIDES_SHOWN).reverse(), events: told.slice(-EVENTS_SHOWN).reverse(),
    counts: { reads: counts.externalReads, programs: counts.externalPrograms, erases: counts.externalErases } }
}
