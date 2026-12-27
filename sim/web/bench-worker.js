// The worker of bench.html: fetches a controller file from this copy of the repository and measures a ride with it
import { available, bytes, displayFiles, displayBytes, batteryFiles, batteryBytes, BOOTLOADER } from './firmware.js'
import { bench, report } from '../bench.js'

self.onmessage = async ({ data }) => {
  const file = (await available()).map(f => f.file).find(f => f.includes(`_v${data.version}`))
  if (!file) return postMessage({ lines: [`no controller file for version ${data.version}: the page must be served from a copy of the repository that has them`] })
  // with a display version, KingSong's display program runs too
  const shows = data.display && (await displayFiles()).map(f => f.file).find(f => f.includes(`_v${data.display}_`))
  if (data.display && !shows) return postMessage({ lines: [`no display file for version ${data.display}`] })
  // with packs, KingSong's newest battery program runs in both packs
  const cells = data.packs && (await batteryFiles())[0]?.file
  if (data.packs && !cells) return postMessage({ lines: ['no battery file, or no bootloader'] })
  const packs = cells ? { image: await batteryBytes(cells), below: await batteryBytes(BOOTLOADER) } : null
  postMessage({ lines: [file, ...(shows ? [shows] : []), ...(cells ? [cells] : []), ...report(bench(await bytes(file), data.seconds, undefined, shows ? await displayBytes(shows) : null, data.slow ? { quick: false } : undefined, packs))] })
}
