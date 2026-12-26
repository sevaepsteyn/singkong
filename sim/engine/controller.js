// The S16 Pro controller on the machine: KingSong's program, and what it needs from its chip in order to start.
// This is sim/controller.py again, for the machine: the two must say the same. Each entry of ANSWERS is a made-up hardware
// answer with the reason it is needed. They go away one by one as the chip's parts are modelled.

import { Machine } from './machine.js'
import { Registers } from './bus.js'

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

export const ANSWERS = { 0x40021000: clocksReady, 0x40021004: clockChosen, 0x4002200C: flashIdle, 0x40012408: calibrated, 0x40012808: calibrated, 0x40013008: spiReady }
export const EFFECTS = { 0x40022010: flashErase }

// Values after reset, from the chip's manual (RM0008): every pin is a floating input (4), except the debug pins PA13-15 and PB3-4.
// With these the pin settings can be read back: a pin the program never sets up keeps its 4
export const START = { 0x40010800: 0x44444444, 0x40010804: 0x88844444, 0x40010C00: 0x44484444, 0x40010C04: 0x44444444,
                       0x40011000: 0x44444444, 0x40011004: 0x44444444, 0x40011400: 0x44444444, 0x40011404: 0x44444444 }

// A machine with this controller program loaded and ready to start. `more` may add answers and effects, for a test.
// machine.registers is the block of plain registers that stands in for the chip's parts
export function controller(image, more = {}) {
  const machine = new Machine()
  const registers = machine.registers = new Registers({ answers: { ...ANSWERS, ...more.answers }, effects: { ...EFFECTS, ...more.effects }, start: START })
  registers.machine = machine
  machine.bus.add(0x40000000, 0x30000, registers)
  machine.bus.add(0x1FFFF000, 0x1000, new Registers())           // the chip's identity and flash size: all 0 here
  machine.load(BASE, image); machine.reset(BASE)
  return machine
}
