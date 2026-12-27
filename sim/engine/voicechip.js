// A stand-in for the voice chip that KingSong's display program sends its message numbers to. The part itself is not known: no board was looked at.
// What is known is the display's side (docs/display/reference.md, "Voice messages"; read, 08006f24 in 1.13, and run): pin PA1 goes high, PA0 goes
// high and low three times, each time number x 2 ms, and PA1 goes low again. So a chip there can tell the number, and likely plays its recording.
//
// Made up: that PA1 is an enable; that the number counts when PA1 falls; that all three pulses must say the same; and how exact they must be
// (TOLERANCE). A train that does not fit is counted as unclear. Nothing answers the display: the program does not look at any pin for it.
const STEP = 0.002, PULSES = 3                       // seconds of one step, and pulses in a train: as the program sends them
const TOLERANCE = 0.0005                             // how far a pulse may be from whole steps [s]: made up

export class VoiceChip {
  number = 0                     // the last number heard, 0 for none yet
  count = 0                      // the messages heard since power-on
  unclear = 0                    // trains that were no number
  #on = null                     // the lengths of the pulses since the enable pin rose, null while it is low
  #rose = null                   // when the data pin last rose

  // seconds(): the time on the chip's board. played(number) is told of each message
  constructor(seconds, played = null) { this.seconds = seconds; this.played = played }

  // The data pin, PA0
  data(level) {
    if (level) this.#rose = this.seconds()
    else if (this.#rose !== null) { this.#on?.push(this.seconds() - this.#rose); this.#rose = null }
  }

  // The enable pin, PA1. When it falls the train is over
  enable(level) {
    if (level) { this.#on = []; return }
    const pulses = this.#on; this.#on = null
    if (!pulses) return
    const steps = pulses.map(long => Math.round(long / STEP)), number = steps[0]
    if (pulses.length !== PULSES || !number || steps.some((n, k) => n !== number || Math.abs(pulses[k] - n * STEP) > TOLERANCE)) { this.unclear++; return }
    this.number = number; this.count++; this.played?.(number)
  }
}

// Put a voice chip on pins PA0 and PA1 of a display's machine (displaychip.js). Returns it
export function listen(machine) {
  const chip = new VoiceChip(() => machine.seconds), { pinsA } = machine.parts
  pinsA.watch(0, level => chip.data(level)); pinsA.watch(1, level => chip.enable(level))
  return chip
}
