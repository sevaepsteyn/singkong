// What the last bump or jump on the dirt road did, as rows of the Suspension panel: [name, text(state), warn(state)], from the
// `obstacle` that the worker sends (engine/dirt.js: kind, size, kmh, air, far, down, used, hits, knees, thrown) and `air`, the time off the ground now.

const NONE = '…'

// The rows, for a suspension with this much travel [m]
export const obstacleRows = travel => {
  const row = (name, text, warn = () => false) => [name, s => s.obstacle ? text(s.obstacle) : NONE, s => Boolean(s.obstacle) && warn(s.obstacle)]
  return [
    ['On the dirt road', s => s.air > 0 ? 'in the air' : s.obstacle ? `${s.obstacle.kind} of ${(s.obstacle.size * 100).toFixed(0)} cm, at ${Math.abs(s.obstacle.kmh).toFixed(0)} km/h` : 'nothing yet', s => s.air > 0],
    row('In the air there', o => o.air ? `${o.air.toFixed(2)} s, ${o.far.toFixed(1)} m` : 'not at all'),
    row('Came down at', o => o.air ? `${o.down.toFixed(1)} m/s` : 'not in the air'),
    row('Travel used there', o => `${(o.used * 1000).toFixed(0)} mm, ${Math.floor(o.used / travel * 100 + 1e-9)} %${o.hits ? ': hit the stop' : ''}`, o => o.hits > 0),
    row('Knees bent there', o => `${(o.knees * 100).toFixed(0)} cm`),
    row('The rider', o => o.thrown ? 'thrown off: the knees were bent right through' : 'stayed on', o => o.thrown),
  ]
}
