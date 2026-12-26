// The controller files the page can offer by itself. KingSong's programs are not part of this project, but a copy of the
// repository that has fetched and decrypted them holds them in firmware/controller/, with a list in manifest-decrypted.csv.
// When the page is served from the top of such a copy, it reads that list and offers the files that are really there.

// Where the files are, seen from this page: sim/web/ → firmware/controller/
export const FOLDER = new URL('../../firmware/controller/', import.meta.url)

// The files a manifest names, newest version first: [{ file, label }], the label as "2.55 (KS-S16Pt)"
export function listed(manifest) {
  const found = []
  for (const line of manifest.split('\n')) {
    const match = line.match(/^((KS-S16\w*)_v(\d)(\d+)-decrypted\.bin),/)
    if (match) found.push({ file: match[1], label: `${match[3]}.${match[4]} (${match[2]})`, version: Number(match[3] + match[4]) })
  }
  return found.sort((a, b) => b.version - a.version || (a.file < b.file ? -1 : 1)).map(({ file, label }) => ({ file, label }))
}

// The listed files that the server really has. Gives [] when the page is not served from such a copy
export async function available() {
  try {
    const answer = await fetch(new URL('manifest-decrypted.csv', FOLDER))
    if (!answer.ok) return []
    const files = listed(await answer.text())
    const there = await Promise.all(files.map(f => fetch(new URL(f.file, FOLDER), { method: 'HEAD' }).then(r => r.ok, () => false)))
    return files.filter((_, k) => there[k])
  } catch { return [] }
}

// One file's bytes
export async function bytes(file) { return new Uint8Array(await (await fetch(new URL(file, FOLDER))).arrayBuffer()) }
