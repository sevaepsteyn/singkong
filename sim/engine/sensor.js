// The motion sensor on the controller's SPI bus: a chip that measures acceleration along three axes and turning rate about
// them. KingSong's program accepts two kinds and tells them apart by the ID in register 75:
//   - 'icm42688': ID 47, a TDK InvenSense ICM-42688-P. From its datasheet (DS-000347, revision 1.2): the registers the
//     program uses, the scale of each range, and the order and format of the data.
//   - 'mpu6500': any other ID. From how the program uses it and from memory of the MPU-6500's register list, which was not
//     opened. Its ID here is 70.
// Which kind is in an S16 Pro is not known.
//
// The world sets accel (in g), gyro (degrees a second) and temperature (degrees C), along the chip's own axes. A message is:
// select low, one byte with the register number (and the top bit set to read), then data bytes, the register number going
// up by one each time.
// The readings of one message are all from one moment, the one when the message starts. So it is in the MPU-6000 kind: its
// register map (RM-MPU-6000A-00, revision 4.0, registers 59 to 72; [68] in docs/sources.md) says that the registers the
// user reads are copied from an inner set "whenever the serial interface is idle", and that this guarantees that a burst
// read gives measurements "from the same sampling instant". The ICM-42688-P's datasheet does not say how it does this; it
// is taken to be the same there.
// Not here: noise, filters, the sample rate (a message gives the values of the moment it starts), the chip's own
// interrupts and buffer, its other register banks, and the 1 ms a reset takes.

const KINDS = {
  icm42688: {
    id: 0x47, data: 0x1D, order: ['temperature', 'accel', 'gyro'],
    start: { 0x4E: 0x00, 0x4F: 0x06, 0x50: 0x06 },
    accelPerG: r => 2048 << (r[0x50] >> 5 & 3),                                   // ranges 16, 8, 4, 2 g
    gyroPerDegree: r => [16.4, 32.8, 65.5, 131, 262, 524.3, 1048.6, 2097.2][r[0x4F] >> 5],
    accelOn: r => (r[0x4E] & 3) >= 2, gyroOn: r => (r[0x4E] >> 2 & 3) === 3,
    temperature: t => (t - 25) * 132.48,
    reset: (register, value) => register === 0x11 && value & 1,
  },
  mpu6500: {
    id: 0x70, data: 0x3B, order: ['accel', 'temperature', 'gyro'],
    start: { 0x6B: 0x01 },
    accelPerG: r => 16384 >> (r[0x1C] >> 3 & 3),                                  // ranges 2, 4, 8, 16 g
    gyroPerDegree: r => [131, 65.5, 32.8, 16.4][r[0x1B] >> 3 & 3],
    accelOn: r => !(r[0x6B] & 0x40), gyroOn: r => !(r[0x6B] & 0x40),
    temperature: t => (t - 21) * 333.87,
    reset: (register, value) => register === 0x6B && value & 0x80,
  },
}

const whole = x => Math.max(-32768, Math.min(32767, Math.round(x)))

export class MotionSensor {
  accel = [0, 0, 1]              // g: at rest, 1 g along the axis that points up
  gyro = [0, 0, 0]               // degrees a second
  temperature = 25
  #kind; #r = new Uint8Array(128)
  #selected = false; #register = -1; #reading = false
  #latched = []                  // the 14 data bytes of the message under way

  constructor({ kind = 'icm42688' } = {}) {
    this.#kind = KINDS[kind]
    if (!this.#kind) throw new RangeError(`no motion sensor of the kind ${kind}`)
    this.#reset()
  }

  #reset() { this.#r.fill(0); for (const [register, value] of Object.entries(this.#kind.start)) this.#r[register] = value; this.#r[0x75] = this.#kind.id }

  // The 14 data bytes: each value as 16 bits, high byte first
  #data() {
    const kind = this.#kind, r = this.#r, bytes = []
    const values = {
      temperature: [kind.temperature(this.temperature)],
      accel: this.accel.map(a => kind.accelOn(r) ? a * kind.accelPerG(r) : 0),
      gyro: this.gyro.map(g => kind.gyroOn(r) ? g * kind.gyroPerDegree(r) : 0),
    }
    for (const name of kind.order) for (const value of values[name]) { const v = whole(value); bytes.push(v >> 8 & 0xFF, v & 0xFF) }
    return bytes
  }

  // The select line: low starts a message, high ends it. The readings are kept as they are at the start
  select(level) { this.#selected = level === 0; this.#register = -1; if (this.#selected) this.#latched = this.#data() }

  // One byte each way on the bus
  exchange(byte) {
    if (!this.#selected) return 0
    if (this.#register < 0) { this.#register = byte & 0x7F; this.#reading = (byte & 0x80) !== 0; return 0 }
    const register = this.#register, kind = this.#kind
    this.#register = register + 1 & 0x7F
    if (this.#reading) return register >= kind.data && register < kind.data + 14 ? this.#latched[register - kind.data] : this.#r[register]
    if (kind.reset(register, byte)) this.#reset(); else if (register !== 0x75) this.#r[register] = byte
    return 0
  }
}
