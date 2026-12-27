// What the page does with the real display program's pictures, as far as it can be checked without a browser: the list of
// display files, the strips' colours, and a whole worker's worth of ride with both chips. Run: node --test sim/web/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { programs } from '../firmware.js'
import { led, count, average, sides, drawStrips } from '../real.js'

const MANIFEST = `kind,name,version,id,model,compiled,created,intro,file,sha256,url
display,KS-S16DIS,113,41,KS-S16PRO,,2025-08-19 11:42:55,findmy,KS-S16DIS_v113_id41.bin,2fd8,https://example.invalid/a$1.bin
display,KS-S16DISdb,108,18,KS-S16,,2023-11-01 10:00:00,"a, b",KS-S16DISdb_v108_id18.bin,6fa4,https://example.invalid/b.bin
display,KS-S16DIS,107,15,KS-S16,,2023-10-09 14:37:42,"two lines,;
of words.",KS-S16DIS_v107_id15.bin,e2bd,https://example.invalid/d.bin
bms,KSS16+B_Temp1_2,318,1041,KS-S16PRO,3062,2026-11-09 13:45:51,Temp1_2,KSS16+B_Temp1_2_v318_id1041.bin,ddc1,https://example.invalid/c.bin
`

test('a manifest gives each program\'s file and a name to show, in its order', () => {
  assert.deepEqual(programs(MANIFEST), [
    { file: 'KS-S16DIS_v113_id41.bin', label: '1.13 (KS-S16DIS)', name: 'KS-S16DIS' },
    { file: 'KS-S16DISdb_v108_id18.bin', label: '1.08 (KS-S16DISdb)', name: 'KS-S16DISdb' },
    { file: 'KS-S16DIS_v107_id15.bin', label: '1.07 (KS-S16DIS)', name: 'KS-S16DIS' },       // its words go over two lines of the file, in quotes
    { file: 'KSS16+B_Temp1_2_v318_id1041.bin', label: '3.18 (KSS16+B_Temp1_2)', name: 'KSS16+B_Temp1_2' },
  ])
  assert.deepEqual(programs(''), [])
  assert.deepEqual(programs('kind,name,version\ndisplay,KS-S16DIS,113\n'), [])
  assert.deepEqual(programs('kind,name,version,file,sha256,url\ndisplay,KS-S16DIS,new,a.bin,2fd8,x\n'), [])     // a version that is no number
})

// Two strips of two LEDs, as bytes on the wire: green, red, blue
const STRIPS = [Uint8Array.of(0x33, 0xCC, 0x00, 0, 0, 0), Uint8Array.of(0, 0, 0xFF, 0, 0, 0)]

test('an LED\'s bytes come in the order green, red, blue', () => {
  assert.deepEqual(led(STRIPS[0], 0), [0.8, 0.2, 0])
  assert.deepEqual(led(STRIPS[1], 0), [0, 0, 1])
  assert.deepEqual(led(STRIPS[0], 1), [0, 0, 0])
  assert.equal(count(STRIPS[0]), 2)
  assert.equal(count(Uint8Array.of(1, 2, 3, 4)), 1)        // a part of an LED does not count
})

test('the average is over every LED of every strip, the dark ones too', () => {
  assert.deepEqual(average(STRIPS), [0.2, 0.05, 0.25])
  assert.deepEqual(average([]), [0, 0, 0])
})

test('the model\'s two strips get the average colour, as bright as the brightest LED; dark strips give dark', () => {
  const { left, right } = sides(STRIPS)
  assert.deepEqual(left, right)
  // the average 0.2, 0.05, 0.25 scaled so that its strongest part is 1: the brightest byte is FF
  left.forEach((v, k) => assert.ok(Math.abs(v - [0.8, 0.2, 1][k]) < 1e-9, `${left}`))
  // one LED of two lit at 33 CC 00: the average 0.4, 0.1, 0 becomes 0.8, 0.2, 0, since the brightest byte is CC
  sides([STRIPS[0]]).left.forEach((v, k) => assert.ok(Math.abs(v - [0.8, 0.2, 0][k]) < 1e-9))
  assert.deepEqual(sides([new Uint8Array(6)]), { left: [0, 0, 0], right: [0, 0, 0] })
})

test('the strips are drawn one line each, a square for each lit LED in its colour', () => {
  const drawn = []
  const context = { set fillStyle(v) { this.colour = v }, fillRect(x, y, w, h) { drawn.push([this.colour, x, y, w, h]) } }
  drawStrips({ width: 40, height: 20, getContext: () => context }, STRIPS)
  assert.deepEqual(drawn, [['#05050a', 0, 0, 40, 20], ['rgb(204,51,0)', 0, 1, 19.5, 8], ['rgb(0,0,255)', 0, 11, 19.5, 8]])
})
