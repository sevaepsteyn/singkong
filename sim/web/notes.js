// KingSong's own notes on its versions, read from the files this project keeps: firmware/controller/release-notes.json
// (what KingSong's server answers) and the intro column of firmware/bms/manifest.csv and firmware/display/manifest.csv.
// Each note comes out as { version: '2.54', list, date: 'YYYY-MM-DD' or '', text }, the text as KingSong wrote it.

// A version number as the lists hold it, 254, in the usual form, 2.54
function dotted(number) { return `${Math.floor(number / 100)}.${String(number % 100).padStart(2, '0')}` }

// A list in CSV, with commas, quotes and line ends allowed inside quotes → one object for each row, by the heading's names
export function table(csv) {
  const rows = [[]]
  let field = '', quoted = false
  for (let k = 0; k < csv.length; k++) {
    const c = csv[k]
    if (quoted) { if (c !== '"') field += c; else if (csv[k + 1] === '"') { field += '"'; k++ } else quoted = false }
    else if (c === '"') quoted = true
    else if (c === ',') { rows.at(-1).push(field); field = '' }
    else if (c === '\n') { rows.at(-1).push(field); field = ''; rows.push([]) }
    else if (c !== '\r') field += c
  }
  if (field || rows.at(-1).length) rows.at(-1).push(field)
  const [names, ...rest] = rows.filter(row => row.length > 1 || row[0])
  return names ? rest.map(row => Object.fromEntries(names.map((name, k) => [name, row[k] ?? '']))) : []
}

// The controller's notes from the saved answer of KingSong's server, newest version first. The date is the note's own
// time there, as a day in UTC. Gives [] for anything that is not such an answer
export function fromServer(json) {
  let lists
  try { lists = JSON.parse(json) } catch { return [] }
  const notes = []
  for (const list of Object.values(lists ?? {})) for (const entry of Array.isArray(list) ? list : []) {
    const number = Number(entry?.versionNumber), seconds = Number(entry?.createtime)
    if (!Number.isInteger(number)) continue
    notes.push({ version: dotted(number), list: String(entry.firmwareName ?? ''), date: Number.isFinite(seconds) ? new Date(seconds * 1000).toISOString().slice(0, 10) : '', text: String(entry.introduction ?? '') })
  }
  return notes.sort((a, b) => Number(b.version) - Number(a.version) || (b.date < a.date ? -1 : 1))
}

// The same notes with this project's own English beside KingSong's words where it has one (docs/controller/release-notes-en.json,
// by list name and version number as the server gives it): each such note gets `english`. Anything else in that file is passed over
export function translated(notes, json) {
  let english
  try { english = JSON.parse(json) } catch { return notes }
  return notes.map(note => {
    const words = english?.[note.list]?.[note.version.replace('.', '').replace(/^0+/, '')]
    return typeof words === 'string' && words ? { ...note, english: words } : note
  })
}

// The battery's or display's notes from this project's list of that part, in the list's order (newest first)
export function fromList(csv) {
  return table(csv).filter(row => /^\d+$/.test(row.version)).map(row => ({ version: dotted(Number(row.version)), list: row.name, date: (row.created ?? '').slice(0, 10), text: row.intro ?? '' }))
}
