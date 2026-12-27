// The controller files the page can offer by itself. KingSong's programs are not part of this project, but a copy of the
// repository that has fetched and decrypted them holds them in firmware/controller/, with a list in manifest-decrypted.csv.
// When the page is served from the top of such a copy, it reads that list and offers the files that are really there.

// Where the files are, seen from this page: sim/web/ → firmware/controller/
export const FOLDER = new URL('../../firmware/controller/', import.meta.url)

// The files a manifest names, newest version first: [{ file, label, name }], the label as "2.55 (KS-S16Pt)" and the
// name that of KingSong's list, "KS-S16Pt"
export function listed(manifest) {
  const found = []
  for (const line of manifest.split('\n')) {
    const match = line.match(/^((KS-S16\w*)_v(\d)(\d+)-decrypted\.bin),/)
    if (match) found.push({ file: match[1], label: `${match[3]}.${match[4]} (${match[2]})`, name: match[2], version: Number(match[3] + match[4]) })
  }
  return found.sort((a, b) => b.version - a.version || (a.file < b.file ? -1 : 1)).map(({ file, label, name }) => ({ file, label, name }))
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

// The battery or display programs a manifest of this project names (firmware/bms/manifest.csv, firmware/display/manifest.csv),
// in its order: [{ name, version: [whole, hundredths], compiled, label }]. Those lists are part of the project; the programs are not
export function released(manifest) {
  const found = []
  for (const line of manifest.split('\n').slice(1)) {
    const [kind, name, version, , , compiled = ''] = line.split(',')
    if (!name || !/^\d+$/.test(version ?? '')) continue
    const whole = Math.floor(version / 100), hundredths = version % 100
    found.push({ name, version: [whole, hundredths], compiled, label: `${whole}.${String(hundredths).padStart(2, '0')} (${name})` })
  }
  return found
}

// The program files a manifest of this project names, in its order: [{ file, label, name }], the label as "1.13 (KS-S16DIS)".
// A record starts a line with kind, name and a version number; its words may run over several lines, in quotes
export function programs(manifest) {
  const found = []
  for (const [, name, version, file] of manifest.matchAll(/^\w+,([^,\n]+),(\d+),[^]*?,([\w+.-]+\.bin),[0-9a-f]+,/gm))
    found.push({ file, label: `${Math.floor(version / 100)}.${String(version % 100).padStart(2, '0')} (${name})`, name })
  return found
}

// The display programs this copy of the project really holds (firmware/display/), in the manifest's order. KingSong's
// programs are not part of the project: [] unless they were fetched
export const displayFiles = () => held('display')

// The battery programs that the simulator's battery chip can run: the eight that know the DVC1124 (docs/bms/chips.md), 2.19 first; and the bootloader
// that each starts in
const RUNS = ['KSS16+A_v219_id1049', 'KSS16+A_v218_id1032', 'KSS16+A_v217_id1012', 'KSS16+A_afe_v214_id945', 'KSS16+B_Temp1_2_v318_id1041', 'KSS16+B_Temp2_v317_id1025', 'KSS16+B_Temp4_v316_id997', 'KSS16BA_Working_powe_v314_id970'].map(name => `${name}.bin`)
export const BOOTLOADER = 'KSS16+Boot_v28_id763.bin'
// Those of a list of files that can be run, in that order; none without the bootloader
export const runnable = files => files.some(f => f.file === BOOTLOADER) ? RUNS.flatMap(name => files.find(f => f.file === name) ?? []) : []
export const batteryFiles = async () => runnable(await held('bms'))

// The program files of one part that this copy holds
async function held(kind) {
  try {
    const folder = new URL(`../${kind}/`, FOLDER), answer = await fetch(new URL('manifest.csv', folder))
    if (!answer.ok) return []
    const files = programs(await answer.text())
    const there = await Promise.all(files.map(f => fetch(new URL(f.file, folder), { method: 'HEAD' }).then(r => r.ok, () => false)))
    return files.filter((_, k) => there[k])
  } catch { return [] }
}

// One display file's bytes, and one battery file's
export const displayBytes = file => read('display', file)
export const batteryBytes = file => read('bms', file)
const read = async (kind, file) => new Uint8Array(await (await fetch(new URL(`../${kind}/${file}`, FOLDER))).arrayBuffer())

// The list for one part, 'bms' or 'display'. Gives [] when the page is not served from a copy of the project
export async function parts(kind) {
  try { const answer = await fetch(new URL(`../${kind}/manifest.csv`, FOLDER)); return answer.ok ? released(await answer.text()) : [] } catch { return [] }
}
