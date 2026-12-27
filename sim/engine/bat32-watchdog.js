// The watchdog of the battery's chip, from the user manual of the sister chips (docs/sources.md [140]), chapter 14. It counts from
// the chip's start on a slow clock of its own. The program must write AC to its one register before the count runs over; if
// it does not, or writes anything else, the chip restarts. How long it waits is in an option byte in flash, at +C0: in KingSong's
// bootloader file that byte is FE, which is the longest wait, 2^16 counts, at any moment.
// The slow clock is 15,000 a second here: the usual value in the BAT32G157's datasheet ([61]), which allows 10,000 to 20,000.
// expired(why) is called instead of a restart. Not here: the setting in which a write that comes too early is a fault too
// (the run stops), the interrupt at three quarters, and that the count stands still while the processor sleeps.

import { Part } from './bus.js'

const LENGTHS = [6, 7, 8, 9, 11, 13, 14, 16]             // the wait as a power of 2, by bits 1 to 3 of the option byte (table 14-3)
const SERVE = 0xAC

export class Watchdog extends Part {
  expired = null
  served = 0                     // times the program served it. Rounds of its idle loop that were passed over do not count
  kept = null                    // called each time the program serves it
  #since                         // the clock's time when the count last started

  // option: the option byte. hz: processor cycles a second
  constructor({ clock, hz, option }) {
    super()
    if ((option >> 5 & 3) !== 3 && option & 1) throw new Error('the watchdog was set up in a way that is not modelled')
    this.clock = clock; this.#since = clock.now
    this.wait = Math.round((1 << LENGTHS[option >> 1 & 7]) * hz / 15_000)
    this.on = (option & 0x10) !== 0
    if (this.on) this.#look()
  }

  // Look again when the count would run over. The program serves it hundreds of thousands of times a second, so a write
  // only notes the time, and this finds out how much longer to wait
  #look() {
    this.clock.at(this.#since + this.wait, () => { if (this.clock.now - this.#since >= this.wait) this.expired?.('the watchdog ran over'); else this.#look() })
  }

  get() { return (this.on ? 0x9A : 0x1A) << 8 }

  // The register is the second byte of its word
  set(offset, value, mask) {
    if (!(mask & 0xFF00)) return
    if ((value >> 8 & 0xFF) !== SERVE) { this.expired?.('the watchdog was given a wrong value'); return }
    this.served++; this.#since = this.clock.now
    this.kept?.()
  }
}
