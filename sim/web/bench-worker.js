// The worker of bench.html: fetches a controller file from this copy of the repository and measures a ride with it
import { available, bytes } from './firmware.js'
import { bench, report } from '../bench.js'

self.onmessage = async ({ data }) => {
  const file = (await available()).map(f => f.file).find(f => f.includes(`_v${data.version}`))
  if (!file) return postMessage({ lines: [`no controller file for version ${data.version}: the page must be served from a copy of the repository that has them`] })
  postMessage({ lines: [file, ...report(bench(await bytes(file), data.seconds))] })
}
