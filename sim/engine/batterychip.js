// A battery pack's computer on a machine of its own: KingSong's battery program and the parts of its chip that the program uses,
// at the addresses of a CMSemicon BAT32G157, which the chip is taken to be (likely: docs/bms/chips.md, "Microcontroller").
// No manual for that chip was found. The parts (bat32-*.js) follow the user manual of its sister chips BAT32A239 and BAT32A279
// (docs/sources.md [140]) where the BAT32G157's own register list ([60]) has the same registers at the same places. What no document says is
// marked "made up" in each part.
// Plain registers, which only keep what is written: clock control, the reset cause, the noise filters, the choice of which
// pins a serial line uses. The speed is 48 MHz, which the program works out for itself from an option byte in flash and which its
// 1 ms tick needs; it is given here, not worked out from the clock registers.
// Around the chip there is nothing yet: every pin that the program does not drive reads as its pull-up says, unless
// machine.parts.pins.drive() is used, and every converter input reads half of its range.

import { Machine } from './machine.js'
import { Registers } from './bus.js'
import { Interrupts } from './bat32-interrupts.js'
import { Flash, DataFlash } from './bat32-flash.js'
import { Pins } from './bat32-pins.js'
import { Serial } from './bat32-serial.js'
import { Transfers } from './bat32-transfer.js'
import { Converter } from './bat32-converter.js'
import { Timer } from './bat32-timer.js'
import { Watchdog } from './bat32-watchdog.js'
import { Idle } from './bat32-idle.js'

export const BASE = 0x08003000, BOOT = 0x08000000   // where the battery program and its bootloader sit
export const HZ = 48_000_000
const OPTION = 0x080000C0                            // the option byte that sets the watchdog
const DATA = 0x08500000
// Interrupt sources by number, from the register list [60]
export const SOURCES = { st0: 7, sr0: 8, sre0: 9, st1: 10, sr1: 11, sre1: 12, adc: 22, timer: [27, 28, 29, 30, 59, 60, 61, 62] }
// The plain blocks: clock control twice, the choice of the oscillator's speed, noise filters, pin choice
const PLAIN = [[0x40020400, 0x40], [0x40020800, 0x40], [0x40021C00, 0x40], [0x40040400, 0x100], [0x40040900, 0x100]]

// A machine with a battery program loaded and ready to start.
// image: the program. below: the bootloader's bytes, whose option bytes set the clock and the watchdog; KingSong's program without
// them takes itself for a slower chip. data: the data flash of an earlier life, from machine.parts.data.bytes.
// machine.analog[n]: the level of converter input n, from 0 to 1. machine.parts: the chip's parts by name
export function battery(image, { below = null, data = null } = {}) {
  const machine = new Machine({ small: true, sleeps: true, hz: HZ }), { bus, clock, system, core } = machine
  const registers = machine.registers = new Registers()
  registers.machine = machine
  for (const [first, size] of PLAIN) bus.add(first, size, registers)
  machine.analog = new Float64Array(256).fill(0.5)

  const dataFlash = new DataFlash(DATA), interrupts = new Interrupts({ system })
  if (data) dataFlash.load(DATA, data)
  const flash = new Flash({ memory: core, data: dataFlash, hz: HZ, stall: cycles => machine.stall(cycles) })
  dataFlash.controller = flash
  core.flashGuard = (address, size, value) => { bus.before(); return flash.program(address, size, value) }
  const transfers = new Transfers({ bus, raise: source => interrupts.raise(source) }), signal = source => transfers.signal(source)
  const pins = new Pins()
  const serial0 = new Serial({ clock, signal, sources: [SOURCES.st0, SOURCES.sr0, SOURCES.sre0] })
  const serial1 = new Serial({ clock, signal, sources: [SOURCES.st1, SOURCES.sr1, SOURCES.sre1] })
  const converter = new Converter({ clock, signal, source: SOURCES.adc, input: n => machine.analog[n] })
  const timer = new Timer({ clock, signal, sources: SOURCES.timer })
  if (below) machine.load(BOOT, below)
  machine.load(BASE, image)
  const watchdog = new Watchdog({ clock, hz: HZ, option: core.read8(OPTION) })
  watchdog.expired = why => machine.stop(why)
  const idle = new Idle(machine, () => transfers.moves)
  watchdog.kept = () => idle.served()

  bus.add(0x40005000, 0x40, transfers); bus.add(0x40006000, 0x180, interrupts)
  bus.add(0x40020000, 0x40, flash); bus.add(DATA, dataFlash.bytes.length, dataFlash)
  bus.add(0x40021000, 4, watchdog); bus.add(0x40040000, 0x90, pins)
  bus.add(0x40041000, 0x120, serial0); bus.add(0x40041200, 0x120, serial1)
  bus.add(0x40042180, 0x1F0, timer); bus.add(0x40045000, 0x20, converter)
  machine.parts = { interrupts, flash, data: dataFlash, transfers, pins, serial0, serial1, converter, timer, watchdog, idle }
  machine.reset(BASE)
  return machine
}
