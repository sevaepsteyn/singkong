// What KingSong's display program itself puts on its pins, made ready for drawing: the worker sends the four light strips
// as bytes, three for each LED in the order they go down the wire (green, red, blue). Nothing here is made up, except
// where the strips are on the wheel: that is not known, so the model's two strips are given the average of all four.

// The colour of LED n of a strip: red, green, blue from 0 to 1
export function led(strip, n) { return [strip[3 * n + 1] / 255, strip[3 * n] / 255, strip[3 * n + 2] / 255] }

// How many LEDs a strip has
export const count = strip => Math.floor(strip.length / 3)

// The average colour of all the LEDs of these strips, dark ones included
export function average(strips) {
  const sum = [0, 0, 0]
  let leds = 0
  for (const strip of strips) for (let n = 0; n < count(strip); n++) { const c = led(strip, n); sum[0] += c[0]; sum[1] += c[1]; sum[2] += c[2]; leds++ }
  return leds ? sum.map(v => v / leds) : [0, 0, 0]
}

// The colours for the 3D model's two strips, as screen.js gives them: { left, right }. LEDs shine too brightly to be averaged
// with the dark ones for a model's strip, so the average is scaled until its strongest part is as bright as the brightest LED's
export function sides(strips) {
  const mean = average(strips), top = Math.max(...mean)
  let brightest = 0
  for (const strip of strips) for (const byte of strip) if (byte > brightest) brightest = byte
  const colour = top > 0 ? mean.map(v => v / top * brightest / 255) : [0, 0, 0]
  return { left: colour, right: colour }
}

// Draw the strips on a canvas: one line of small squares for each strip, the first LED on the left
export function drawStrips(canvas, strips) {
  const c = canvas.getContext('2d'), most = Math.max(1, ...strips.map(count)), cell = canvas.width / most, line = canvas.height / Math.max(1, strips.length)
  c.fillStyle = '#05050a'; c.fillRect(0, 0, canvas.width, canvas.height)
  strips.forEach((strip, k) => {
    for (let n = 0; n < count(strip); n++) {
      const colour = led(strip, n)
      if (!colour.some(v => v)) continue
      c.fillStyle = `rgb(${colour.map(v => Math.round(v * 255)).join()})`
      c.fillRect(n * cell, k * line + 1, Math.max(1, cell - 0.5), line - 2)
    }
  })
}
