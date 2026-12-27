// A controller program as the simulator can run it. KingSong publishes its controller files enciphered (AES-256-CBC, a
// start block of zeros, nothing added at the end: docs/controller/encryption.md, tools/decrypt_controller.py). The page takes
// either kind of file and gives the readable program, so that nobody has to know which kind they hold.

export const KEY = '11965c6c2a7d1a182b4ce22745d948bde2abca7f36e2b24a4bb23a292acf293f'
const BASE = 0x8008000             // where the controller's program sits in the chip

// Whether these bytes begin as a controller program does: a stack address in RAM, and a start address inside the image
// with the Thumb bit set. The same test as check() in tools/decrypt_controller.py
export function startable(bytes) {
  if (bytes.length < 8) return false
  const view = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength), stack = view.getUint32(0, true), start = view.getUint32(4, true)
  return stack >= 0x20000000 && stack < 0x20020000 && (start & 1) === 1 && start >= BASE && start < BASE + bytes.length
}

// Undo KingSong's cipher. The browser's own AES always expects padding at the end, and these files have none, so one
// more block is made that deciphers to a full block of padding, and the browser takes that off again
async function deciphered(bytes) {
  const raw = Uint8Array.from(KEY.match(/../g), pair => parseInt(pair, 16))
  const key = await crypto.subtle.importKey('raw', raw, 'AES-CBC', false, ['encrypt', 'decrypt'])
  const extra = new Uint8Array(await crypto.subtle.encrypt({ name: 'AES-CBC', iv: bytes.slice(-16) }, key, new Uint8Array(0)))
  const whole = new Uint8Array(bytes.length + 16); whole.set(bytes); whole.set(extra, bytes.length)
  return new Uint8Array(await crypto.subtle.decrypt({ name: 'AES-CBC', iv: new Uint8Array(16) }, key, whole))
}

// The readable program in a file of either kind. Throws if it is neither
export async function plain(bytes) {
  if (startable(bytes)) return bytes
  if (bytes.length >= 32 && bytes.length % 16 === 0) { const out = await deciphered(bytes); if (startable(out)) return out }
  throw new Error('This is not a controller program for the S16 Pro that the simulator knows.')
}
