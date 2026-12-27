// A device on a two-wire bus (I2C) whose master is a program that moves two pins itself. From the levels of the two lines it works out
// starts, stops, bytes and acknowledgements, and gives its own level for the data line. The rules are the bus's usual ones, as the
// DVC1124's datasheet repeats them (docs/sources.md [17], "I2C"): data changes while the clock is low; a data line that falls while the clock is
// high starts a transfer, one that rises ends it; eight bits, the highest first, then one bit from whoever listened: 0 = taken.
//
// device: { address, begin(reading), take(byte) -> taken?, give() -> byte }. address: the byte for writing; the one for reading is one more.
// drive(level): called with 0 when the device pulls the data line down, null when it lets go. now(): the time, for the limit.
// limit: a transfer that lasts longer than this is given up until the next start; 0 for no limit.
// Not here: a device that holds the clock back, and bytes to all.

export class I2cDevice {
  #clock = 1; #data = 1          // the levels of the lines, the data line without this device's own pull
  #pull = false                  // this device pulls the data line down
  #state = 'idle'                // idle, address, take (bytes come in), give (bytes go out)
  #bits = 0; #byte = 0           // of the byte on its way
  #answer = false                // the ninth bit is due
  #theirs = false                // and it is the master's, as a byte went out
  #began = 0

  constructor(device, { drive, now = () => 0, limit = 0 }) { Object.assign(this, { device, drive, now, limit }) }

  #hold(down) { if (down !== this.#pull) { this.#pull = down; this.drive(down ? 0 : null) } }

  // The master pulled the data line down (0) or let it go (1)
  data(level) {
    if (level === this.#data) return
    this.#data = level
    if (!this.#clock || this.#pull) return
    if (level) { this.#state = 'idle'; return }                         // a stop
    if (this.#state === 'idle') this.#began = this.now()               // the limit counts from the first start, not from a repeated one
    this.#state = 'address'; this.#bits = 0; this.#byte = 0; this.#answer = false
  }

  // The master changed the clock line
  clock(level) {
    if (level === this.#clock) return
    this.#clock = level
    if (this.#state === 'idle') return
    if (this.limit && this.now() - this.#began > this.limit) { this.#state = 'idle'; this.#hold(false); return }
    if (level) this.#rise(); else this.#fall()
  }

  // The clock went up: the bit on the data line counts
  #rise() {
    if (this.#answer) {
      if (this.#theirs && this.#data) this.#state = 'idle'           // the master wants no more
      return
    }
    if (this.#state !== 'give') this.#byte = this.#byte << 1 | (this.#data && !this.#pull ? 1 : 0)
    this.#bits++
  }

  // The clock went down: the data line may change
  #fall() {
    if (this.#answer) {                                                 // the ninth bit is over
      this.#answer = false; this.#bits = 0; this.#byte = 0; this.#hold(false)
      if (this.#state === 'give') this.#next()
      return
    }
    if (this.#state === 'give') {
      if (this.#bits < 8) this.#hold(!(this.#byte >> 7 - this.#bits & 1)); else { this.#answer = this.#theirs = true; this.#hold(false) }
      return
    }
    if (this.#bits < 8) return
    const { device } = this
    let taken
    if (this.#state === 'address') {
      taken = (this.#byte & 0xFE) === device.address
      if (taken) { const reading = (this.#byte & 1) === 1; device.begin(reading, this.#byte); this.#state = reading ? 'give' : 'take' } else this.#state = 'idle'
    } else {
      taken = device.take(this.#byte)
      if (!taken) this.#state = 'idle'
    }
    this.#answer = true; this.#theirs = false
    this.#hold(taken)
  }

  // Put the next byte's first bit on the line
  #next() { this.#byte = this.device.give(); this.#bits = 0; this.#hold(!(this.#byte >> 7)) }
}
