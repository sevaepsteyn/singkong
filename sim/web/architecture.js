// What the Architecture panel draws: the parts the simulator is made of, the links between them, where each lies in the
// drawing, and the words for the live numbers. Only data and small pure functions: drawing.js puts it on the page.
//
// Each part says what it really is (KINDS), which files of sim/ it is (source), and, for a part of the chip, its name in
// the engine's chip (chip). `signals` are the counts and levels of counters.js that light it; `also` are shown as numbers
// without lighting it. test/architecture.test.js checks all of these against the engine and the worker.

import { NUMBERS } from './sound.js'

// The display is drawn in one of two ways, as the ride has it: 'model' for our small model of it, 'real' for KingSong's
// display program on a second simulated chip. A part or link with `when` belongs to that way only; the rest are in both.
// The part of the plane the drawing takes, in its own units: left, top, width, height, as an SVG view box. It is the same for both
// ways, so that nothing moves when the display is changed: the second chip has its room beside the first, and the emulated display
// stands there while that chip is not in the picture. The places here are those of the `old` layout; layouts.js has another
export const VIEW = [-380, -8, 1608, 600]

// Whether a part or a link is in the picture when the display is drawn this way
export const shows = (item, variant) => !item.when || item.when === variant

// The kinds of part, told apart by colour and by the box's outline
export const KINDS = {
  kingsong: "KingSong's firmware, run as it is",
  model: 'An emulated part, or a model of our own',
  input: 'An input: yours, made up or fixed',
  absent: 'Not modelled, or not connected',
  outside: 'Real, outside the simulator',
}

// A part or a link as it is drawn while the page's phone link is on: with the changes it names under `linked`, if it has any;
// and one that is taken out of the wheel (a battery, with its pack) with those under `out`;
// and a pack that runs KingSong's battery program with those under `runs`
export const as = (item, linked, out = false, runs = false) => linked && item.linked ? { ...item, ...item.linked } : out && item.out ? { ...item, ...item.out } : runs && item.runs ? { ...item, ...item.runs } : item

const rate = text => ({ text })                                       // a count, said as so many a second
const level = say => ({ say })                                        // a level, said in its own words
const hidden = { quiet: true }                                        // lights things, but its rate says nothing
const DEGREES = 180 / Math.PI

// The counts and levels of counters.js that the drawing uses, with the words for each
export const SIGNALS = {
  steps: rate('instructions a second'),
  serial1Out: rate('bytes a second from the program'), serial1In: rate('bytes a second to the program'),
  settingsSent: rate('bytes a second from the Wheel settings panel'), settingsRead: rate("looks a second by the Wheel settings panel"),
  settingsFlashRead: rate("looks a second by the Wheel settings panel"), odometerSet: hidden,
  radioIn: rate('bytes a second written by the phone'), radioOut: rate('bytes a second sent to the phone'),
  serial3Out: rate('bytes a second from the program'), serial3In: rate('bytes a second from the pack'),
  serial4Out: rate('bytes a second from the program'), serial4In: rate('bytes a second from the pack'),
  pack3Requests: rate('requests a second answered'), pack4Requests: rate('requests a second answered'),
  imuBytes: rate('bytes a second each way'),
  displayBytes: rate('bytes a second each way'), displayMessages: rate('messages a second taken by the display'),
  ...Object.fromEntries([3, 4].flatMap(n => Object.entries({
    fitted: level(v => v ? 'Fitted' : 'Not fitted'), volts: level(v => `${v.toFixed(1)} V`), amps: level(v => Math.abs(v) < 0.05 ? 'No current' : `${Math.abs(v).toFixed(1)} A ${v > 0 ? 'out of it' : 'into it'}`),
    main: level(v => `${v.toFixed(1)} A to the motor's supply`), fed: level(v => `${v.toFixed(1)} A from the charger`), level: level(v => `Level ${(v * 100).toFixed(1)} %`),
  }).map(([name, say]) => [name + n, say]))),
  voiceMessages: { total: n => n ? `${n} message${n > 1 ? 's' : ''} in this ride` : 'No message so far' }, voicePulses: rate('changes a second of the two pins'),
  voiceNumber: level(v => v ? `Last number: ${v}${NUMBERS[v] ? `, ${NUMBERS[v].when.toLowerCase()}` : ''}` : ''),
  otherBytes: rate('bytes a second each way'),
  externalReads: rate('reads a second'), externalPrograms: rate('writes a second'), externalErases: rate('erases a second'),
  phaseSamples: rate('measurements a second of the phase currents'), batterySamples: rate("measurements a second of the battery's current and voltage"),
  chargeSamples: rate("measurements a second of the charger's current"),
  lightSamples: rate('measurements a second of the light sensor'), fixedSamples: rate('measurements a second of the fixed inputs'),
  spareSamples: rate('measurements a second of input 0 by converter 2, which the program does not read'),
  hallEdges: rate('Hall changes a second'),
  timer1Interrupts: rate('timer 1 interrupts a second'), converterInterrupts: rate('converter interrupts a second'),
  beatInterrupts: rate('beats a second'), transferInterrupts: rate('transfer interrupts a second'),
  flashWrites: rate('flash writes a second'), watchdogServed: rate('times a second served'),
  motionChanges: hidden, suspensionMoves: hidden, leanChanges: hidden, beeps: hidden,
  displaySteps: rate('instructions a second'), displayFlashWrites: rate('flash writes a second'), screenEdges: rate('pin changes a second to the LED drivers'),
  stripRounds: rate('rounds of colours a second taken by the four strips'), micSamples: rate('measurements a second of the microphone'),
  displayTransferInterrupts: rate('transfer interrupts a second'), displaySoundInterrupts: rate('timer 2 interrupts a second'),
  displayBeatInterrupts: rate('timer 6 interrupts a second'),
  plugged: level(v => v ? 'The charger is in' : 'The charger is out'), chargeAmps: level(v => `${v.toFixed(1)} A from the charger`),
  chargeStopped: level(v => v ? "Pin C1 high: the program stops the charger's current" : "Pin C1 low: the program lets the charger's current through"),
  supply: level(v => v ? 'Supply pin B1 high: screen and strips on' : 'Supply pin B1 low: screen and strips dark'),
  driven: level(v => v ? 'The motor outputs are on' : 'The motor outputs are off'),
  torque: level(v => `${v.toFixed(1)} N·m`), amps: level(v => `${v.toFixed(1)} A`), volts: level(v => `${v.toFixed(1)} V`),
  kmh: level(v => `${v.toFixed(1)} km/h`), lean: level(v => `${(v * DEGREES).toFixed(1)}° ahead`),
  tip: level(v => `${Math.abs(v * DEGREES).toFixed(1)}° to the ${v < 0 ? 'left' : 'right'}`),
  powered: level(v => v ? 'High: switched on' : 'Low: switched off'), button: level(v => v ? 'Pressed' : 'Not pressed'),
  lifted: level(v => v ? 'Lifted' : 'On the ground'), headlight: level(v => `${Math.round(v * 100)} % bright`),
  light: level(v => `Level ${v.toFixed(2)} of the converter's range`),
}

// A level lights a part only when it is further from zero than this
export const thresholds = () => ({ torque: 0.05, amps: 0.05, kmh: 0.05, chargeAmps: 0.05, ...Object.fromEntries([3, 4].flatMap(n => ['amps', 'main', 'fed'].map(name => [name + n, 0.05]))) })

// What the last message on a line was, in words
const REQUESTS = { 42: 'measurements', 44: 'status and faults', C1: 'its name', C2: '20 more bytes' }
const MESSAGES = { '01': 'live status', '02': 'numbers and update progress', '09': 'light settings', 23: 'version' }

const M = 'engine/', W = 'web/'

export const PARTS = [
  // ---- the chip ----
  { id: 'chip', kind: 'model', frame: true, box: [250, 64, 560, 328], name: ['STM32F103', 'likely, or a GD32F30x', 'emulated here'], label: [547, 92], title: 'Emulated STM32F103, the controller\'s chip',
    source: [M + 'controller.js', M + 'bus.js'],
    about: "The chip the program runs on: the parts of an STM32F103 that the program uses, each written from ST's manual. The wheel's chip is likely an STM32F103 or a GD32F30x; no board was looked at. What is not emulated is a plain register that keeps what was written. The package, so the number and order of its pins, is not known: the named pins are the program's." },
  { id: 'program', choice: 'controller', line: 2, kind: 'kingsong', box: [420, 134, 200, 66], name: ['Controller', 'firmware', ''], title: 'Controller firmware', signals: ['steps'],
    source: [M + 'controller.js', W + 'firmware.js'],
    about: "KingSong's controller program, the file itself, run instruction by instruction from power-on. Nothing in it is changed or left out. It is the only program of KingSong's that runs in the page, unless the display's own is chosen at the display's box. Click this box to choose the version." },
  { id: 'core', kind: 'model', box: [420, 206, 200, 36], name: ['Emulated Cortex-M3,', 'interrupts and clock'], title: 'Emulated Cortex-M3, the processor', signals: ['steps'],
    source: [M + 'core.js', M + 'translate.js', M + 'system.js', M + 'clock.js', M + 'machine.js'],
    about: 'The processor, an ARM Cortex-M3, emulated by our own code, with its interrupt controller and the one clock everything runs on. Every instruction takes 2 cycles here; on the chip it takes 1 to 12. The core was checked against Unicorn, one instruction at a time and on KingSong\'s own start-up.' },
  { id: 'spi3', kind: 'model', chip: ['spi3'], box: [300, 90, 90, 28], name: ['SPI bus 3'], title: 'Emulated STM32F103 SPI bus 3', signals: ['displayBytes', 'otherBytes'],
    source: [M + 'spi.js'], about: 'SPI bus 3 of the chip: a byte out and a byte back at the clock the program set. The display and the external flash share it, each with its own select pin.' },
  { id: 'spi1', kind: 'model', chip: ['spi1'], box: [640, 90, 90, 28], name: ['SPI bus 1'], title: 'Emulated STM32F103 SPI bus 1', signals: ['imuBytes'],
    source: [M + 'spi.js'], about: 'SPI bus 1 of the chip: a byte out and a byte back at the clock the program set. The motion sensor is on it.' },
  { id: 'serial1', kind: 'model', chip: ['serial1'], box: [284, 136, 86, 38], name: ['Serial line 1'], title: 'Emulated STM32F103 serial line 1', signals: ['serial1Out', 'serial1In'], also: ['settingsSent'],
    source: [M + 'serial.js', W + 'settings.js', 'bluetooth/inbox.js'], about: "Serial line 1 of the chip, set by the program to 115,200 baud: the Bluetooth line. No parity, noise or framing errors. What you change in the Wheel settings panel arrives here, on pin B7, as the commands of KingSong's app, with no Bluetooth module between. One queue keeps them apart from a linked phone's. The program checks each and may refuse it." },
  { id: 'serial3', kind: 'model', chip: ['serial3'], box: [284, 221, 86, 30], name: ['Serial line 3'], title: 'Emulated STM32F103 serial line 3', signals: ['serial3Out', 'serial3In'],
    source: [M + 'serial.js'], about: 'Serial line 3 of the chip, set by the program to 9,600 baud: one battery pack. Which of the two packs is on which line is not known.' },
  { id: 'serial4', kind: 'model', chip: ['serial4'], box: [284, 297, 86, 30], name: ['Serial line 4'], title: 'Emulated STM32F103 serial line 4', signals: ['serial4Out', 'serial4In'],
    source: [M + 'serial.js'], about: 'Serial line 4 of the chip, set by the program to 9,600 baud: the other battery pack.' },
  { id: 'transfers', kind: 'model', chip: ['transfers1', 'transfers2'], box: [420, 248, 96, 32], name: ['Transfer', 'controllers'], title: 'Emulated STM32F103 transfer controllers', signals: ['transferInterrupts'],
    source: [M + 'transfer.js'], about: "The chip's two transfer controllers (DMA): they copy between a part and memory without the program's help. KingSong sends and receives its serial messages this way and collects one converter's results. A transfer takes no time here." },
  { id: 'timer5', kind: 'model', chip: ['timer5'], box: [524, 248, 96, 32], name: ['Timer 5:', 'the beat'], title: 'Emulated STM32F103 timer 5', signals: ['beatInterrupts'],
    source: [M + 'timer.js'], about: "Timer 5: the beat for the program's tasks, 2,000 interrupts a second." },
  { id: 'flash', kind: 'model', chip: ['flash'], box: [460, 286, 44, 26], name: ['Flash'], title: 'Emulated STM32F103 flash', signals: ['flashWrites', 'odometerSet'], also: ['settingsFlashRead'], memory: 'controller', store: 'flash',
    source: [M + 'flash.js', M + 'board.js', W + 'memory.js', W + 'chips.js', W + 'store.js', W + 'odometer.js'], about: "What the chip keeps with the power off: the program and what it saves, read from the emulated chip itself. What each part is for is from our reading of the program. How much flash the wheel's chip has is not known: the program uses addresses in 256 KB. The times of a write and an erase are picked, not measured. Lit when the program writes, and when the Wheel settings panel sets the odometer." },
  { id: 'ram', kind: 'model', box: [420, 286, 36, 26], name: ['RAM'], title: 'Emulated STM32F103 RAM', also: ['settingsRead'], memory: 'controller', store: 'ram',
    source: [M + 'core.js', W + 'memory.js', W + 'store.js'], about: "What the program works with while the power is on, read from the emulated chip itself. How much RAM the wheel's chip has is not known. The program writes to it all the time and nothing counts that, so this box never lights; the map shows what changes." },
  { id: 'watchdog', kind: 'model', chip: ['watchdog'], box: [508, 286, 62, 26], name: ['Watchdog'], title: 'Emulated STM32F103 watchdog', signals: ['watchdogServed'],
    source: [M + 'watchdog.js'], about: 'The watchdog: on the chip it restarts the program if it is not served for about 4.4 s. Restarting is not modelled: here the chip would stop for good, and the page would say so.' },
  { id: 'clocks', kind: 'model', chip: ['clocks', 'calendar'], box: [574, 286, 46, 26], name: ['Clocks'], title: 'Emulated STM32F103 clock control and real-time clock',
    source: [M + 'clocks.js'], about: "Clock control and the real-time clock. Each clock source is ready the moment it is switched on. The board's crystals are taken to be 8 MHz and 32,768 Hz, which gives the program its 72 MHz. Nothing is counted here, so it never lights." },
  { id: 'timer1', kind: 'model', chip: ['timer1'], box: [684, 136, 92, 30], name: ['Timer 1: PWM'], title: 'Emulated STM32F103 timer 1, the motor timer', signals: ['timer1Interrupts'], also: ['driven'],
    source: [M + 'timer.js'], about: 'Timer 1, the motor timer: PWM for the three motor phases, 16,000 periods a second from 2.42 on and 12,000 before. Its fourth output starts a current measurement in every period.' },
  { id: 'timer3', kind: 'model', chip: ['timer3'], box: [684, 198, 92, 30], name: ['Timer 3: Hall'], title: 'Emulated STM32F103 timer 3, the Hall timer', signals: ['hallEdges'],
    source: [M + 'timer.js'], about: 'Timer 3 in Hall-sensor mode: at every change on one of the three Hall pins it keeps the count so far and starts again.' },
  { id: 'converters', kind: 'model', chip: ['converter1', 'converter2'], box: [668, 262, 108, 68], name: ['Converters', '1 and 2'], title: 'Emulated STM32F103 converters 1 and 2', signals: ['converterInterrupts'], also: ['phaseSamples', 'batterySamples', 'chargeSamples', 'lightSamples', 'fixedSamples', 'spareSamples'],
    source: [M + 'converter.js'], about: 'The two analogue-to-digital converters. Converter 1 goes round nine inputs over and over. Converter 2 measures two phase currents once in every PWM period, started by timer 1, and ends with the interrupt that runs the program\'s motor code. What each input shows comes from a model, or is fixed.' },
  { id: 'pins', kind: 'model', chip: ['pinsA', 'pinsB', 'pinsC', 'pinsD'], box: [284, 332, 216, 30], name: ['Pins: ports A to D'], title: 'Emulated STM32F103 pins', signals: ['button', 'lifted', 'beeps', 'plugged'], also: ['powered', 'chargeStopped'],
    source: [M + 'pins.js', M + 'board.js'], about: 'Ports A to D of the chip, each pin as the program set it up. The simulator drives the button, the lift switch, the Hall pins and the charger\'s pin B12, and follows the outputs it has a use for: two select pins, the power hold, the beeper and C1, which stops the charger. Other outputs go nowhere.' },
  { id: 'plain', kind: 'absent', box: [510, 332, 106, 34], name: ['Timers 4 and 8:', 'plain registers'], title: 'Parts of the chip that are not modelled', signals: ['headlight'],
    source: [M + 'bus.js', M + 'controller.js'], about: 'Timers 4 and 8, pin remapping, power control and the backup registers are not modelled: plain registers that keep what the program writes and do nothing. Timer 8 likely sends the light strips their data, which is not followed. The headlight is read from what the program wrote for timer 4.' },

  // ---- on the buses ----
  { id: 'picture', when: 'model', kind: 'model', box: [-290, 540, 136, 44], name: ['Screen and lights', 'as the page draws them'], title: 'The screen and the light strips in the page', signals: ['displayMessages'],
    source: [W + 'screen.js'], about: "The dots and the light strips as this page draws them, from the controller's last live-status message. The rules were read in KingSong's display program; the digits, the padlock and the colours are our own, and music mode and the moving effects are left out." },
  { id: 'display', choice: 'display', line: 1, when: 'model', kind: 'model', box: [-313, 134, 200, 66], name: ['Display:', 'emulated'], title: 'Emulated display', signals: ['displayMessages'], last: ['display', 'Last message taken', MESSAGES],
    source: [M + 'display.js'], about: "A small emulated display, not its chip: it takes the controller's 21-byte message while pin D2 is low and answers in the next transfer, with the bytes KingSong's display program 1.13 gives in the emulator. It draws nothing and drives no lights. KingSong's display program itself does not run here." },
  { id: 'memory', kind: 'model', box: [420, 0, 110, 42], name: ['External flash:', 'emulated, 8 MB'], title: 'External flash', signals: ['otherBytes'], also: ['externalPrograms'], memory: 'external', store: 'log',
    source: [M + 'extflash.js', M + 'ridelog.js', W + 'external.js'], about: "A separate chip where the program keeps two logs: a record for each switch-off, and the state of the wheel at every event. A phone can read them and have them cleared. Which chip a wheel has is not known: this is a common kind that takes the program's commands, with the times of one datasheet. It starts erased with each new ride and keeps its logs while the wheel is switched off and on." },
  { id: 'imu', kind: 'model', box: [610, 0, 150, 42], name: ['Motion sensor:', 'emulated ICM-42688-P'], title: 'Emulated ICM-42688-P, the motion sensor', signals: ['imuBytes'],
    source: [M + 'sensor.js'], about: 'An ICM-42688-P, emulated from its datasheet: it answers while pin A4 is low with its identity, its settings and 14 bytes of readings. The readings come from the wheel model. No noise, offset, delay or filter. Which sensor an S16 Pro has, and how it is mounted, is not known.' },

  // ---- KingSong's display program on its own chip: only when that is chosen at the display's box ----
  { id: 'displayChip', when: 'real', kind: 'model', frame: true, box: [-372, 64, 340, 328], name: ['STM32F103', 'likely, or one like it; emulated here'], label: [-203, 301], title: "Emulated STM32F103, the display's chip",
    source: [M + 'displaychip.js', M + 'rig.js', M + 'bus.js'],
    about: "A second simulated chip, for the display, run beside the controller's in steps of 0.1 ms. Its parts are the controller chip's, at an STM32F103's addresses; the display's chip is only likely one, or a compatible one. Backup registers, power control and pin remap are plain registers. Both chips start at the same moment, which is made up. The package, so the number and order of its pins, is not known." },
  { id: 'displayProgram', choice: 'display', line: 2, when: 'real', kind: 'kingsong', box: [-313, 134, 200, 66], name: ['Display', 'firmware', ''], title: 'Display firmware', signals: ['displaySteps'],
    source: [M + 'displaychip.js', W + 'firmware.js'],
    about: "KingSong's display program, the file itself, run instruction by instruction from power-on on its own chip. Nothing in it is changed or left out. Click this box to choose the file, or to go back to the small emulated display. Nothing was tried on a display." },
  { id: 'displayCore', when: 'real', kind: 'model', box: [-313, 206, 200, 36], name: ['Emulated Cortex-M3,', 'interrupts and clock'], title: "Emulated Cortex-M3, the display chip's processor", signals: ['displaySteps'],
    source: [M + 'core.js', M + 'translate.js', M + 'system.js', M + 'clock.js', M + 'machine.js'],
    about: "A second copy of the emulated processor, at the 64 MHz the display program sets. Every instruction takes 2 cycles here too. It repeated 50 million instructions of display 1.13's start as Unicorn ran them." },
  { id: 'displaySpi', when: 'real', kind: 'model', dchip: ['spi2'], box: [-156, 90, 90, 28], name: ['SPI 2, a slave'], title: "Emulated STM32F103 SPI bus 2, in the display", signals: ['displayBytes'],
    source: [M + 'spi.js'], about: "SPI bus 2 of the display's chip, as a slave: the controller gives the clock, and a transfer channel hands each byte to the program and fetches the next one to send. Bits on the wire are not modelled, only whole bytes." },
  { id: 'displayPins', when: 'real', kind: 'model', dchip: ['pinsA', 'pinsB'], box: [-362, 324, 130, 28], name: ['Pins: ports A, B'], title: "Emulated STM32F103 pins, in the display", signals: ['screenEdges'], also: ['supply'],
    source: [M + 'pins.js', M + 'displaychip.js'], about: 'Ports A and B of the display\'s chip. Twelve pins lead to the screen\'s four LED drivers. Pin B1 is taken to switch the supply of the screen and the strips: likely, not known. Pins A0 and A1 lead to the voice chip. From 1.12 on the program also drives A7 and A8, as if for a Find My module. The S16 Pro has none (the owner\'s word), so here they lead nowhere.' },
  { id: 'displayStripTimers', when: 'real', kind: 'model', dchip: ['timer1', 'timer3'], box: [-176, 322, 104, 32], name: ['Timers 1 and 3:', 'the strips'], title: 'Emulated STM32F103 timers 1 and 3, in the display', signals: ['stripRounds'],
    source: [M + 'timer.js'], about: 'Timers 1 and 3 make the pulses for the four light strips: one pulse in each period, its length fetched from memory by a transfer channel. A long pulse is a 1. Each timer turns round 719,000 times a second, which is most of what the display costs the simulator.' },
  { id: 'displaySound', when: 'real', kind: 'model', dchip: ['converter', 'timer2'], box: [-360, 90, 114, 32], name: ['Converter and', 'timer 2: sound'], title: "Emulated STM32F103 converter and timer 2, in the display", signals: ['displaySoundInterrupts'], also: ['micSamples'],
    source: [M + 'converter.js', M + 'timer.js'], about: 'The converter measures the microphone over and over, 42,328 times a second, and timer 2 interrupts the program 9,997 times a second to take a reading.' },
  { id: 'displayTransfers', when: 'real', kind: 'model', dchip: ['transfers'], box: [-313, 248, 96, 32], name: ['Transfer', 'controller'], title: "Emulated STM32F103 transfer controller, in the display", signals: ['displayTransferInterrupts'],
    source: [M + 'transfer.js'], about: "The display chip's transfer controller (DMA): it moves the controller's message in and the reply out, the pulse lengths to the strip timers and the microphone's readings to memory. A transfer takes no time here." },
  { id: 'displayRest', when: 'real', kind: 'model', dchip: ['timer6', 'clocks'], box: [-209, 248, 96, 32], name: ['Timer 6 and', 'clocks'], title: 'Emulated STM32F103 timer 6 and clock control, in the display', signals: ['displayBeatInterrupts'],
    source: [M + 'timer.js', M + 'clocks.js'], about: "Timer 6 interrupts the program 2,000 times a second. The clock control is the controller chip's model; the program runs from the chip's own oscillator. Lit by timer 6's interrupts." },
  { id: 'displayFlash', when: 'real', kind: 'model', dchip: ['flash'], box: [-105, 206, 62, 36], name: ['Flash'], title: 'Emulated STM32F103 flash, in the display', signals: ['displayFlashWrites'], memory: 'display', store: 'flash',
    source: [M + 'flash.js', M + 'displaychip.js', W + 'memory.js'], about: "What the display's chip keeps with the power off, read from the emulated chip itself. Display 1.13 saves nothing of its own: what it needs, the controller sends. Only an update writes a mark. How much flash the display's chip has is not known: the program uses addresses in 256 KB. Lit when the program writes." },
  { id: 'displayRam', when: 'real', kind: 'model', box: [-105, 248, 62, 32], name: ['RAM'], title: 'Emulated STM32F103 RAM, in the display', memory: 'display', store: 'ram',
    source: [M + 'core.js', M + 'displaychip.js', W + 'memory.js'], about: "What the display's program works with while the power is on, read from the emulated chip itself. How much RAM the display's chip has is not known. Its writes are not counted, so this box never lights; the map shows what changes." },
  { id: 'leds', when: 'real', kind: 'model', box: [-372, 456, 150, 44], name: ['Screen: four emulated', 'TM1629A (likely)'], title: "Four emulated TM1629A, the screen's LED drivers", signals: ['screenEdges'], also: ['supply'],
    source: [M + 'leds.js'], about: "The four LED driver chips behind the 16 by 16 dots, three wires each, emulated from a TM1629A datasheet. The chips' marking is not known; the signals are that datasheet's, so the part is likely. Each keeps the 16 bytes it was sent, and whether it is on." },
  { id: 'strips', when: 'real', kind: 'model', box: [-199, 456, 150, 44], name: ['Four light strips:', 'emulated WS2812B-style'], title: 'Emulated light strips, WS2812B-style', signals: ['stripRounds'], also: ['supply'],
    source: [M + 'leds.js'], about: "The four strips of 80 LEDs, emulated as far as the wire goes: a decoder reads each pulse's length as a bit, 24 bits for an LED, in the order green, red, blue (likely), as a WS2812B does. The LED type is not known, and the pause that ends a round is our own setting." },
  { id: 'drawn', when: 'real', kind: 'model', box: [-290, 540, 136, 44], name: ['Screen and lights', 'as the page draws them'], title: 'The screen and the light strips in the page', signals: ['screenEdges', 'stripRounds'],
    source: [W + 'real.js', W + 'app.js'], about: "The page draws the dots the LED drivers were sent and the four strips LED by LED. Where each strip is on the wheel is not known, so the 3D wheel's two strips show the average colour of all four. The words under the picture come from the emulated display that listens." },
  { id: 'heard', when: 'real', kind: 'model', box: [190, 0, 116, 42], name: ['Emulated display:', 'listens only'], title: 'Emulated display, listening', signals: ['displayMessages'], last: ['display', 'Last message heard', MESSAGES],
    source: [M + 'display.js', M + 'displaychip.js'], about: "The small emulated display, here only listening on the wire: it reads the controller's messages so that the page can put them into words, and answers nothing. The answers on the wire are KingSong's display program's." },
  { id: 'microphone', choice: 'microphone', line: 1, when: 'real', kind: 'input', box: [-368, 0, 130, 42], name: ['Microphone:', 'a fixed level'], title: 'The microphone', also: ['micSamples'],
    source: [M + 'displaychip.js', M + 'microphone.js', W + 'microphone.js'], about: "The input on converter input 3 of the display's chip. A fixed level, half of the range, unless you choose otherwise here: then a made-up test tone or sweep, your computer's microphone (\"yours: listening\") or this tab's own sound, such as the Music panel's (\"this tab: listening\"). Nothing is recorded, stored or sent. How loud sound fills the range is made up: the real circuit was not seen." },
  { id: 'voice', kind: 'model', box: [-210, 0, 150, 44], name: ['Voice chip:', 'a stand-in'], readings: [{ of: ['voiceNumber'] }], title: 'The voice chip', signals: ['voiceMessages'], also: ['voiceNumber'], table: 'voice',
    source: [M + 'voicechip.js', W + 'counters.js', W + 'sound.js'], about: "Which part it is, is not known: no board was looked at. The recorded speech is in none of the three firmwares, so it is likely in this chip or beside it. Our stand-in only reads the number: that all three pulses must agree, to half a millisecond, is made up. With the page's sound on, the browser's own voice says each number it hears and what it is for." },

  // ---- on the serial lines ----
  { id: 'phone', kind: 'absent', box: [10, 142, 150, 44], name: ['Bluetooth module:', 'not connected'], title: 'The Bluetooth module and the phone', also: ['serial1Out'],
    source: ['bluetooth/bridge.js', 'bluetooth/link.js'], about: "Nothing is here unless the phone link in the Controls panel is on: what the program sends goes nowhere, and nothing answers its question for the module's name. It takes commands all the same. The serial number was given on this line before the ride began. From the terminal, sim/bluetooth/ lets a phone app talk to a simulated wheel.",
    linked: { kind: 'outside', name: ['Phone app, by this', "computer's own radio"], title: 'The phone app', signals: ['radioIn', 'radioOut'], also: ['serial1Out', 'serial1In'],
      about: "A real phone and its app, not ours and not simulated, reached through this computer's own Bluetooth radio: sim/bluetooth/run.sh page runs the radio, and the page talks to it over a socket on this computer. The update command (70) is held back; every write is in the audit log." } },
  { id: 'pack3', choice: 'pack', line: 1, kind: 'model', box: [10, 214, 150, 44], name: ['Battery pack, line 3:', 'emulated'], title: 'Emulated battery pack on line 3', signals: ['pack3Requests'], last: ['pack3', 'Last request answered', REQUESTS],
    source: [M + 'pack.js'], about: "A small emulated battery pack, not its chip or its circuits. It answers the controller's four requests with the layout of KingSong's battery program 2.19, 5 ms after each (a made-up delay). It reports the voltage of the battery behind it, spread evenly over 20 cells, that battery's current and its level; 25 °C, no faults. It protects nothing and saves nothing: a real pack keeps its settings in its own chip.",
    runs: { kind: 'kingsong', title: 'The pack on line 3, with battery firmware', about: "KingSong's battery program on an emulated chip of its own, a BAT32G157 (likely), with an emulated DVC1124 that measures the 20 cells and switches them. The program starts in its bootloader, checks the cells, the current and the temperatures, answers the controller, and switches this battery off when it finds a fault. The cells and the wiring of the switches are made up; nothing was tried on a pack." },
    out: { kind: 'absent', title: 'The pack on line 3, not fitted', signals: [], also: ['serial3Out'], last: undefined, about: "Taken out of the wheel with its battery. Controller 2.55 goes on asking on line 3 for some 24 s, then stops, and gives warning 27, a battery does not answer. In a run it did not ask again within a minute of the pack being back, so this line stays dark then too." } },
  { id: 'pack4', choice: 'pack', line: 1, kind: 'model', box: [10, 290, 150, 44], name: ['Battery pack, line 4:', 'emulated'], title: 'Emulated battery pack on line 4', signals: ['pack4Requests'], last: ['pack4', 'Last request answered', REQUESTS],
    source: [M + 'pack.js'], about: 'A second copy of the same emulated pack, for the battery behind it. The controller asks for pack number 1 on both lines, and both answer as pack 1.',
    runs: { kind: 'kingsong', title: 'The pack on line 4, with battery firmware', about: "KingSong's battery program on an emulated chip of its own, a BAT32G157 (likely), with an emulated DVC1124 that measures the 20 cells and switches them. The program starts in its bootloader, checks the cells, the current and the temperatures, answers the controller, and switches this battery off when it finds a fault. The cells and the wiring of the switches are made up; nothing was tried on a pack." },
    out: { kind: 'absent', title: 'The pack on line 4, not fitted', signals: [], also: ['serial4Out'], last: undefined, about: "Taken out of the wheel with its battery. Controller 2.55 goes on asking on line 4 for some 24 s, then stops, and gives warning 27, a battery does not answer. In a run it did not ask again within a minute of the pack being back, so this line stays dark then too." } },

  // ---- the motor and the world ----
  { id: 'motor', kind: 'model', box: [880, 129, 100, 44], name: ['Motor:', 'our physics'], title: 'The motor', signals: ['driven'], also: ['torque'],
    source: [M + 'motor.js', M + 'drive.js'], about: 'Our model of the motor: three phases with resistance, inductance, flux and pole pairs, and three Hall sensors. Resistance, flux and pole pairs are the values the program itself works with; the inductance is made up. No saturation, no losses in the iron, no dead time, and nothing heats up.' },
  { id: 'battery3', choice: 'battery3', line: 1, kind: 'model', box: [1030, 284, 120, 70], name: ['Made-up battery 3:', 'level'], readings: [{ of: ['volts3', 'amps3'] }], title: 'The battery behind the pack on line 3', signals: ['amps3'], also: ['volts3', 'level3'], table: 'battery',
    source: [M + 'supply.js', M + 'motor.js'], about: 'Our model of one of the two batteries: 20 cells in a row, 84 V full, half of the whole capacity, with a made-up resistance. Its voltage falls with the charge taken out and the current drawn. When the two are unequal the fuller one gives more, and feeds the other. Which of the two is on which line is not known.',
    out: { kind: 'absent', title: 'The battery of line 3, not fitted', signals: [], also: ['level3'], about: 'Taken out of the wheel, with its pack. What it had left stays in it. All of the current goes through the other one now: its voltage sags twice as much, and the range is half. Put it back here.' } },
  { id: 'battery4', choice: 'battery4', line: 1, kind: 'model', box: [1030, 366, 120, 70], name: ['Made-up battery 4:', 'level'], readings: [{ of: ['volts4', 'amps4'] }], title: 'The battery behind the pack on line 4', signals: ['amps4'], also: ['volts4', 'level4'], table: 'battery',
    source: [M + 'supply.js', M + 'motor.js'], about: 'Our model of one of the two batteries: 20 cells in a row, 84 V full, half of the whole capacity, with a made-up resistance. Its voltage falls with the charge taken out and the current drawn. When the two are unequal the fuller one gives more, and feeds the other. Which of the two is on which line is not known.',
    out: { kind: 'absent', title: 'The battery of line 4, not fitted', signals: [], also: ['level4'], about: 'Taken out of the wheel, with its pack. What it had left stays in it. All of the current goes through the other one now: its voltage sags twice as much, and the range is half. Put it back here.' } },
  { id: 'join', kind: 'model', box: [880, 292, 120, 44], name: ['Supply:', 'where both meet'], readings: [{ of: ['volts', 'amps'] }], title: 'Where the two batteries meet', signals: ['amps'], also: ['volts'],
    source: [M + 'supply.js', M + 'drive.js'], about: "The voltage that the wheel runs on, and the current of both batteries together. The wiring is made up: both batteries' leads meet at the controller with nothing between them. KingSong's note for battery 1.92 speaks of parallel batteries; how they are joined on the wheel is not known." },
  { id: 'wheel', kind: 'model', box: [1060, 122, 150, 58], name: ['Wheel and rider:', 'our physics'], readings: [{ of: ['kmh', 'lean'] }], title: 'The wheel and the rider', signals: ['kmh'], also: ['lean', 'tip', 'torque'],
    source: [M + 'wheel.js', M + 'rider.js'], about: "Our model of the wheel on the road with a rider on it: a body that tilts on a wheel, with drag, rolling resistance, turning, falling over, and leaning back onto its stand with nobody on it. The rider's weight and height come from the Rider panel. The scaling, the tyre and the wheel's own weight are made up." },
  { id: 'suspension', kind: 'model', box: [1080, 232, 110, 44], name: ['Suspension:', 'our physics'], title: 'The suspension', signals: ['suspensionMoves'],
    source: [M + 'suspension.js', M + 'linkage.js'], about: "Our model of the suspension: one spring and one damper behind a linkage, over the road chosen in the page. The travel, the shock's travel and the spring are KingSong's published figures; the linkage's shape and the damping are made up, and none of it was measured on a wheel. Nothing leads back from it: the controller's program does not feel it, and neither does the wheel model." },
  { id: 'lean', kind: 'input', box: [1100, 0, 110, 42], name: ["Rider's lean:", 'your keys'], title: "The rider's lean", signals: ['leanChanges'], also: ['lean', 'tip'],
    source: [W + 'app.js', W + 'worker.js'], about: 'Your input. The arrow keys lean the rider, up to 10° forward or back and 40° to the side; the limits are made up. The rider model then brings its weight there, counted from the vertical, and keeps it there when the pedals tilt.' },

  // ---- on the pins and the converter inputs ----
  { id: 'button', kind: 'input', box: [10, 456, 116, 44], name: ['Power button:', 'yours to press'], title: 'The power button', signals: ['button'],
    source: [M + 'board.js', W + 'worker.js'], about: 'Your input: the power button in the Controls panel, or the P key. It drives pin C13 high for as long as it is held. What the press does is the program\'s own doing.' },
  { id: 'lift', kind: 'input', box: [136, 456, 116, 44], name: ['Lift switch:', 'yours to hold'], title: 'The switch at the back of the wheel', signals: ['lifted'],
    source: [M + 'board.js', W + 'worker.js'], about: 'Your input: the lift switch in the Controls panel, or the L key. It drives pin A11 high for as long as it is held, as when the wheel is lifted by its handle. If the program then stops the motor, which it does only at a standstill, the rider steps off and the wheel leans back onto its stand.' },
  { id: 'hold', kind: 'model', box: [262, 456, 116, 44], name: ['Power hold:', 'pin A12, watched'], title: 'The pin that holds the power on', signals: ['powered'],
    source: [M + 'board.js', W + 'worker.js'], about: 'The program keeps pin A12 high while it wants to stay on; likely this holds the board\'s power. The power circuit is not modelled. When the pin goes low the page calls the wheel switched off, and the next press of the button starts the chip from the beginning with the same flash.' },
  { id: 'beeper', choice: 'sound', line: 1, kind: 'model', box: [388, 456, 110, 44], name: ['Beeper:', 'sound off'], title: 'The beeper', signals: ['beeps'],
    source: [W + 'worker.js', W + 'sound.js'], about: 'The beeper, on pin B8. The simulator counts each time the program sets the pin high. With sound on (here, or the speaker in the page\'s corner), the page plays a beep of its own for each, on the speaker chosen here: the real beeper\'s sound is not modelled.' },
  { id: 'headlight', kind: 'model', box: [508, 456, 110, 44], name: ['Headlight:', "timer 4's value"], title: 'The headlight', signals: ['headlight'],
    source: [M + 'board.js'], about: "The headlight's brightness as the program sets it: the compare value it wrote for timer 4's fourth output (pin B9) against the timer's top value. The timer is not modelled and no pin is driven; the page lights its lamp from the two numbers." },
  { id: 'light', kind: 'input', box: [628, 456, 120, 44], name: ['Light sensor:', 'from the Scene'], title: 'The light sensor', also: ['light', 'lightSamples'],
    source: [M + 'board.js', W + 'app.js'], about: "Your input: the time of day in the Scene panel, where you can set it. By day the sensor on converter input 15 (pin C5) shows a bright level, by night a dark one. The two levels, 0.6 and 0.05 of the converter's range, are made up. Low is dark to the program." },
  { id: 'fixed', kind: 'input', box: [758, 456, 120, 44], name: ['Other inputs:', 'fixed levels'], title: 'Converter inputs with nothing behind them', also: ['fixedSamples'],
    source: [M + 'controller.js', M + 'drive.js'], about: "Fixed inputs. The driver's temperature (input 8), the motor's (13), the chip's (16) and input 11, which is pin C1 that the program also drives as an output, stay at half of the range; the chip's reference (17) at 1.2 V. Nothing heats up in the simulator, so no ride here shows what the program does when hot." },
  { id: 'charger', choice: 'charger', line: 1, kind: 'input', box: [1070, 500, 140, 44], name: ['Charger:', 'not plugged in'], title: 'The charger', signals: ['plugged'], also: ['chargeAmps'],
    source: [M + 'charger.js', M + 'drive.js', W + 'worker.js'], about: "Your input: the Charger panel, or the same controls when this box is clicked. Up to the chosen charger's current, less as the battery nears 84 V: how it falls is made up. It goes in only on the stand: the page's rule, not the program's. Plugged into a wheel that is off, it starts the chip: that the charger powers the board is likely, not known." },
]

// A link runs from a side of one box to a side of another: [part, side, how far along that side from 0 to 1]. `via` are
// the corners between. `pins`: the chip's pins it leaves by, for each chip it crosses the edge of; only names that docs/ gives. `out` and
// `back`, for a link both ways: the signals that light it from its first box to its second, and the other way; `amps+` is
// a level lit only while it is above zero, `amps-` below. `readings`: live numbers written beside it (reading). `flow` says which way things pass, and an arrowhead is drawn at each end that receives: 'one' from the
// first box to the second, 'both' for something each way (a bus with replies counts as both). `label` is the short text drawn beside it: [x, y, text, 'start', 'middle' or 'end']
export const LINKS = [
  { id: 'line1', flow: 'one', from: ['serial1', 'left', 28 / 38], to: ['phone', 'right'], pins: { chip: ['PB6', 'PB7'] }, readings: [{ at: [166, 159, 'start'], of: ['serial1Out'], before: '← ' }], title: 'Serial line 1, to the Bluetooth module', signals: ['serial1Out'],
    about: 'Serial line 1 at 115,200 baud: pin B6 out, B7 in. In 2.55 the program asks the Bluetooth module for its name every 0.8 s, ten times, then tries a text command. With the phone link off nothing is connected and nothing comes back.',
    linked: { flow: 'both', out: ['serial1Out'], back: ['radioIn'], title: 'Serial line 1, to the phone link', signals: ['serial1Out', 'radioIn'], also: ['serial1In'], about: "Serial line 1 at 115,200 baud: pin B6 out, B7 in. With the phone link on, our bridge stands where the wheel's Bluetooth module would: it answers the program's question for the module's name, passes the phone's writes on through the queue it shares with the Wheel settings panel, and sends the program's messages to the phone." } },
  { id: 'line3', flow: 'both', from: ['serial3', 'left'], to: ['pack3', 'right'], pins: { chip: ['PB10', 'PB11'] }, out: ['serial3Out'], back: ['serial3In'], readings: [{ at: [166, 229, 'start'], of: ['serial3Out'], before: '← ' }, { at: [166, 251, 'start'], of: ['serial3In'], before: '→ ' }], title: 'Serial line 3, to a battery pack', signals: ['serial3Out', 'serial3In'], also: ['pack3Requests'], last: ['pack3', 'Last request answered', REQUESTS],
    about: 'Serial line 3 at 9,600 baud: pin B10 out, B11 in. The program asks the pack for its measurements, its status, its name and one more message, in turn, and the pack answers each.' },
  { id: 'line4', flow: 'both', from: ['serial4', 'left'], to: ['pack4', 'right'], pins: { chip: ['PC10', 'PC11'] }, out: ['serial4Out'], back: ['serial4In'], readings: [{ at: [166, 305, 'start'], of: ['serial4Out'], before: '← ' }, { at: [166, 327, 'start'], of: ['serial4In'], before: '→ ' }], title: 'Serial line 4, to the other battery pack', signals: ['serial4Out', 'serial4In'], also: ['pack4Requests'], last: ['pack4', 'Last request answered', REQUESTS],
    about: 'Serial line 4 at 9,600 baud: pin C10 out, C11 in. The same four requests as on line 3, to the second pack.' },
  { id: 'sensorBus', flow: 'both', from: ['spi1', 'top'], to: ['imu', 'bottom', 0.5], pins: { chip: ['PA4', 'PA5', 'PA6', 'PA7'] }, out: ['imuBytes'], back: ['imuBytes'], readings: [{ at: [693, 54, 'start'], of: ['imuBytes'] }], title: 'SPI bus 1, to the motion sensor', signals: ['imuBytes'],
    about: 'SPI bus 1: pins A5, A6 and A7, with pin A4 as the select line. The program reads the sensor\'s readings over and over while it runs.' },
  { id: 'displayBus', flow: 'both', when: 'model', from: ['spi3', 'top'], to: ['display', 'right'], via: [[345, 52], [-12, 52], [-12, 167]], pins: { chip: ['PB3', 'PB4', 'PB5', 'PD2'] }, out: ['displayBytes'], back: ['displayBytes'], readings: [{ at: [60, 46, 'start'], of: ['displayBytes'] }], title: 'SPI bus 3, to the display', signals: ['displayBytes'], also: ['displayMessages'], last: ['display', 'Last message taken', MESSAGES],
    about: 'SPI bus 3: pins B3, B4 and B5, with pin D2 as the select line. The program makes a transfer of 21 bytes every 20 ms; one in ten carries a message and the others are zeros.' },
  { id: 'memoryBus', flow: 'both', from: ['spi3', 'right'], to: ['memory', 'bottom', 3 / 11], via: [[450, 104]], pins: { chip: ['PA15'] }, out: ['otherBytes'], back: ['otherBytes'], title: 'SPI bus 3, to the external flash', signals: ['otherBytes'], also: ['externalReads'],
    about: "The display's bus with pin A15 as the select line. In its first second the program searches for the end of both logs. After that the line is quiet until an event is written, some 27 seconds after it happened, or the wheel is switched off." },
  { id: 'told', flow: 'one', when: 'model', from: ['display', 'bottom'], to: ['picture', 'top', 77 / 136], label: [-207, 380, 'what it is told', 'start'], title: 'From the display model to the page', signals: ['displayMessages'],
    about: 'The display model keeps the last live-status message. The worker sends its contents to the page with each state of the ride, and the page draws the screen and the strips from it.' },
  { id: 'displayWire', flow: 'both', when: 'real', from: ['spi3', 'top'], to: ['displaySpi', 'right'], via: [[345, 52], [-12, 52], [-12, 104]], pins: { chip: ['PB3', 'PB4', 'PB5', 'PD2'], displayChip: ['PB12', 'PB13', 'PB14', 'PB15'] }, out: ['displayBytes'], back: ['displayBytes'], readings: [{ at: [60, 46, 'start'], of: ['displayBytes'] }], title: "SPI bus 3, to the display's chip", signals: ['displayBytes'], also: ['displayMessages'], last: ['display', 'Last message heard', MESSAGES],
    about: "The controller's SPI bus 3 as master, select on its pin D2, to SPI bus 2 of the display's chip with select on pin B12. 21 bytes every 20 ms; one transfer in ten carries a message. Before each byte the display's chip is brought up to the controller's time, so each chip gets the byte the other had ready. The display's program answers in the second transfer after a message." },
  { id: 'tap', flow: 'one', when: 'real', from: ['spi3', 'top', 58 / 90], to: ['heard', 'right'], via: [[358, 21]], shares: 'displayWire', title: 'What the listening display hears', signals: ['displayMessages'],
    about: "The controller's bytes, read by the small emulated display as they pass. It only listens. Lit when it has read a whole, sound message from the controller." },
  { id: 'words', flow: 'one', when: 'real', from: ['heard', 'left'], to: ['drawn', 'right'], via: [[1, 21], [1, 562]], title: 'From the listening model to the page', signals: ['displayMessages'],
    about: "The contents of the controller's last live-status message, for the words under the page's picture of the screen. The picture itself does not come this way." },
  { id: 'dots', flow: 'one', when: 'real', from: ['displayPins', 'bottom'], to: ['leds', 'top'], pins: { displayChip: ['PA15', 'PB3', 'PB4', 'PB5', 'PB6', 'PB7', 'PB2', 'PB10', 'PB11', 'PA4', 'PA5', 'PA6'] }, label: [-291, 424, '12 pins', 'start'], title: 'Twelve pins to the LED drivers', signals: ['screenEdges'], also: ['supply'],
    about: 'Three pins for each of the four LED drivers: select, clock and data. The display program sends every driver its 16 bytes again in each pass of 10 ms. Lit when a pin changes.' },
  { id: 'pulses', flow: 'one', when: 'real', from: ['displayStripTimers', 'bottom'], to: ['strips', 'top'], pins: { displayChip: ['PB0', 'PA9', 'PA10', 'PA11'] }, label: [-118, 424, '4 outputs', 'start'], title: 'Four timer outputs to the strips', signals: ['stripRounds'],
    about: "Timer 3's third output (pin B0) and timer 1's second to fourth (pins A9 to A11), one strip on each. The decoder is given every period's pulse length. Lit when a strip has taken a whole round of colours." },
  { id: 'lit', flow: 'one', when: 'real', from: ['leds', 'bottom', 112 / 150], to: ['drawn', 'top', 30 / 136], label: [-266, 524, 'dots', 'end'], title: 'The dots, to the page', signals: ['screenEdges'],
    about: 'The 16 rows of 16 dots as the four LED drivers hold them, sent to the page with each state of the ride. With the supply pin low the page is given a dark screen.' },
  { id: 'colours', flow: 'one', when: 'real', from: ['strips', 'bottom', 23 / 150], to: ['drawn', 'top', 114 / 136], label: [-170, 524, 'colours', 'start'], title: "The strips' colours, to the page", signals: ['stripRounds'],
    about: 'Three bytes for each of the 4 times 80 LEDs, as the decoder last took them, sent to the page with each state of the ride. With the supply pin low the page is given dark strips.' },
  { id: 'voicePins', flow: 'one', when: 'real', from: ['displayPins', 'top', 22 / 130], to: ['voice', 'bottom', 10 / 150], via: [[-340, 128], [-200, 128]], pins: { displayChip: ['PA0', 'PA1'] }, title: 'Pins A0 and A1, to the voice chip', signals: ['voicePulses'], also: ['voiceMessages'],
    about: "The display firmware sends a message's number as pulses: pin A1 goes high, pin A0 goes high three times for 2 ms times the number, with as long between, and A1 goes low. Number 11 takes 132 ms. Read in 1.13 and run in all 11 versions. Lit when one of the two pins changes." },
  { id: 'voiceTold', flow: 'one', when: 'model', from: ['display', 'top', 113 / 200], to: ['voice', 'bottom', 10 / 150], title: "The number in the controller's message", signals: ['voiceMessages'],
    about: "The emulated display has no pins, so there are no pulses: the number is taken from the controller's message as it comes in. With the display firmware it comes over that chip's pins A0 and A1. Lit when a message carries a number." },
  { id: 'sound', flow: 'one', when: 'real', from: ['microphone', 'bottom'], to: ['displaySound', 'top'], pins: { displayChip: ['PA3'] }, title: 'The microphone, converter input 3', signals: ['micSamples'],
    about: "Converter input 3 of the display's chip, pin A3. Lit when the program's converter measures it, which it does all the time, also when the level is fixed. What it reads is the level or the sound chosen at the microphone's box." },
  { id: 'charge3', flow: 'one', from: ['charger', 'top', 116 / 140], to: ['battery3', 'right', 41 / 70], via: [[1186, 325]], readings: [{ at: [1192, 480, 'start'], of: ['fed3'] }], title: "The charger's current, into the battery of line 3", signals: ['fed3'], also: ['chargeStopped'],
    about: "The charger's current goes into the batteries while the charger is in and the program holds pin C1 low, shared equally by those that are fitted: made up. That C1 switches the charging path is likely: the program raises it when it stops charging. Lit while more than 0.05 A flows." },
  { id: 'charge4', flow: 'one', from: ['charger', 'top', 100 / 140], to: ['battery4', 'right', 39 / 70], via: [[1170, 405]], readings: [{ at: [1164, 480, 'end'], of: ['fed4'] }], title: "The charger's current, into the battery of line 4", signals: ['fed4'], also: ['chargeStopped'],
    about: "The charger's current goes into the batteries while the charger is in and the program holds pin C1 low, shared equally by those that are fitted: made up. That C1 switches the charging path is likely: the program raises it when it stops charging. Lit while more than 0.05 A flows." },
  { id: 'chargeSense', flow: 'one', from: ['charger', 'top', 48 / 140], to: ['converters', 'bottom', 94 / 108], via: [[1118, 450], [1018, 450], [1018, 418], [762, 418]], pins: { chip: ['PC0'] }, title: "The charger's current, converter input 10", signals: ['chargeSamples'], also: ['chargeAmps'],
    about: "Converter input 10, pin C0: the charger's current as the program measures it, 17 mA for each step above the level it found at rest (read in 2.55). The level at rest is made up: half of the range. Lit when the program measures it, which it does all the time." },
  { id: 'port', flow: 'both', from: ['charger', 'top', 0.2], to: ['pins', 'bottom', 116 / 216], via: [[1098, 461], [1007, 461], [1007, 429], [400, 429]], pins: { chip: ['PB12', 'PC1'] }, out: ['plugged'], back: ['chargeStopped'], readings: [{ at: [1092, 480, 'end'], of: ['plugged'], before: 'PB12 ' }, { at: [1092, 492, 'end'], of: ['chargeStopped'], before: 'PC1 ' }], title: "The charging port's pins, B12 and C1", signals: ['plugged', 'chargeStopped'],
    about: 'Pin B12 is high while a charger is in the port: after about 0.8 s the program counts it as in, or as out (read in 2.55, and run in all 20 versions). Pin C1 is the program\'s output: high to stop the charger\'s current. The way in is lit while the charger is in, the way out while C1 is high.' },
  { id: 'reported3', flow: 'one', from: ['battery3', 'left', 60 / 70], to: ['pack3', 'bottom'], via: [[1012, 344], [1012, 400], [240, 400], [240, 274], [85, 274]], title: "What the pack on line 3 reports", signals: ['amps3'], also: ['volts3', 'level3'],
    about: "Our own join, not a wire of the wheel: after each 20 ms the worker gives the pack its battery's voltage, current and level, and it reports those when the controller asks. With battery firmware the pack's own chip measures its cells and this current instead. Lit while current flows into or out of this battery." },
  { id: 'reported4', flow: 'one', from: ['battery4', 'left', 43 / 70], to: ['pack4', 'bottom'], via: [[85, 409]], title: "What the pack on line 4 reports", signals: ['amps4'], also: ['volts4', 'level4'],
    about: "Our own join, not a wire of the wheel: after each 20 ms the worker gives the pack its battery's voltage, current and level, and it reports those when the controller asks. With battery firmware the pack's own chip measures its cells and this current instead. Lit while current flows into or out of this battery." },
  { id: 'pwm', flow: 'one', from: ['timer1', 'right'], to: ['motor', 'left', 0.5], pins: { chip: ['PA8', 'PA9', 'PA10'] }, label: [846, 146, 'PWM', 'middle'], title: 'PWM to the motor', signals: ['driven'], also: ['timer1Interrupts'],
    about: "Timer 1's three outputs, pins A8, A9 and A10. Once in every PWM period the simulator takes the part of the time each output is high, times the supply's voltage, as that phase's voltage. Lit while the program has the three outputs switched on." },
  { id: 'hall', flow: 'one', from: ['motor', 'left', 0.8], to: ['timer3', 'right'], via: [[862, 164.2], [862, 213]], pins: { chip: ['PC6', 'PC7', 'PC8'] }, label: [840, 208, 'Hall', 'middle'], title: 'The Hall signals', signals: ['hallEdges'],
    about: "The motor model's three Hall signals, on pins C6, C7 and C8, which timer 3 follows. Each changes at its own moment inside the PWM period. Lit when one changes, which is when the motor turns." },
  { id: 'phases', flow: 'one', from: ['motor', 'bottom', 0.3], to: ['converters', 'right', 14 / 68], via: [[910, 276]], pins: { chip: ['PA1', 'PA2', 'PA3'] }, label: [864, 271, 'phase currents', 'middle'], title: 'The phase currents', signals: ['phaseSamples'],
    about: "The motor model's three phase currents, on converter inputs 3, 2 and 1. A reading falls as the current into the motor rises. The program measures two of them in every PWM period, with the motor on or off. Lit when it measures." },
  { id: 'supply', flow: 'one', from: ['join', 'left', 24 / 44], to: ['converters', 'right', 54 / 68], pins: { chip: ['PA0', 'PB1'] }, label: [848, 311, 'volts, amps', 'middle'], title: "The batteries' voltage and current", signals: ['batterySamples'], also: ['volts', 'amps'],
    about: "The voltage where the two batteries meet on converter input 9, and the current of both together on input 0, two of the nine inputs that converter 1 goes round. The scales are the program's own; the zero level of the current sensor is made up. Lit when the program measures them." },
  { id: 'current3', flow: 'both', from: ['battery3', 'left', 30 / 70], to: ['join', 'right', 22 / 44], out: ['main3+'], back: ['main3-'], title: "The current of the battery of line 3", signals: ['main3'], also: ['volts3'],
    about: 'What this battery gives to the motor, or takes back when braking or when the other one is fuller. The charger\'s current does not come this way. Lit while it is more than 0.05 A either way.' },
  { id: 'current4', flow: 'both', from: ['battery4', 'left', 19 / 70], to: ['join', 'bottom', 80 / 120], via: [[960, 385]], out: ['main4+'], back: ['main4-'], title: "The current of the battery of line 4", signals: ['main4'], also: ['volts4'],
    about: 'What this battery gives to the motor, or takes back when braking or when the other one is fuller. The charger\'s current does not come this way. Lit while it is more than 0.05 A either way.' },
  { id: 'current', flow: 'both', from: ['join', 'top', 0.625], to: ['motor', 'bottom', 0.75], out: ['amps+'], back: ['amps-'], label: [963, 230, 'current', 'start'], readings: [{ at: [963, 244, 'start'], of: ['amps'] }], title: 'Current between the batteries and the motor', signals: ['amps'], also: ['volts'],
    about: 'The current the three phases draw from the batteries, or give back to them when braking. Lit while it is more than 0.05 A either way.' },
  { id: 'torque', flow: 'both', from: ['motor', 'right'], to: ['wheel', 'left'], out: ['torque'], back: ['kmh'], label: [1020, 145, 'torque', 'middle'], readings: [{ at: [1020, 164, 'middle'], of: ['torque'] }], title: 'Torque to the wheel, speed back', signals: ['torque', 'kmh'],
    about: "The motor model's torque turns the wheel model, and the wheel's speed turns the motor. Lit while there is torque or speed." },
  { id: 'motion', flow: 'one', from: ['wheel', 'top', 0.1], to: ['imu', 'right'], via: [[1075, 21]], label: [920, 16, 'tilt and turning', 'middle'], title: 'What the motion sensor feels', signals: ['motionChanges'],
    about: 'The wheel model gives the motion sensor its readings once in every PWM period: the pull along three axes and the turning rates about them. Lit when the readings have changed since the last look, ten times a second.' },
  { id: 'leaning', flow: 'one', from: ['lean', 'bottom', 0.5], to: ['wheel', 'top', 95 / 150], readings: [{ at: [1161, 78, 'start'], of: ['lean'] }, { at: [1161, 92, 'start'], of: ['tip'] }], title: "The rider's lean", signals: ['leanChanges'], also: ['lean', 'tip'],
    about: 'How far the rider leans ahead of the vertical, and to the side. Lit when the keys change it.' },
  { id: 'road', flow: 'one', from: ['wheel', 'bottom'], to: ['suspension', 'top'], label: [1141, 210, 'place', 'start'], title: 'From the wheel to the suspension', signals: ['suspensionMoves'],
    about: "The wheel's place along the road gives the height of the road under the suspension. Lit when the suspension has moved by more than 0.02 mm since the last look." },
  { id: 'pressed', flow: 'one', from: ['button', 'top'], to: ['pins', 'bottom', 16 / 216], via: [[68, 440], [300, 440]], pins: { chip: ['PC13'] }, readings: [{ at: [74, 452, 'start'], of: ['button'], before: 'PC13 ' }], title: 'The power button, pin C13', signals: ['button'],
    about: 'Pin C13, high while the button is held. Lit for as long as it is held.' },
  { id: 'lifting', flow: 'one', from: ['lift', 'top'], to: ['pins', 'bottom', 42 / 216], via: [[194, 429], [326, 429]], pins: { chip: ['PA11'] }, readings: [{ at: [200, 452, 'start'], of: ['lifted'], before: 'PA11 ' }], title: 'The lift switch, pin A11', signals: ['lifted'],
    about: 'Pin A11, high while the wheel is lifted. Lit for as long as the switch is held.' },
  { id: 'holding', flow: 'one', from: ['pins', 'bottom', 68 / 216], to: ['hold', 'top', 90 / 116], pins: { chip: ['PA12'] }, readings: [{ at: [342, 452, 'end'], of: ['powered'], before: 'PA12 ' }], title: 'The power hold, pin A12', signals: ['powered'],
    about: 'Pin A12, an output of the program. Lit while the program holds it high, which is all the time the wheel is on.' },
  { id: 'beeping', flow: 'one', from: ['pins', 'bottom', 159 / 216], to: ['beeper', 'top'], pins: { chip: ['PB8'] }, title: 'The beeper, pin B8', signals: ['beeps'],
    about: 'Pin B8, an output of the program. Lit each time the pin goes high.' },
  { id: 'lamp', flow: 'one', from: ['plain', 'bottom'], to: ['headlight', 'top'], pins: { chip: ['PB9'] }, readings: [{ at: [569, 452, 'start'], of: ['headlight'] }], title: "Timer 4's fourth output, pin B9", signals: ['headlight'],
    about: "No signal is modelled here: the simulator reads the compare value and the top value the program wrote to timer 4's registers. Lit while they give a brightness above nothing." },
  { id: 'daylight', flow: 'one', from: ['light', 'top', 56 / 120], to: ['converters', 'bottom', 16 / 108], pins: { chip: ['PC5'] }, title: 'The light level, converter input 15', signals: ['lightSamples'], also: ['light'],
    about: 'Converter input 15, pin C5. Lit when the program measures it, which it does all the time.' },
  { id: 'levels', flow: 'one', from: ['fixed', 'top'], to: ['converters', 'bottom', 54 / 108], via: [[818, 440], [722, 440]], pins: { chip: ['PB0', 'PC3'] }, label: [824, 452, 'five inputs', 'start'], title: 'Five fixed converter inputs', signals: ['fixedSamples'],
    about: 'Converter inputs 8, 11, 13, 16 and 17. Lit when the program measures them, which it does all the time; what it reads never changes.' },
]

// The point on a side of a part's box, part of the way along it: from the left for top and bottom, from the top for left and right
export function anchor(part, side, along = 0.5) {
  const [x, y, wide, high] = part.box, round = v => Math.round(v * 100) / 100
  switch (side) {
    case 'left': return [x, round(y + high * along)]
    case 'right': return [x + wide, round(y + high * along)]
    case 'top': return [round(x + wide * along), y]
    case 'bottom': return [round(x + wide * along), y + high]
  }
  throw new RangeError(`a box has no side called ${side}`)
}

const part = id => PARTS.find(p => p.id === id)

// The points a link's line goes through, from its first box to its second. A link of another layout brings its two boxes along (joins)
export function route(link) {
  const [from, to] = link.joins ?? [part(link.from[0]), part(link.to[0])]
  return [anchor(from, link.from[1], link.from[2]), ...link.via ?? [], anchor(to, link.to[1], link.to[2])]
}

// An arrowhead: its length along the line, and half its width, in the drawing's units
export const HEAD = 9
const HALF = 4.5

// The point this far from one point towards the next
const towards = ([ax, ay], [bx, by], far) => { const length = Math.hypot(bx - ax, by - ay); return [ax + (bx - ax) / length * far, ay + (by - ay) / length * far] }

// A link's arrowheads, one for each end that receives: the three corners of each, its point first, on the box's edge
export function heads(link) {
  const points = route(link), ends = [[points.at(-1), points.at(-2)]]
  if (link.flow === 'both') ends.push([points[0], points[1]])
  return ends.map(([end, near]) => {
    const [x, y] = towards(end, near, HEAD), side = (x - end[0]) / HEAD * HALF, rise = (y - end[1]) / HEAD * HALF
    return [end, [x - rise, y + side], [x + rise, y - side]]
  })
}

// The line of a link as it is drawn: it stops inside its arrowheads, so that their points stay sharp
export function drawn(link) {
  const points = route(link), short = [...points]
  short[short.length - 1] = towards(points.at(-1), points.at(-2), HEAD * 0.7)
  if (link.flow === 'both') short[0] = towards(points[0], points[1], HEAD * 0.7)
  return short
}

// A line moved aside by this much, to the left of the way it goes: its bends, all right angles, stay right angles
export function aside(points, by) {
  const normals = points.slice(1).map(([bx, by], k) => { const [ax, ay] = points[k], long = Math.hypot(bx - ax, by - ay); return [(by - ay) / long, (ax - bx) / long] })
  return points.map(([x, y], k) => {
    const before = normals[k - 1], after = normals[k], turn = before && after && before[0] * after[0] + before[1] * after[1] < 0.5
    const [nx, ny] = turn ? [before[0] + after[0], before[1] + after[1]] : before ?? after
    return [x + nx * by, y + ny * by]
  })
}

// The ways a link can be lit, each by itself: one, or for a link both ways two beside each other. Each has the signals
// that light it, its points in the way things go, and its arrowhead
const BESIDE = 2.4                                   // how far each of two ways lies from the middle of the line
export function ways(link) {
  const [head, backHead] = heads(link), line = drawn(link)
  if (link.flow === 'one') return [{ names: link.signals ?? [], points: line, head }]
  return [{ names: link.out, points: aside(line, BESIDE), head }, { names: link.back, points: aside([...line].reverse(), BESIDE), head: backHead }]
}

// How fast the dashes of a way run, in the drawing's units a second: with the logarithm of how many a second pass, or
// of the size of a current, a torque or a speed, so that both a few bytes and 300,000 measurements can be told apart.
// A level that is only on or off runs at one slow pace. The paces are picked for the eye: none is the speed of anything
const SIZES = ['torque', 'amps', 'kmh', 'chargeAmps', 'amps3', 'amps4', 'main3', 'main4', 'fed3', 'fed4']
export function pace(names, activity) {
  let most = 0
  for (const signed of names) {
    const name = signed.replace(/[+-]$/, ''), signal = SIGNALS[name]
    const size = signal.say ? SIZES.includes(name) ? Math.abs(activity.level(name) ?? 0) : 1 : activity.rate(name) ?? 0
    if (size > most) most = size
  }
  return Math.min(90, 12 + 14 * Math.log10(1 + most))
}

// ---- the chips as packages ----

// Where a link's line crosses the edge of a chip: the side and the point, or null if it does not
export function crossing(link, chip) {
  const [left, top, wide, high] = chip.box, right = left + wide, bottom = top + high, points = route(link)
  for (let k = 1; k < points.length; k++) {
    const [ax, ay] = points[k - 1], [bx, by] = points[k], over = (at, a, b) => Math.min(a, b) < at && at < Math.max(a, b)
    if (ay === by && ay > top && ay < bottom) for (const [side, x] of [['left', left], ['right', right]]) if (over(x, ax, bx)) return { side, x, y: ay }
    if (ax === bx && ax > left && ax < right) for (const [side, y] of [['top', top], ['bottom', bottom]]) if (over(y, ay, by)) return { side, x: ax, y }
  }
  return null
}

// The named pins on a chip's edges in this picture, with the links of its layout: { name, link, side, x, y, turned }. The pins of one link lie side by
// side around its line; a long row along the top or the bottom has its names turned
export const PITCH = 11, WIDE = 26
export function pinsOf(chip, variant, links = LINKS) {
  return links.filter(link => shows(link, variant) && link.pins?.[chip.id]).flatMap(link => {
    const names = link.pins[chip.id], { side, x, y } = crossing(link, chip), flat = side === 'top' || side === 'bottom', turned = flat && names.length > 4
    return names.map((name, k) => { const off = (k - (names.length - 1) / 2) * (flat && !turned ? WIDE : PITCH); return { name, link: link.id, side, x: flat ? x + off : x, y: flat ? y : y + off, turned } })
  })
}

// The pins without a name that fill the edges between them. They only make the drawing look like a chip: the package of
// the wheel's chips, and so the number and the order of their pins, is not known
export function plainPins(chip, variant, links = LINKS) {
  const [left, top, wide, high] = chip.box, named = pinsOf(chip, variant, links), found = []
  for (const side of ['left', 'right', 'top', 'bottom']) {
    const flat = side === 'top' || side === 'bottom', from = flat ? left : top, long = flat ? wide : high
    for (let at = from + 14; at <= from + long - 14; at += PITCH) {
      const [x, y] = flat ? [at, side === 'top' ? top : top + high] : [side === 'left' ? left : left + wide, at]
      if (!named.some(pin => pin.side === side && Math.abs((flat ? pin.x : pin.y) - at) < PITCH * 0.75)) found.push({ side, x, y })
    }
  }
  return found
}

// Points as the text of an SVG path
export function trace(points) { return points.map(([x, y], k) => `${k ? 'L' : 'M'}${x} ${y}`).join('') }

// A number as a person reads it: one decimal below ten, whole below a thousand, then three figures, then millions
export function shown(value) {
  const size = Math.abs(value)
  if (size < 10) return value.toFixed(1).replace(/\.0$/, '')
  if (size < 1000) return String(Math.round(value))
  if (size < 1e6) { const unit = 10 ** (Math.floor(Math.log10(size)) - 2); return (Math.round(value / unit) * unit).toLocaleString('en-US') }
  return `${(value / 1e6).toFixed(1)} million`
}

// A live number as it is written on the drawing itself: short, with its unit
const one = (value, unit) => `${value.toFixed(1).replace(/^-0\.0$/, '0.0')} ${unit}`, high = value => value ? 'high' : 'low'
const BRIEF = {
  volts3: v => one(v, 'V'), amps3: v => one(v, 'A'), fed3: v => one(v, 'A'), volts4: v => one(v, 'V'), amps4: v => one(v, 'A'), fed4: v => one(v, 'A'),
  volts: v => one(v, 'V'), amps: v => one(v, 'A'), chargeAmps: v => one(v, 'A'), torque: v => one(v, 'N·m'), kmh: v => one(v, 'km/h'),
  lean: v => `lean ${one(v * DEGREES, '°').replace(' °', '°')}`, tip: v => `side ${one(v * DEGREES, '°').replace(' °', '°')}`, headlight: v => `${Math.round(v * 100)} %`,
  voiceNumber: v => v ? `last: ${v}` : 'none so far',
  button: high, lifted: high, powered: high, plugged: high, chargeStopped: high,         // the levels of pins C13, A11, A12, B12 and C1
}
// The text of one of an item's `readings`, or '' while there is nothing to say yet. Counts are bytes a second
export function reading({ of, before = '' }, activity) {
  const said = of.map(name => {
    const brief = BRIEF[name], value = brief ? activity.level(name) : activity.rate(name)
    return value === undefined || value === null ? '' : brief ? brief(value) : `${shown(value)} B/s`
  })
  return said.every(Boolean) ? before + said.join(' · ') : ''
}

// The live numbers of a part or a link in words, one line each, from an Activity
export function facts(item, activity) {
  const lines = []
  for (const name of [...item.signals ?? [], ...item.also ?? []]) {
    const signal = SIGNALS[name]
    if (signal.quiet) continue
    if (signal.total) { const total = activity.total(name); if (total !== undefined) lines.push(signal.total(total)); continue }
    if (signal.say) { const value = activity.level(name); if (value !== undefined) lines.push(signal.say(value)) }
    else { const rate = activity.rate(name); if (rate !== null) lines.push(`${shown(rate)} ${signal.text}`) }
  }
  if (item.last) { const [key, words, names] = item.last, kind = activity.last[key]; if (kind) lines.push(`${words}: ${kind}${names[kind] ? `, ${names[kind]}` : ''}`) }
  return lines.filter(Boolean)
}
