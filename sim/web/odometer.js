// The odometer in the simulated chip's flash. KingSong's program has no command to set it (only the factory settings, which put it to 0), so
// a real wheel offers no such thing: wind() writes the record as somebody with a programmer on the board could. store.js reads it.
// The odometer's own place in flash, apart from the settings: two pairs of 2 KB pages, each pair with the same records of 20 bytes. A page
// starts with its state (0 in use, EEEE being filled); the last record counts. A record: the number 15, the metres, the
// energy, a word that stays 0, and a checksum of those 16 bytes (docs/controller/reference.md, "The odometer")
const PAIRS = [0x0803E000, 0x0803F000], PAGE = 0x800, RECORD = 20
export const FURTHEST = 999_999_000                  // the highest odometer this page sets, 999,999 km: made up; the program takes any number below 2^31 m

// The checksum of an odometer record (080161bc in 2.55; the one known as CRC-16/MODBUS)
export function crc16(bytes) {
  let c = 0xFFFF
  for (const byte of bytes) { c ^= byte; for (let k = 0; k < 8; k++) c = c & 1 ? c >>> 1 ^ 0xA001 : c >>> 1 }
  return c
}

// The last good odometer record in flash, 20 bytes, or null: then the program starts from 0
export function record(core) {
  for (const a of PAIRS) {
    const b = a + PAGE, filled = page => core.read16(page) === 0xEEEE && core.read32(page + RECORD) >>> 0 !== 0xFFFFFFFF
    const page = core.read16(a) === 0 ? filled(b) ? b : a : core.read16(b) === 0 ? filled(a) ? a : b : filled(a) ? a : filled(b) ? b : null
    let at = null
    if (page) for (let k = page + 4; k + RECORD <= page + PAGE && core.read16(k) !== 0xFFFF; k += RECORD) at = k
    if (at === null) continue
    const bytes = Array.from({ length: RECORD }, (_, i) => core.read8(at + i))
    if (crc16(bytes.slice(0, 16)) === (bytes[16] | bytes[17] << 8)) return bytes
  }
  return null
}

// Set the odometer to so many metres, in the flash of this board's chip. A running program holds its own copy and would write over it at
// the next stop, so it must be restarted at once. Returns whether it was done
export function wind(board, metres) {
  if (!Number.isInteger(metres) || metres < 0 || metres > FURTHEST) return false
  const { core } = board.machine, bytes = new Uint8Array(record(core) ?? [15, ...new Array(RECORD - 1).fill(0)]), view = new DataView(bytes.buffer)
  view.setUint32(4, metres, true); view.setUint16(16, crc16(bytes.subarray(0, 16)), true)
  // both pairs afresh: the first page in use with this one record, the second empty, as after the program has cleaned up
  for (const pair of PAIRS) { const pages = new Uint8Array(2 * PAGE).fill(0xFF); pages.set([0, 0]); pages.set(bytes, 4); core.load(pair, pages) }
  return true
}
