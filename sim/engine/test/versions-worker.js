// One worker thread of test/versions.js: runs the named job for each file it is given.
import { parentPort } from 'node:worker_threads'
parentPort.on('message', async ({ k, url, job, file, extra }) => {
  try { parentPort.postMessage({ k, result: await (await import(url))[job](file, extra) }) }
  catch (error) { parentPort.postMessage({ k, error: error.stack ?? String(error) }) }
})
