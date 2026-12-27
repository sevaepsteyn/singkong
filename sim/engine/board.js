// The controller's board: KingSong's program on the chip, with what is around the chip on the board. So far: the motion
// sensor, the power button, the pin that holds the power on, the lift switch under the handle, the three Hall sensors of the
// motor, the charging port's two pins, the external flash, and the phone on the Bluetooth line. How each was found is in docs/controller/reference.md, "Board wiring".

import { controller, BASE } from './controller.js'
import { ExternalFlash, connect } from './extflash.js'

const HZ = 72_000_000
const RESERVE = 0.02 * HZ                             // how long the chip runs on after its supply is gone [cycles]: made up
const TIMER4_TOP = 0x4000082C, TIMER4_COMPARE4 = 0x40000840   // timer 4: its reload value and the compare value of output 4
const FLASH_END = 0x08040000                         // the program and its saved settings lie between BASE and here
// A made-up serial number that the programs accept: they want "KSSE6" and a digit from 1 to 9 at the start
export const SERIAL = 'KSSE6100000000001'

export class Board {
  // image: a controller file, or the flash of an earlier life from flash(). more: as for controller(); the sensor's kind.
  // more.external: the external flash's contents from an earlier life (board.external.contents()). Without it that chip is new,
  // all FF; null leaves it off the board
  constructor(image, { external, ...more } = {}) {
    this.machine = controller(image, { sensor: 'icm42688', ...more })
    this.external = external === null || !this.machine.parts.spi3 ? null : connect(this, new ExternalFlash({ clock: this.machine.clock, hz: HZ, contents: external }))
    this.sensor = this.machine.sensor
    this.analog = this.machine.analog
    this.analog[9] = 0.7                               // battery voltage: 79 V
    this.lifted(false); this.button(false)
    this.machine.parts.pinsA.watch(12, level => { if (level === 1) this.#fed = true; this.#supply() })
  }

  // What gives the controller its power, as far as KingSong's program shows (docs/controller/reference.md, "Switching on"):
  // the button while it is pressed, a charger while one is plugged in, and pin A12 while the program holds it high. The program
  // sets A12 half a second after the button is pressed and lets go of it at the end of switching off, with the motor off and the flash
  // written. That the power goes when none of the three is left is likely, not known: no board was looked at. When it goes the
  // chip runs on for a moment (RESERVE) and stops (machine.cut), and so do the boards fed with it (follows). To switch on again, make a new Board from flash().
  // A board that is made and run without any of the three is taken to have its power from elsewhere, as on a bench,
  // until the first of them comes
  // The battery's side of it: with no pack switched on (supply.js) the button and A12 hold nothing, only a charger does (made up)
  #pressed = false; #plugged = false; #fed = false; #supplied = true
  #ending = null                                     // the end of the capacitors' reserve, while the chip runs on it
  follows = []                                       // other machines that lose their power together with this one

  // Look whether the last of the three has gone, or one of them has come back.
  // The chip does not stop the instant the last of them goes: the supply's capacitors are taken to carry it for RESERVE
  // (made up: 20 ms; no board was measured). That matters for a long press from off: the program lets go of A12 while the button
  // is still held (2.1 s after the press in 2.55, between 3 and 5 s in 2.37 to 2.44) and takes it again 12 ms after the button's
  // release (run in all 20 versions). Without the reserve the wheel would come on and go off again
  #supply() {
    if (!this.#fed || this.machine.off) return
    const { clock } = this.machine
    if (this.#plugged || this.#supplied && (this.#pressed || this.powered)) {
      if (this.#ending) clock.cancel(this.#ending)     // it has power again, and the capacitors are full
      this.#ending = null
    } else this.#ending ??= clock.after(RESERVE, () => { this.machine.cut(); for (const machine of this.follows) machine.cut() }, true)
  }

  // Does the battery give power now?
  supplied(yes) { this.#supplied = yes; if (!yes) this.#fed = true; this.#supply() }

  // Has the chip lost its power?
  get off() { return this.machine.off }

  // Seconds since power-on
  get time() { return this.machine.clock.now / HZ }

  // Run the program for this many seconds of the wheel's time
  run(seconds) {
    const until = this.machine.clock.now + Math.round(seconds * HZ)
    while (this.machine.clock.now < until && !this.machine.stopped) this.machine.run(Math.max(1, Math.min(20_000, (until - this.machine.clock.now) >> 1)))
  }

  // The power button, on pin C13: high while pressed
  button(pressed) { this.machine.parts.pinsC.drive(13, pressed ? 1 : 0); this.#pressed = pressed; if (pressed) this.#fed = true; this.#supply() }

  // The switch under the handle, on pin A11: high while the wheel is lifted
  lifted(up) { this.machine.parts.pinsA.drive(11, up ? 1 : 0) }

  // A charger in the charging port: pin B12 is high while one is there (read in 2.55 at 08015a4c, and run)
  charger(plugged) { this.machine.parts.pinsB.drive(12, plugged ? 1 : 0); this.#plugged = plugged; if (plugged) this.#fed = true; this.#supply() }

  // Whether the program lets the charger's current through: it holds pin C1 high to stop it (run in 2.55; that the pin
  // switches the charging path is likely, not known)
  get charging() { return this.machine.parts.pinsC.level(1) === 0 }

  // The motor's three Hall sensors, on pins C6, C7 and C8
  hall(a, b, c) { const { pinsC } = this.machine.parts; pinsC.drive(6, a); pinsC.drive(7, b); pinsC.drive(8, c) }

  // The headlight's brightness, from 0 to 1: the part of the time the fourth output of timer 4 (pin B9) is on. The timer
  // itself is not modelled; this is the compare value the program wrote, against the timer's top
  get headlight() {
    const { registers } = this.machine, top = registers.word(TIMER4_TOP) & 0xFFFF
    return top ? Math.min(1, (registers.word(TIMER4_COMPARE4) & 0xFFFF) / top) : 0
  }

  // The light sensor on converter input 15 (pin C5): level from 0 to 1 of the reference voltage. Low is dark to the program
  daylight(level) { this.analog[15] = level }

  // Whether the program holds the power on, with pin A12
  get powered() { return this.machine.parts.pinsA.level(12) === 1 }

  // Bytes from the phone, on the Bluetooth line. Nobody hears them while the chip has no power
  phone(bytes) { if (!this.off) this.machine.parts.serial1.feed(bytes) }

  // Give the wheel a serial number, as KingSong's app does: command 61, with the last three characters after the command
  serial(text) {
    const codes = [...text].map(c => c.charCodeAt(0))
    this.phone([0xAA, 0x55, ...codes.slice(0, 14), 0x61, ...codes.slice(14, 17)])
  }

  // A copy of the chip's flash, program and saved settings, to start another life from
  flash() {
    const bytes = new Uint8Array(FLASH_END - BASE), core = this.machine.core
    for (let i = 0; i < bytes.length; i++) bytes[i] = core.read8(BASE + i)
    return bytes
  }
}

// What a new chip goes through before the wheel can be ridden: at the first power-on the program calibrates its motion
// sensor, saves that and switches itself off. Switched on again, it is given a serial number, which it saves.
// Returns the flash after that, and what happened: held (it held its own power), off (seconds until it let go)
export function factory(image, more = {}) {
  const first = new Board(image, more)
  first.hall(1, 0, 1)
  first.button(true); first.run(1.5); first.button(false)
  const held = first.powered
  while (first.powered && first.time < 15) first.run(0.05)
  const off = first.time
  const second = new Board(first.flash(), more)
  second.hall(1, 0, 1)
  second.button(true); second.run(1.5); second.button(false); second.run(0.5)
  second.serial(more.serial ?? SERIAL); second.run(1.5)
  return { flash: second.flash(), held, off }
}
