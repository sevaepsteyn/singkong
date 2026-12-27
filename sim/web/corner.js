// The button beside the lift switch, in the corner and in the Controls panel: what it offers depends on how the wheel stands.
// Reset after a fall, when the chip has stopped, or when the wheel is off and neither parked nor held; Stand it up on the stand or on the way there;
// Park while the program balances it, slower than a walk: then the worker stops the wheel and holds the lift switch for the rider.

export const WALK = 3                                // faster than this [km/h] nobody parks: the same limit as for stepping off (worker.js)

// state: what the worker posts. Returns the button's words, the message to send ('stand' or 'park'), whether it is greyed, and why
export function offered(state) {
  // the chip has stopped for good: only a new one helps, but with the charger's cable in the wheel is not stood up
  if (state.halted) return { label: 'Reset', act: 'stand', off: Boolean(state.plugged), title: state.plugged ? 'Take the charger out first' : 'Stand the wheel up with a new chip, switched on, as at the start of a ride' }
  if (state.fallen || (!state.powered && !state.parked && !state.held)) return { label: 'Reset', act: 'stand', off: false, title: 'Stand the wheel up again, switched on, as at the start of a ride (Space)' }
  if (state.parked || !state.driven) return { label: 'Stand it up', act: 'stand', off: false, title: 'Stand the wheel up (Space)' }
  const fast = Math.abs(state.kmh) >= WALK
  return { label: 'Park', act: 'park', off: fast || Boolean(state.held), title: fast ? `Slow down below ${WALK} km/h to park` : 'Stop, step off and put the wheel on its stand: the lift switch is held for you' }
}
