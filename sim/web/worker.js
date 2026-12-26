// Runs a controller program in the browser, off the page's own thread: the chip, the board, the motor, the battery, the
// wheel and a rider. The page sends the controller file once, then the rider's lean; this sends back the state of the ride.
import { Board, factory } from '../engine/board.js'
import { Motor, Battery, S16 } from '../engine/motor.js'
import { Drive } from '../engine/drive.js'
import { Wheel, RIDDEN } from '../engine/wheel.js'

let board, wheel, drive, timer

// The state the 3D view draws
const state = () => ({ x: wheel.place[0], z: wheel.place[1], heading: wheel.heading, roll: wheel.roll, pitch: wheel.pitch, lean: wheel.lean,
  spin: wheel.position / wheel.radius, kmh: wheel.velocity * 3.6, torque: drive.torque, amps: drive.current, volts: drive.volts,
  driven: timer.drives(1) && timer.drives(2) && timer.drives(3), fallen: wheel.fallen, time: board.time })

// Keep the wheel's time in step with the clock on the wall, a fiftieth of a second at a time
function ride() {
  const began = performance.now(), from = board.time
  const turn = () => {
    const due = from + (performance.now() - began) / 1000
    let ran = 0
    while (board.time < due && ran < 3) { board.run(0.02); ran++ }                 // if the computer is too slow, the ride runs slow
    if (ran) postMessage({ state: state() })
    if (wheel.fallen) { postMessage({ say: 'The rider is down. Choose the file again for another ride.' }); return }
    if (board.machine.stopped) { postMessage({ say: `The chip stopped: ${board.machine.stopped}` }); return }
    setTimeout(turn, ran ? 0 : 4)
  }
  turn()
}

self.onmessage = ({ data }) => {
  if (data.firmware) {
    postMessage({ say: 'A new chip: the program calibrates its motion sensor and switches itself off. About ten seconds…', busy: true })
    const made = factory(data.firmware)
    postMessage({ say: 'Switching on…', busy: true })
    board = new Board(made.flash); wheel = new Wheel(RIDDEN); timer = board.machine.parts.timer1
    drive = new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel })
    wheel.held = true; board.button(true); board.run(1.5); board.button(false); board.run(2.5); wheel.held = false
    postMessage({ say: timer.drives(1) ? 'Riding. Lean with the arrow keys.' : 'The program did not start balancing.' })
    ride()
  } else if (wheel) {
    if (data.lean !== undefined) wheel.lean = data.lean
    if (data.tip !== undefined) wheel.tip = data.tip
  }
}
