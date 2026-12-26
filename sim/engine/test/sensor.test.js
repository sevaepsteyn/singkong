// Tests for the motion sensor on the SPI bus. The program accepts two kinds and tells them apart by the ID in register 75:
//   - ID 47, an ICM-42688-P: from its datasheet (TDK InvenSense DS-000347, revision 1.2);
//   - any other ID, treated as an MPU-6500: from how the program uses it and from memory of that chip's register list.
// No firmware is needed.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { MotionSensor } from '../sensor.js'

// One SPI message: select, the bytes, deselect. Returns the bytes that came back
function message(sensor, bytes) {
  sensor.select(0)
  const back = bytes.map(byte => sensor.exchange(byte))
  sensor.select(1)
  return back
}
const read = (sensor, register, count = 1) => message(sensor, [register | 0x80, ...Array(count).fill(0xFF)]).slice(1)
const write = (sensor, register, value) => message(sensor, [register, value])
const words = bytes => Array.from({ length: bytes.length / 2 }, (_, k) => (bytes[2 * k] << 8 | bytes[2 * k + 1]) << 16 >> 16)

test('the ICM-42688-P gives its ID, 47, in register 75', () => {
  assert.deepEqual(read(new MotionSensor(), 0x75), [0x47])
})

test('a register keeps what was written, and reading on gives the registers that follow', () => {
  const s = new MotionSensor()
  write(s, 0x4F, 0x40); write(s, 0x50, 0x60)
  assert.deepEqual(read(s, 0x4F, 2), [0x40, 0x60])
})

test('nothing is heard or said while the sensor is not selected', () => {
  const s = new MotionSensor()
  assert.equal(s.exchange(0x75 | 0x80), 0)
  assert.equal(s.exchange(0xFF), 0)
  s.exchange(0x4F); s.exchange(0x99)
  assert.notEqual(read(s, 0x4F)[0], 0x99)
})

test('the reset bit puts the settings back', () => {
  const s = new MotionSensor()
  const fresh = read(s, 0x4E, 3)
  write(s, 0x4E, 0x0F); write(s, 0x50, 0x60); write(s, 0x11, 1)
  assert.deepEqual(read(s, 0x4E, 3), fresh)
})

// As KingSong sets the ICM-42688-P: both sensors on, 500 degrees a second, 2 g
function kingsong(s) { write(s, 0x4E, 0x0F); write(s, 0x50, 0x60); write(s, 0x4F, 0x40) }

test('ICM-42688-P: 14 bytes from register 1D are temperature, three accelerations and three turning rates', () => {
  const s = new MotionSensor()
  kingsong(s)
  s.accel = [0.5, -0.25, 1]; s.gyro = [100, -50, 10]; s.temperature = 35
  const [temperature, ax, ay, az, gx, gy, gz] = words(read(s, 0x1D, 14))
  assert.deepEqual([ax, ay, az], [8192, -4096, 16384])                // 16,384 for 1 g at the 2 g range
  assert.deepEqual([gx, gy, gz], [6550, -3275, 655])                  // 65.5 for a degree a second at the 500 range
  assert.equal(temperature, Math.round(10 * 132.48))                  // 132.48 for a degree, from 25 degrees
})

test('the range settings change the scale, and a value past the range stops at the end of it', () => {
  const s = new MotionSensor()
  kingsong(s); write(s, 0x50, 0x00); write(s, 0x4F, 0x00)             // 16 g and 2,000 degrees a second
  s.accel = [1, 0, 20]; s.gyro = [100, 0, -3000]
  const [, ax, , az, gx, , gz] = words(read(s, 0x1D, 14))
  assert.deepEqual([ax, az, gx, gz], [2048, 32767, 1640, -32768])
})

test('a sensor that is switched off gives zeros', () => {
  const s = new MotionSensor()
  write(s, 0x50, 0x60); s.accel = [0, 0, 1]; s.gyro = [10, 10, 10]
  assert.deepEqual(words(read(s, 0x1D, 14)).slice(1), [0, 0, 0, 0, 0, 0])
  write(s, 0x4E, 0x03)                                                // only the accelerometer
  assert.deepEqual(words(read(s, 0x1D, 14)).slice(1), [0, 0, 16384, 0, 0, 0])
})

test('the other kind: its own ID, and from register 3B three accelerations, temperature, three turning rates', () => {
  const s = new MotionSensor({ kind: 'mpu6500' })
  assert.deepEqual(read(s, 0x75), [0x70])
  write(s, 0x6B, 0); write(s, 0x1C, 0); write(s, 0x1B, 8)             // as KingSong sets it: 2 g and 500 degrees a second
  s.accel = [0.5, -0.25, 1]; s.gyro = [100, -50, 10]
  const [ax, ay, az, , gx, gy, gz] = words(read(s, 0x3B, 14))
  assert.deepEqual([ax, ay, az, gx, gy, gz], [8192, -4096, 16384, 6550, -3275, 655])
  write(s, 0x1C, 0x18); write(s, 0x1B, 0x18)                          // 16 g and 2,000 degrees a second
  assert.deepEqual(words(read(s, 0x3B, 14)).filter((_, k) => k !== 3), [1024, -512, 2048, 1640, -820, 164])
})
