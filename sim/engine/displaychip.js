// The S16 Pro's display on a machine of its own: KingSong's display program, and the chip parts it uses, at the addresses of
// an STM32F103, which the chip is taken to be (docs/display/reference.md, "Chip wiring"). Around the chip: the four LED
// driver chips of the screen and the four light strips (leds.js), the supply pin, and the microphone as a level.
//
// The parts are the controller's, from the same manual (RM0008): clock control, flash, pins, four timers, a converter,
// a transfer controller and an SPI bus as a slave. Which request goes to which transfer channel is the manual's table 78.
// Three blocks stay plain registers that only keep what is written: the backup registers, the power control and the
// pin remap. No register has a made-up answer.
// The speed: the program sets the clocks for 64 MHz from the chip's own oscillator, and the machine is built for that.
// A stand-in for the voice chip listens on pins PA0 and PA1 (voicechip.js). Pins PA7 and PA8, which the program drives for a Find My
// module, lead nowhere: the S16 Pro has none (the owner's word). connect() joins the SPI wire to a controller board in a rig (rig.js).

import { Machine } from './machine.js'
import { Registers } from './bus.js'
import { Timer } from './timer.js'
import { Converter } from './converter.js'
import { Transfers } from './transfer.js'
import { Pins } from './pins.js'
import { Spi } from './spi.js'
import { Flash } from './flash.js'
import { Clocks } from './clocks.js'
import { Screen, StripDecoder } from './leds.js'
import { SpiWire } from './rig.js'
import { Display } from './display.js'
import { feeds } from './feed.js'
import { listen } from './voicechip.js'

export const BASE = 0x8004000                        // where the display program sits in the chip
export const HZ = 64_000_000                         // processor cycles a second, as the program sets the clocks
const CONVERTER_PERIOD = 6                           // the program sets the converter's clock to a sixth of the processor's
const MICROPHONE = 3                                 // the converter input (pin PA3) the microphone is on
const SUPPLY = 1                                     // pin PB1 switches the supply of the screen and the strips
// Values after reset, from the chip's manual: every pin a floating input, except the debug pins PA13-15 and PB3-4
const PINS_A_HIGH = 0x88844444, PINS_B_LOW = 0x44484444
// The plain blocks: backup registers, power control, pin remap
export const PLAIN = [[0x40006C00, 0x400], [0x40007000, 0x400], [0x40010000, 0x400]]

// A machine with this display program loaded and ready to start.
// machine.parts has the chip's parts by name. machine.registers is the plain blocks. machine.analog[n] is the level of
// converter input n, from 0 to 1: the microphone's is input 3, and rests at half (made up).
// machine.sound, if set, gives the microphone's level instead: sound(seconds of the chip's time), from 0 to 1 (microphone.js).
// machine.screen is the screen's four LED drivers; machine.strips the four light strips, as the wire sees them.
// machine.supply() tells whether the program has switched the screen's and strips' supply on.
// quick: the strip timers work ahead of the clock (feed.js), which changes no result; false keeps them to one clock event
// for each period, to compare with. machine.feeds is those feeds, or null.
export function display(image, { quick = true } = {}) {
  const machine = new Machine({ hz: HZ }), { bus, clock, system } = machine
  const registers = machine.registers = new Registers()
  registers.machine = machine
  for (const [first, size] of PLAIN) bus.add(first, size, registers)
  machine.analog = new Float64Array(18).fill(0.5)

  const clocks = new Clocks({ crystal: 0, slowCrystal: false })  // the program switches no crystal on; whether the board has one is not known
  const flash = new Flash({ clock, memory: machine.core, hz: HZ })
  // A write into flash is not a register: the clock is first brought to the instruction that makes it, so that the time
  // the write takes is counted from there and not from whatever clock event came last
  machine.core.flashGuard = (address, size, value) => { bus.before(); return flash.program(address, size, value) }
  const pinsA = new Pins({ high: PINS_A_HIGH }), pinsB = new Pins({ low: PINS_B_LOW })
  const transfers = new Transfers({ system, bus, irqs: [11, 12, 13, 14, 15, 16, 17] })
  machine.sound = null
  const converter = new Converter({ clock, system, irq: 18, input: (n, time) => n === MICROPHONE && machine.sound !== null ? machine.sound(time / HZ) : machine.analog[n], period: CONVERTER_PERIOD })
  const timer1 = new Timer({ clock, system, update: 25 })
  const timer2 = new Timer({ clock, system, update: 28, plain: true }), timer3 = new Timer({ clock, system, update: 29, plain: true })
  const timer6 = new Timer({ clock, system, update: 54, plain: true })
  const spi2 = new Spi({ clock, system, irq: 36, scale: 2 })
  bus.add(0x40021000, 0x400, clocks); bus.add(0x40022000, 0x400, flash)
  bus.add(0x40010800, 0x400, pinsA); bus.add(0x40010C00, 0x400, pinsB)
  // The two ports lie side by side. Setting and clearing their outputs needs no clock: only the screen, the strips' supply and
  // the outside look at them, and none of those has an event of its own
  if (quick) bus.still = { first: 0x40010800, size: 0x800, write: (o, value) => {
    const register = o & 0x3FF
    if (register !== 0x10 && register !== 0x14) return false
    const pins = o < 0x400 ? pinsA : pinsB
    pins.turn(register === 0x10 ? value : value << 16)
    return true
  } }
  bus.add(0x40020000, 0x400, transfers); bus.add(0x40012400, 0x400, converter)
  bus.add(0x40012C00, 0x400, timer1); bus.add(0x40000000, 0x400, timer2); bus.add(0x40000400, 0x400, timer3); bus.add(0x40001000, 0x400, timer6)
  bus.add(0x40003800, 0x400, spi2)

  // The chip's own wiring (manual, table 78): the converter asks transfer channel 1; timer 1's first compare channel asks
  // channel 2 and timer 3's asks channel 6; SPI 2 asks channel 4 to take a byte that came and channel 5 for one to send
  converter.transfer = () => transfers.request(1)
  timer1.ask = event => { if (event === 1) transfers.request(2) }
  timer3.ask = event => { if (event === 1) transfers.request(6) }
  spi2.ask = what => transfers.request(what === 'rx' ? 4 : 5)
  transfers.enabled = n => { if (n === 4 || n === 5) spi2.serve() }

  // The board. The screen's drivers hang on twelve pins; each strip on a timer output: strip 1 on timer 3's third,
  // strips 2 to 4 on timer 1's second to fourth. A strip sees one pulse for each period of its timer
  const screen = machine.screen = new Screen(), ports = { A: pinsA, B: pinsB }
  for (const [port, pin] of Screen.pins()) ports[port].watch(pin, level => screen.pin(port, pin, level))
  const strips = [0, 1, 2, 3].map(() => new StripDecoder())
  machine.core.regions = quick
  machine.feeds = quick ? feeds(machine, transfers, [[timer1, 2], [timer3, 6]], undefined, { converter, channel: 1 }) : null
  // The strips as they stand at the clock's time, or when the power went: a timer that works ahead is first brought up to it
  Object.defineProperty(machine, 'strips', { get() { const time = machine.offAt ?? clock.now; timer1.catchUp(time); timer3.catchUp(time); read1(); read3(); return strips } })
  const feed = (timer, outputs) => {
    // Periods that the timer worked out many at a time (timer.js, batch) are noted here, the compare values in use in each,
    // and read by the strips in long pieces: when the note is full, or before anything else happens to the timer
    let noted = new Uint8Array(8 * 1024), held = 0, start = 0, wide = 0                           // values noted; the first output they are for, from 0; values in a period
    const read = () => {
      if (held === 0) return
      const counts = timer.top + 1, ns = timer.divider * 1e9 / HZ, periods = held / wide
      held = 0
      for (const [output, strip] of outputs) strip.periods(noted, output - 1 - start, wide, periods, counts, ns)
    }
    timer.updated = () => {
      read()
      const counts = timer.top + 1, ns = timer.divider * 1e9 / HZ
      for (const [output, strip] of outputs) strip.period(timer.drives(output) ? timer.compare(output) : 0, counts, ns)
    }
    timer.batch = (values, first, bytes, at, each, periods) => {
      if (first !== start || each !== wide) { read(); start = first; wide = each }
      // An output that is not driven, or whose value the transfers do not bring or is no byte, is not worth a quick way: one period at a time
      if (!outputs.every(([output]) => timer.drives(output) && output - 1 >= first && output - 1 < first + each && values[output - 1] < 256)) {
        read()
        const counts = timer.top + 1, ns = timer.divider * 1e9 / HZ
        for (const [output, strip] of outputs) for (let j = 0; j < periods; j++) {
          const place = output - 1 - first
          strip.period(!timer.drives(output) ? 0 : j > 0 && place >= 0 && place < each ? bytes[at + (j - 1) * each + place] : values[output - 1], counts, ns)
        }
        return
      }
      if (held + periods * each > noted.length) { read(); if (periods * each > noted.length) noted = new Uint8Array(periods * each) }
      for (let i = 0; i < each; i++) noted[held++] = values[first + i]
      noted.set(bytes.subarray(at, at + (periods - 1) * each), held); held += (periods - 1) * each
    }
    timer.moved = read
    return read
  }
  const read3 = feed(timer3, [[3, strips[0]]]), read1 = feed(timer1, [[2, strips[1]], [3, strips[2]], [4, strips[3]]])
  machine.supply = () => (pinsB.mode(SUPPLY) & 3) !== 0 && pinsB.level(SUPPLY) === 1      // an output, and high
  machine.microphone = MICROPHONE
  machine.parts = { clocks, flash, pinsA, pinsB, transfers, converter, timer1, timer2, timer3, timer6, spi2 }
  machine.load(BASE, image); machine.reset(BASE)
  return machine
}

// Put a real display on a controller board's SPI bus 3 in a rig: the controller's select output D2 to the display's
// select input PB12. Both machines must be in the rig already, the controller's first. Returns the wire
export function connect(rig, board, machine) {
  const { spi3, pinsD } = board.machine.parts, { spi2, pinsB } = machine.parts
  return new SpiWire(rig, { machine: board.machine, spi: spi3, pins: pinsD, pin: 2 }, { machine, spi: spi2, pins: pinsB, pin: 12 })
}

// A real display for a board that is in a rig already: the display program in `image` on a machine of its own, added to
// the rig and joined to the board's wire. Returns what a page needs:
//   machine, wire   the display's machine and the SPI wire
//   heard           our display model (display.js), which only listens on the wire: it answers nothing
//   status          what the controller last told the display, as our model reads the message (display.js): for words, not dots
//   voice           the voice chip's stand-in on the display's pins: the last number it heard, and how many (voicechip.js)
//   picture()       { supply, rows, strips }: whether the program holds the supply pin on; the 16 rows of 16 dots the LED
//                   drivers show; the four strips' LEDs, 3 bytes each in the order green, red, blue. With the supply off
//                   everything is dark: that the pin switches the supply of the screen and the strips is likely, not known
// The display loses its power together with the controller (board.js): likely too, as nothing else is known to feed it
export function attach(rig, board, image, options) {
  const machine = rig.add(display(image, options)), wire = connect(rig, board, machine), heard = new Display(), voice = listen(machine)
  // The controller may be up to a whole call of rig.run() ahead when its power goes: the display first runs up to that moment
  board.follows.push({ cut() { rig.until(machine, rig.time(board.machine)); machine.cut() } })
  wire.select = level => heard.select(level)
  wire.watch = out => { heard.exchange(out) }
  return {
    machine, wire, heard, voice,
    get status() { return heard.status },
    picture() {
      const supply = !machine.off && machine.supply()
      return { supply, rows: supply ? machine.screen.rows() : new Array(16).fill(0), strips: machine.strips.map(s => supply ? s.shown.slice() : new Uint8Array(s.shown.length)) }
    },
  }
}
