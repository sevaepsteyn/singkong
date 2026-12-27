// What KingSong's program keeps in the external flash, read back: the ride log and the event log. The layout is read in
// controller 2.55 (docs/controller/reference.md, "The external flash"); all 20 versions write the same.
// Each log is a ring of 32,768 places of 64 bytes. A place is used if its first four bytes are not FF. Numbers have
// their low byte first. Times are seconds since 1970 by the wheel's own clock, which a phone sets.

export const PLACES = 0x8000, RECORD = 64
export const EVENTS = 0x000000, EVENT_MARK = 0x200000, RIDES = 0x400000, RIDE_MARK = 0x600000

// What each kind of event is, by the code that asks for it. The number of the matching warning on the screen is in brackets
export const KINDS = {
  0x00: 'The state, kept every 0.42 s and written after a motor cut-off or a loss of supply', 0x01: 'Switched on', 0x03: 'Headlight changed with the button',
  0x04: 'Started balancing', 0x05: 'Motor position sensor (1, 17)', 0x06: 'Battery almost empty (29)', 0x07: 'Voltage too high (31)',
  0x08: 'Spinning freely (19)', 0x09: 'Too much battery current (20)', 0x0A: 'Too much motor load (18)', 0x0B: 'Motor electronics too hot (22)',
  0x0C: 'Electronics fault (5, 6)', 0x0D: 'Motion sensor (7)', 0x0E: 'Battery warning (26)', 0x0F: 'Low battery lowers the speed limit',
  0xE0: 'Motor cut off', 0xE1: 'Forced tilt-back', 0xEF: 'Supply below 57 V', 0xF0: 'Switched off',
}

// The used places of a log, oldest first. A full ring has an erased part, and its oldest record is the first one after that
function used(chip, base) {
  const found = []
  for (let slot = 0; slot < PLACES; slot++) {
    const at = base + slot * RECORD
    if (chip.blank(at >> 16)) { slot |= 0x3FF; continue }                         // 1,024 places to a block
    if ((chip.at(at) & chip.at(at + 1) & chip.at(at + 2) & chip.at(at + 3)) !== 0xFF) found.push(slot)
  }
  const wrapped = found[0] === 0 && found.at(-1) === PLACES - 1
  const first = wrapped ? found.findIndex((slot, i) => i && found[i - 1] !== slot - 1) : 0
  return first > 0 ? [...found.slice(first), ...found.slice(0, first)] : found
}

// The records of one log, each through read(view, slot)
const log = (chip, base, read) => used(chip, base).map(slot => {
  const bytes = new Uint8Array(RECORD)
  for (let i = 0; i < RECORD; i++) bytes[i] = chip.at(base + slot * RECORD + i)
  return read(new DataView(bytes.buffer), slot)
})

// The ride log: one record for each switch-off. Speeds in km/h, distances in km (the odometer in metres), voltages in V, currents in A,
// temperatures in degrees Celsius, power in W and energy in Wh (likely: see the reference)
export const rides = chip => log(chip, RIDES, (d, slot) => ({
  slot, end: d.getUint32(4, true), kind: d.getUint8(8), start: d.getUint32(9, true),
  volts: { start: d.getUint8(13), end: d.getUint8(14), lowest: d.getUint8(32), highest: d.getUint8(33) },
  electronics: { start: d.getInt8(15), highest: d.getInt8(16) }, power: d.getUint16(18, true), fastest: d.getUint8(20), average: d.getUint8(21), amps: d.getUint8(22),
  odometer: d.getUint32(23, true), trip: d.getUint16(27, true) / 10, energy: { net: d.getUint16(29, true), used: d.getUint16(36, true), back: d.getUint16(38, true) },
  motor: d.getInt8(34), battery: d.getInt8(35),
}))

// The event log: the state at each event. drive is in percent of full, angles in degrees; phase is the motor current in the program's own
// unit, likely about 0.035 A; the three states are the program's own numbers
export const events = chip => log(chip, EVENTS, (d, slot) => ({
  slot, time: d.getUint32(4, true), kind: d.getUint8(8), power: d.getUint8(9), motion: d.getUint8(10), motor: d.getUint8(11), warnings: d.getUint32(13, true),
  volts: d.getUint16(18, true) / 100, amps: d.getInt16(20, true) / 100, kmh: d.getInt16(22, true) / 10, drive: d.getUint16(24, true) / 300,
  phase: d.getInt16(26, true), roll: d.getInt16(28, true) / 10, pitch: d.getInt16(30, true) / 10,
  electronics: d.getInt8(34), motorTemperature: d.getInt8(35), hallErrors: d.getUint8(38),
}))
