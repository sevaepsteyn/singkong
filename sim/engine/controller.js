// The S16 Pro controller on the machine: KingSong's program, and what it needs from its chip in order to start.
// The chip's parts that are modelled sit at their addresses: the motor timer, the two converters, the two transfer
// controllers, the pins, the three serial lines, the SPI bus, the watchdog, flash and the Hall timer. Plain registers stand in for the rest, with the made-up answers of ANSWERS, each with the reason it is needed.
// They go away one by one as parts are modelled. sim/controller.py has the same answers for the probe, which models no part.

import { Machine } from './machine.js'
import { Registers } from './bus.js'
import { Timer } from './timer.js'
import { Converter } from './converter.js'
import { Transfers } from './transfer.js'
import { Pins } from './pins.js'
import { Serial } from './serial.js'
import { Spi } from './spi.js'
import { Watchdog } from './watchdog.js'
import { Flash } from './flash.js'
import { MotionSensor } from './sensor.js'
import { Clocks, Calendar } from './clocks.js'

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

export const ANSWERS = { 0x40021000: clocksReady, 0x40021004: clockChosen }
// Needed as well when flash, the converters and the SPI bus are plain registers too
export const PLAIN_ANSWERS = { ...ANSWERS, 0x4002200C: flashIdle, 0x40012408: calibrated, 0x40012808: calibrated, 0x40013008: spiReady }
export const EFFECTS = {}
export const PLAIN_EFFECTS = { 0x40022010: flashErase }

// Values after reset, from the chip's manual (RM0008): every pin is a floating input (4), except the debug pins PA13-15 and PB3-4.
// With these the pin settings can be read back: a pin the program never sets up keeps its 4
export const START = { 0x40010800: 0x44444444, 0x40010804: 0x88844444, 0x40010C00: 0x44484444, 0x40010C04: 0x44444444,
                       0x40011000: 0x44444444, 0x40011004: 0x44444444, 0x40011400: 0x44444444, 0x40011404: 0x44444444 }

// The converters' clock: KingSong sets it to a sixth of the processor's (clock set-up register, bits 14-15 = 2)
const CONVERTER_PERIOD = 6
const HZ = 72_000_000                                // processor cycles a second, if the board's crystal is 8 MHz

// A machine with this controller program loaded and ready to start.
//   more.answers, more.effects: added to the made-up ones, for a test
//   more.plain: model no part of the chip, as the probe does
//   more.slowCrystal: false for a board without the 32,768 Hz crystal
//   more.sensor: the kind of motion sensor on the board, 'icm42688' or 'mpu6500'. Without it there is none: machine.sensor is null
// machine.registers is the block of plain registers. machine.parts has the modelled parts by name.
// machine.analog[n] is the level of converter input n, from 0 (0 V) to 1 (the reference voltage): all start at half
export function controller(image, more = {}) {
  const machine = new Machine(), { bus, clock, system } = machine
  const registers = machine.registers = new Registers({ answers: { ...(more.plain ? PLAIN_ANSWERS : {}), ...more.answers }, effects: { ...(more.plain ? PLAIN_EFFECTS : EFFECTS), ...more.effects }, start: START })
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
    // The pins: ports A to D, with the debug pins as they are after reset
    const pinsA = new Pins({ high: START[0x40010804] }), pinsB = new Pins({ low: START[0x40010C00] }), pinsC = new Pins(), pinsD = new Pins()
    bus.add(0x40010800, 0x400, pinsA); bus.add(0x40010C00, 0x400, pinsB); bus.add(0x40011000, 0x400, pinsC); bus.add(0x40011400, 0x400, pinsD)
    // The serial lines. 1 is on the full-speed bus, 3 and 4 on the half-speed one. Each sends and receives through its own
    // transfer channels (manual, tables 78 and 79), and is offered a byte to send when its channel is switched on
    const serial1 = new Serial({ clock, system, irq: 37, scale: 1 }), serial3 = new Serial({ clock, system, irq: 39, scale: 2 }), serial4 = new Serial({ clock, system, irq: 52, scale: 2 })
    bus.add(0x40013800, 0x400, serial1); bus.add(0x40004800, 0x400, serial3); bus.add(0x40004C00, 0x400, serial4)
    serial1.transferOut = () => transfers1.request(4); serial1.transferIn = () => transfers1.request(5)
    serial3.transferOut = () => transfers1.request(2); serial3.transferIn = () => transfers1.request(3)
    serial4.transferOut = () => transfers2.request(5); serial4.transferIn = () => transfers2.request(3)
    transfers1.enabled = n => { if (n === 4) serial1.offer(); if (n === 2) serial3.offer() }
    transfers2.enabled = n => { if (n === 5) serial4.offer() }
    const spi1 = new Spi({ clock, system, irq: 35, scale: 1 })
    bus.add(0x40013000, 0x400, spi1)
    // SPI bus 3, on the half-speed bus: the display, and the external flash, which the board adds (extflash.js)
    const spi3 = new Spi({ clock, system, irq: 51, scale: 2 })
    bus.add(0x40003C00, 0x400, spi3)
    const watchdog = new Watchdog({ clock, hz: HZ })
    bus.add(0x40003000, 0x400, watchdog)
    watchdog.expired = () => machine.stop('watchdog')
    // Flash: the core hands its writes to flash addresses to the controller. Such a write is not a register: the clock is
    // first brought to the instruction that makes it, so that the time the write takes is counted from there and not from
    // whatever clock event came last
    const flash = new Flash({ clock, memory: machine.core, hz: HZ })
    bus.add(0x40022000, 0x400, flash)
    machine.core.flashGuard = (address, size, value) => { bus.before(); return flash.program(address, size, value) }
    // Timer 3 follows the Hall sensors on pins C6, C7 and C8: any change on one of them is a change on its trigger input
    const timer3 = new Timer({ clock, system, update: 29, plain: true })
    bus.add(0x40000400, 0x400, timer3)
    for (const pin of [6, 7, 8]) pinsC.sense(pin, () => timer3.edge())
    // Clock control and the real-time clock. The board's crystals are taken to be 8 MHz and 32,768 Hz (see docs/simulator.md)
    const clocks = new Clocks({ crystal: 8_000_000, slowCrystal: more.slowCrystal ?? true })
    const calendar = new Calendar({ clock, system, irq: 3, hz: HZ, source: () => clocks.calendarHz() })
    clocks.changed = () => calendar.retime()
    bus.add(0x40021000, 0x400, clocks); bus.add(0x40002800, 0x400, calendar)
    // Timer 5 gives the program its regular beat
    const timer5 = new Timer({ clock, system, update: 50, plain: true })
    bus.add(0x40000C00, 0x400, timer5)
    // The board: the motion sensor is on SPI bus 1, selected by pin A4
    machine.sensor = more.sensor ? new MotionSensor({ kind: more.sensor }) : null
    if (machine.sensor) { spi1.exchange = byte => machine.sensor.exchange(byte); pinsA.watch(4, level => machine.sensor.select(level)) }
    machine.parts = { clocks, calendar, timer1, timer3, timer5, converter1, converter2, transfers1, transfers2, pinsA, pinsB, pinsC, pinsD, serial1, serial3, serial4, spi1, spi3, watchdog, flash }
  }
  machine.load(BASE, image); machine.reset(BASE)
  return machine
}
