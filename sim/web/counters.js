// Counts what passes between the parts of a running board, for the Architecture panel. The worker puts these counters on
// the board it rides. They only look: each one stands in front of a call that the engine makes anyway, adds one, and
// passes the call on unchanged, so the ride is the same with them and without them. Nothing in sim/engine/ knows of them.
//
// A count is a total since the ride began; the page works out what was added between two samples. A level is a value
// at the moment of the sample. `last` holds a few words: the kind of the last message on a line.

// What each count is. The names are used by the drawing (architecture.js), and a test checks that every name there is here
export const COUNTS = [
  'steps',                                           // instructions of KingSong's program that the core ran
  'serial1Out', 'serial1In',                         // bytes on the Bluetooth line: sent by the program, put on the line by the far end
  'settingsSent',                                    // bytes of the Wheel settings panel's commands: counted by the worker
  'settingsRead', 'settingsFlashRead', 'odometerSet',      // that panel's looks at the settings in RAM and in flash, and odometers it set in flash: counted by the worker
  'radioIn', 'radioOut',                             // bytes a phone wrote through the radio link, and bytes sent to it: counted by the worker
  'serial3Out', 'serial3In', 'serial4Out', 'serial4In',    // the same on the two battery lines
  'pack3Requests', 'pack4Requests',                  // whole, sound requests that the pack on that line answered
  'imuBytes',                                        // bytes exchanged on SPI bus 1, the motion sensor's
  'displayBytes', 'displayMessages',                 // bytes on SPI bus 3 while the display is selected, and sound messages it took
  'voiceMessages',                                   // voice messages: read off the display's pins by the voice chip (engine/voicechip.js), or, with the emulated display, the controller's messages with a number
  'otherBytes',                                      // bytes on SPI bus 3 while the display is not selected: for the external flash, but for one at the start
  'externalReads', 'externalPrograms', 'externalErases',   // commands the external flash did: counted by the chip's model (engine/extflash.js)
  'phaseSamples', 'batterySamples', 'lightSamples', 'fixedSamples',     // measurements by the two converters, by what is behind the input
  'chargeSamples',                                   // converter 1's measurements of input 10, the charger's current
  'spareSamples',                                    // converter 2's measurements of input 0: a list the program starts in every PWM period and does not read (2.55)
  'hallEdges',                                       // changes of the three Hall pins
  'timer1Interrupts', 'converterInterrupts', 'beatInterrupts', 'transferInterrupts',     // handlers of the program that were started
  'flashWrites', 'watchdogServed',
  'motionChanges', 'suspensionMoves',                // samples in which the motion sensor's readings, or the suspension, had changed
  'leanChanges', 'beeps',                            // noted by the worker itself: messages from the page that change the lean, and beeps
  // only with KingSong's display program on its own chip (engine/displaychip.js); they stay 0 with our display model
  'displaySteps',                                    // instructions of the display program that its core ran
  'voicePulses',                                     // changes of the display's pins A0 and A1, which lead to the voice chip
  'displayFlashWrites',                              // half-words the display program wrote, or tried to write, to its own flash
  'screenEdges',                                     // changes of the twelve pins that lead to the screen's LED drivers
  'stripRounds',                                     // times one of the four strips took a whole round of colours
  'micSamples',                                      // measurements of the microphone's input by the display chip's converter
  'displayTransferInterrupts', 'displaySoundInterrupts', 'displayBeatInterrupts',     // handlers of the display program: transfers, timer 2, timer 6
]
export const LEVELS = ['voiceNumber', 'driven', 'torque', 'amps', 'volts', 'kmh', 'lean', 'tip', 'powered', 'button', 'lifted', 'headlight', 'light', 'supply',       // supply: the display program's supply pin, 0 without that program
  // each of the two batteries, by the line of its pack: in the wheel or not; its volts, its current out, that of its main lead, the charger's into it, its level
  ...[3, 4].flatMap(n => ['fitted', 'volts', 'amps', 'main', 'fed', 'level'].map(name => name + n)),
  'plugged', 'chargeAmps', 'chargeStopped']         // the charger: in the port; its current into the battery; pin C1 high, by which the program stops it

// Converter inputs by what the simulator puts behind them (drive.js, board.js): the three phase currents; the battery's
// current and voltage; the light sensor; the charger's current. The rest stay at fixed levels: 8, 11, 13 and 16 at half, 17 at the reference.
// Converter 1 goes round nine inputs. Converter 2 measures the phase currents, and input 0 in a list of its own
const INPUTS = [new Array(18).fill('fixedSamples'), new Array(18).fill('spareSamples')]
for (const n of [0, 9]) INPUTS[0][n] = 'batterySamples'
INPUTS[0][15] = 'lightSamples'
INPUTS[0][10] = 'chargeSamples'
for (const n of [1, 2, 3]) INPUTS[0][n] = INPUTS[1][n] = 'phaseSamples'
const SAMPLES = [...new Set(INPUTS.flat())]

const STILL = 2e-5                                   // metres: the suspension counts as moved when it changed by more than this between two samples

// The program's handlers by interrupt number (controller.js): which count each belongs to. The machine counts handlers
// by the processor's own numbering, in which the chip's interrupts come after the processor's 16
const HANDLERS = { timer1Interrupts: [25], converterInterrupts: [18], beatInterrupts: [50], transferInterrupts: [11, 12, 13, 14, 15, 16, 17, 56, 57, 58, 59] }
const FIRST = 16
// The same for the display program on its own chip (displaychip.js)
const DISPLAY_HANDLERS = { displayTransferInterrupts: [11, 12, 13, 14, 15, 16, 17], displaySoundInterrupts: [28], displayBeatInterrupts: [54] }

export class Counters {
  totals = Object.fromEntries(COUNTS.map(name => [name, 0]))
  last = {}                      // pack3, pack4: the command of the last request answered; display: the kind of its last message
  voice = { number: 0, count: 0 }      // the last voice message's number, and how many so far: also what the page says aloud
  #now = null                    // the board being counted, with the models around it
  #read = {}                     // what the board's own counts showed when they were last added to the totals
  #seen = { motion: '', used: null }
  #measured = [new Float64Array(18), new Float64Array(18)]             // measurements of each input, by converter 1 and by converter 2

  // Put the counters on a board that has its display, its packs and its motor already: { display, packs: { 3, 4 }, drive,
  // wheel, suspension }. A new board after a power-off goes on with the same totals.
  // With KingSong's display program on its own chip, `real` is what displaychip.js attach() gave, and `display` its
  // listening model (real.heard): that one tells when the display is selected and what the controller's messages are
  attach(board, around) {
    if (this.#now) this.#gather()                    // what the old board did since the last sample
    this.#now = { board, ...around }; this.#read = {}
    const { parts } = board.machine, totals = this.totals
    for (const line of [1, 3, 4]) {
      const serial = parts[`serial${line}`], sent = serial.sent, feed = serial.feed.bind(serial), out = `serial${line}Out`, back = `serial${line}In`
      serial.sent = byte => { totals[out]++; sent?.(byte) }
      serial.feed = bytes => { totals[back] += bytes.length; feed(bytes) }
    }
    for (const line of [3, 4]) {
      const pack = around.packs?.[line]
      if (!pack) continue
      // KingSong's battery program on its own chip (engine/realpack.js): its answers are read off the line
      if (pack.machine) {
        const serial = parts[`serial${line}`], feed = serial.feed, name = `pack${line}`; let text = ''
        serial.feed = bytes => {
          for (const byte of bytes) if (byte === 0x7E) text = '~'; else if (byte !== 13) { if (text.length < 9) text += String.fromCharCode(byte) } else if (text.length === 9) { totals[`${name}Requests`]++; this.last[name] = text.slice(7); text = '' }
          feed(bytes)
        }
        continue
      }
      const receive = pack.receive.bind(pack), name = `pack${line}`
      // an answer starts "~", version, number, 46, and then the command as two characters
      pack.receive = byte => { const answer = receive(byte); if (answer) { totals[`${name}Requests`]++; this.last[name] = String.fromCharCode(answer[7], answer[8]) } return answer }
    }
    const sensor = parts.spi1.exchange
    parts.spi1.exchange = byte => { totals.imuBytes++; return sensor ? sensor(byte) : 0 }
    const display = around.display, bus = parts.spi3.exchange
    let selected = false
    if (display) {
      const select = display.select.bind(display)
      display.select = level => {
        const before = display.messages
        select(level); selected = level === 0
        if (display.messages > before) { totals.displayMessages++; this.last.display = display.last[0].toString(16).toUpperCase().padStart(2, '0'); if (!around.real && display.status?.voice) this.#speak(display.status.voice) }
      }
    }
    parts.spi3.exchange = byte => { if (selected) totals.displayBytes++; else totals.otherBytes++; return bus ? bus(byte) : 0 }
    // the busiest of them, about 320,000 measurements a second in 2.55: counted by input in an array, and sorted when sampled
    for (const [k, converter] of [parts.converter1, parts.converter2].entries()) {
      const measured = this.#measured[k]
      converter.counted = n => { measured[n]++ }
    }
    const real = around.real
    if (real) {
      const { voice } = real, played = voice.played
      voice.played = number => { this.#speak(number); played?.(number) }
      for (const pin of ['data', 'enable']) { const pass = voice[pin].bind(voice); voice[pin] = level => { totals.voicePulses++; pass(level) } }
      const flash = real.machine.parts.flash, write = flash.program.bind(flash)
      flash.program = (address, size, value) => { totals.displayFlashWrites++; write(address, size, value) }
      const { screen } = real.machine, pin = screen.pin.bind(screen), microphone = real.machine.microphone
      screen.pin = (port, number, level) => { totals.screenEdges++; pin(port, number, level) }
      real.machine.parts.converter.counted = (n, times = 1) => { if (n === microphone) totals.micSamples += times }
    }
    const hall = board.hall.bind(board)
    board.hall = (a, b, c) => { totals.hallEdges++; hall(a, b, c) }
    const program = parts.flash.program.bind(parts.flash)
    parts.flash.program = (address, size, value) => { totals.flashWrites++; program(address, size, value) }
  }

  // A voice message came
  #speak(number) { this.voice = { number, count: ++this.totals.voiceMessages } }

  // Something the worker itself saw: add to a count by name
  note(name, by = 1) {
    if (!(name in this.totals)) throw new RangeError(`no count called ${name}`)
    this.totals[name] += by
  }

  // Add what a count kept by the board itself has grown by since it was last read
  #grown(name, value) { this.totals[name] += value - (this.#read[name] ?? 0); this.#read[name] = value }

  // Bring the totals up to date with the counts the engine keeps anyway: instructions, handlers started, watchdog
  #gather() {
    const { machine } = this.#now.board
    this.#grown('steps', machine.core.steps)
    this.#grown('watchdogServed', machine.parts.watchdog.served)
    const { external } = this.#now.board
    if (external) for (const [name, value] of [['otherBytes', external.bytes], ['externalReads', external.reads], ['externalPrograms', external.programs], ['externalErases', external.erases]]) this.#grown(name, value)
    for (const name of SAMPLES) this.totals[name] = 0
    for (const k of [0, 1]) for (let n = 0; n < 18; n++) this.totals[INPUTS[k][n]] += this.#measured[k][n]
    for (const [name, numbers] of Object.entries(HANDLERS)) this.#grown(name, numbers.reduce((sum, n) => sum + machine.taken[FIRST + n], 0))
    const real = this.#now.real
    if (!real) return
    this.#grown('displaySteps', real.machine.core.steps)
    this.#grown('stripRounds', real.machine.strips.reduce((sum, strip) => sum + strip.frames, 0))
    for (const [name, numbers] of Object.entries(DISPLAY_HANDLERS)) this.#grown(name, numbers.reduce((sum, n) => sum + real.machine.taken[FIRST + n], 0))
  }

  // The totals and the levels now, at this time of the wheel [s]
  sample(time) {
    const { board, drive, wheel, suspension, real, charger } = this.#now, { parts } = board.machine, timer = parts.timer1
    this.#gather()
    const motion = `${board.sensor.accel} ${board.sensor.gyro}`
    if (this.#seen.motion && motion !== this.#seen.motion) this.totals.motionChanges++
    if (this.#seen.used !== null && Math.abs(suspension.used - this.#seen.used) > STILL) this.totals.suspensionMoves++
    this.#seen = { motion, used: suspension.used }
    const powered = board.powered, cells = {}
    for (const n of [3, 4]) { const b = drive.battery?.shown?.[n - 3]; for (const name of ['fitted', 'volts', 'amps', 'main', 'fed', 'level']) cells[name + n] = Number(b?.[name] ?? 0) }
    return { time, counts: { ...this.totals }, last: { ...this.last }, levels: { ...cells, voiceNumber: this.voice.number,
      driven: timer.drives(1) && timer.drives(2) && timer.drives(3) ? 1 : 0, torque: drive.torque, amps: drive.current, volts: drive.volts,
      kmh: wheel.velocity * 3.6, lean: wheel.asked, tip: wheel.tip ?? 0, powered: powered ? 1 : 0, button: parts.pinsC.level(13), lifted: parts.pinsA.level(11),
      headlight: powered ? board.headlight : 0, light: board.analog[15], supply: real && powered && real.machine.supply() ? 1 : 0,
      plugged: charger?.plugged ? 1 : 0, chargeAmps: drive.charging ?? 0, chargeStopped: board.charging ? 0 : 1 } }
  }
}
