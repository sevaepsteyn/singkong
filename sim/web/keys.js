// How the keys move the rider's lean, apart from the page so that it can be tested. The figures are made up for the feel
// of the keys: a held key leans the rider further forward or back, up to a limit, and the lean stays when the key is let go
// (the owner's choice: a speed can be held without holding a key); the lean to the side dies away; Space stands the rider upright quickly.

export const LEAN = 10, TIP = 40                    // how far the keys lean the rider: forward and back, and to the side [degrees]
// With Shift held the same keys go much further and faster, past what the wheel can hold: for trying a rider's mistakes (the owner's wish)
export const FAR = { lean: 35, tip: 75, tap: 3, quick: 2 }
export const TAP = 1                                // how far one press leans the rider forward or back at once, however short [degrees]
const PUSH = 12, TURN = 50                          // how fast a held key leans the rider [degrees a second]
const SIDE = 4, UPRIGHT = 20                        // how fast the lean dies away: to the side, and all of it with Space [1/s]
const NONE = 0.02                                   // a lean smaller than this is none [degrees]

// The lean after `presses` new presses of the forward key (less those of the back key): a press shorter than a frame still counts
export const tapped = (at, presses, far = false) => ({ lean: moved(at.lean, presses * (far ? FAR.tap : TAP), far ? FAR.lean : LEAN), tip: at.tip })

// A lean changed by `by`, kept within the limit. A lean that is already past it, from a press with Shift, is not pulled back by a
// press without: it only cannot grow
function moved(from, by, limit) {
  const to = from + by
  return Math.abs(to) <= limit || Math.abs(to) <= Math.abs(from) ? to : Math.sign(to) * Math.max(limit, Math.min(Math.abs(from), Math.abs(to)))
}

// The lean after `seconds` with these keys held. at: { lean, tip } in degrees; keys: { ahead, side } each -1, 0 or 1,
// upright for Space, and far for Shift: further and faster
export function leaned(at, keys, seconds) {
  if (!(seconds > 0)) return { lean: at.lean, tip: at.tip }
  const quick = keys.far ? FAR.quick : 1
  const fade = (value, rate) => { const left = value * Math.exp(-seconds * rate); return Math.abs(left) < NONE ? 0 : left }
  if (keys.upright) return { lean: fade(at.lean, UPRIGHT), tip: fade(at.tip, UPRIGHT) }
  return { lean: keys.ahead ? moved(at.lean, keys.ahead * PUSH * quick * seconds, keys.far ? FAR.lean : LEAN) : at.lean,
    tip: keys.side ? moved(at.tip, keys.side * TURN * quick * seconds, keys.far ? FAR.tip : TIP) : fade(at.tip, SIDE) }
}
