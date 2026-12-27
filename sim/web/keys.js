// How the keys move the rider's lean, apart from the page so that it can be tested. The figures are made up for the feel
// of the keys: a held key leans the rider further, up to a limit; let go, the rider comes back upright, as a rider does
// who stops pushing; Space stands the rider upright quickly.

export const LEAN = 10, TIP = 40                    // how far the keys lean the rider: forward and back, and to the side [degrees]
const PUSH = 12, TURN = 50                          // how fast a held key leans the rider [degrees a second]
const BACK = 3, SIDE = 4, UPRIGHT = 20              // how fast the lean dies away: let go, to the side, with Space [1/s]
const NONE = 0.02                                   // a lean smaller than this is none [degrees]

// The lean after `seconds` with these keys held. at: { lean, tip } in degrees; keys: { ahead, side } each -1, 0 or 1,
// and upright for Space
export function leaned(at, keys, seconds) {
  if (!(seconds > 0)) return { lean: at.lean, tip: at.tip }
  const within = (value, limit) => Math.max(-limit, Math.min(limit, value))
  const fade = (value, rate) => { const left = value * Math.exp(-seconds * rate); return Math.abs(left) < NONE ? 0 : left }
  if (keys.upright) return { lean: fade(at.lean, UPRIGHT), tip: fade(at.tip, UPRIGHT) }
  return { lean: keys.ahead ? within(at.lean + keys.ahead * PUSH * seconds, LEAN) : fade(at.lean, BACK),
    tip: keys.side ? within(at.tip + keys.side * TURN * seconds, TIP) : fade(at.tip, SIDE) }
}
