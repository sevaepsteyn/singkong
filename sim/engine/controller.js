// The S16 Pro controller on the machine: KingSong's program, and what it needs from its chip in order to start.
// The chip's parts that are modelled sit at their addresses: the motor timer, the two converters and the two transfer
// controllers. Plain registers stand in for the rest, with the made-up answers of ANSWERS, each with the reason it is needed.
// They go away one by one as parts are modelled. sim/controller.py has the same answers for the probe, which models no part.

import { Machine } from './machine.js'
import { Registers } from './bus.js'
import { Timer } from './timer.js'
import { Converter } from './converter.js'
import { Transfers } from './transfer.js'

export const BASE = 0x8008000                        // where the controller program sits in the chip
const FLASH_ADDRESS = 0x40022014, PAGE = 0x800

// Clock control: every clock source that is switched on reports "ready" at once (bits 0, 16, 24 -> bits 1, 17, 25)
const clocksReady = value => value | (value & 0x01010001) << 1

// Clock choice: the chip runs from the clock that was chosen (bits 0-1 -> bits 2-3)
const clockChosen = value => value & ~0xC | (value & 3) << 2

// Flash status: never busy and no errors. As a plain register it would keep the "clear the flags" value the program writes, which reads as busy
const flashIdle = () => 0

// Converter control: calibration and its reset (bits 2 and 3) are finished as soon as they are asked for
const calibrated = value => value & ~0xC

// Flash control: "start" (bit 6) with "erase page" (bit 1) blanks the 2,048-byte page named in the address register.
// Writing to flash needs no help here: flash is plain memory in the processor core. A real chip can only turn 1 bits into 0
const flashErase = (value, machine) => {
  if ((value & 0x42) === 0x42) machine.load((machine.registers.word(FLASH_ADDRESS) & ~(PAGE - 1)) >>> 0, new Uint8Array(PAGE).fill(0xFF))
}

// SPI status: always ready to send (bit 1) and always holding a received byte (bit 0). The byte itself reads as 0: no sensor is modelled
const spiReady = value => value | 3

export const ANSWERS = { 0x40021000: clocksReady, 0x40021004: clockChosen, 0x4002200C: flashIdle, 0x40013008: spiReady }
export const PLAIN_ANSWERS = { ...ANSWERS, 0x40012408: calibrated, 0x40012808: calibrated }     // needed when the converters are plain registers too
export const EFFECTS = { 0x40022010: flashErase }

// Values after reset, from the chip's manual (RM0008): every pin is a floating input (4), except the debug pins PA13-15 and PB3-4.
// With these the pin settings can be read back: a pin the program never sets up keeps its 4
export const START = { 0x40010800: 0x44444444, 0x40010804: 0x88844444, 0x40010C00: 0x44484444, 0x40010C04: 0x44444444,
                       0x40011000: 0x44444444, 0x40011004: 0x44444444, 0x40011400: 0x44444444, 0x40011404: 0x44444444 }

// The converters' clock: KingSong sets it to a sixth of the processor's (clock set-up register, bits 14-15 = 2)
const CONVERTER_PERIOD = 6

// A machine with this controller program loaded and ready to start.
//   more.answers, more.effects: added to the made-up ones, for a test
//   more.plain: model no part of the chip, as the probe does
// machine.registers is the block of plain registers. machine.parts has the modelled parts by name.
// machine.analog[n] is the level of converter input n, from 0 (0 V) to 1 (the reference voltage): all start at half
export function controller(image, more = {}) {
  const machine = new Machine(), { bus, clock, system } = machine
  const registers = machine.registers = new Registers({ answers: { ...(more.plain ? PLAIN_ANSWERS : ANSWERS), ...more.answers }, effects: { ...EFFECTS, ...more.effects }, start: START })
  registers.machine = machine
  bus.rest(0x40000000, 0x30000, registers)
  bus.add(0x1FFFF000, 0x1000, new Registers())                   // the chip's identity and flash size: all 0 here
  machine.analog = new Float64Array(18).fill(0.5)
  machine.parts = {}
  if (!more.plain) {
    const input = n => machine.analog[n]
    const timer1 = new Timer({ clock, system, update: 25 })
    const converter1 = new Converter({ clock, system, irq: 18, input, period: CONVERTER_PERIOD })
    const converter2 = new Converter({ clock, system, irq: 18, input, period: CONVERTER_PERIOD })
    const transfers1 = new Transfers({ system, bus, irqs: [11, 12, 13, 14, 15, 16, 17] })
    const transfers2 = new Transfers({ system, bus, irqs: [56, 57, 58, 59, 59] })
    bus.add(0x40012C00, 0x400, timer1); bus.add(0x40012400, 0x400, converter1); bus.add(0x40012800, 0x400, converter2)
    bus.add(0x40020000, 0x400, transfers1); bus.add(0x40020400, 0x400, transfers2)
    // The chip's own wiring: timer 1's trigger output and its fourth compare output go to both converters, as trigger sources
    // 0 and 1 of their second list. Converter 1 uses channel 1 of the first transfer controller
    timer1.trigger = () => { converter1.external(0); converter2.external(0) }
    timer1.watch(4, () => { converter1.external(1); converter2.external(1) })
    converter1.transfer = () => transfers1.request(1)
    machine.parts = { timer1, converter1, converter2, transfers1, transfers2 }
  }
  machine.load(BASE, image); machine.reset(BASE)
  return machine
}
