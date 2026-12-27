// Where the suspension is in its travel, for the bar in the Suspension panel.

// used, sag, travel [m]: how far it is pushed in now, how far it sits pushed in at rest, and all the way to the stop.
// Returns the first two as parts of the travel, 0 (fully out) to 1 (on the stop), and whether it is on the stop
export function gauge({ used, sag, travel }) {
  const part = metres => Math.max(0, Math.min(1, metres / travel))
  return { used: part(used), rest: part(sag), stopped: used >= travel }
}
