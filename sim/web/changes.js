// The Changelog panel: for the controller, the display or the battery, KingSong's own notes and, apart from them, what
// this project found. Both are read from this copy of the project as the page reads the firmware lists: KingSong's
// notes from firmware/ (release-notes.json, and the intro column of the display's and battery's lists), ours from
// docs/<part>/changelog.md. The two are never mixed: each has its own heading and its own half of the panel.
import { fromServer, fromList, translated } from './notes.js'
import { render } from './markdown.js'

const TOP = new URL('../../', import.meta.url)                                         // the top folder of the project, seen from sim/web/
const THEIRS = { controller: 'firmware/controller/release-notes.json', display: 'firmware/display/manifest.csv', bms: 'firmware/bms/manifest.csv' }
const ABSENT = 'Not here: this page is not served from a copy of the project that has this file.'

// A file of the project as text, or null when the server does not have it
async function text(path) { try { const answer = await fetch(new URL(path, TOP)); return answer.ok ? await answer.text() : null } catch { return null } }

// Sets the panel up. $ finds an element by its id (in the page or in a window of its own). Gives show(part, version):
// open the panel on that part, at that version ("2.54") if it is given
export function changelog($) {
  const kept = {}                                                                      // part → { notes, html }, read once
  let asked = 0
  // A line of plain words in an element
  const say = (element, words) => { const p = document.createElement('p'); p.className = 'quiet'; p.textContent = words; element.replaceChildren(p) }
  // Show KingSong's notes for the chosen version, and mark its rows in our tables
  function point(version) {
    for (const marked of $('changes-body').querySelectorAll('.chosen')) marked.classList.remove('chosen')
    // with a version chosen only its notes are shown, so that our part is close below; "All versions" shows every note
    for (const note of $('changes-theirs').querySelectorAll('.note-of')) note.hidden = Boolean(version) && note.dataset.version !== version
    $('changes-body').scrollTop = 0
    if (!version) return
    for (const cell of $('changes-ours').querySelectorAll('td:first-child')) if (cell.textContent.startsWith(version)) cell.parentNode.classList.add('chosen')
  }
  // Fill the panel for a part
  async function show(part, version) {
    const turn = ++asked
    $('changes-part').value = part
    $('changes').hidden = false
    if (!kept[part]) {
      say($('changes-theirs'), 'Reading…'); say($('changes-ours'), 'Reading…')
      // KingSong's controller notes are mostly in Chinese: this project's own English goes beside them
      const [theirs, ours, english] = await Promise.all([text(THEIRS[part]), text(`docs/${part}/changelog.md`), part === 'controller' ? text('docs/controller/release-notes-en.json') : null])
      kept[part] = { notes: theirs === null ? null : part === 'controller' ? translated(fromServer(theirs), english ?? '') : fromList(theirs), html: ours === null ? null : render(ours, new URL(`docs/${part}/changelog.md`, TOP).href) }
    }
    if (turn !== asked) return
    const { notes, html } = kept[part]
    if (!notes?.length) say($('changes-theirs'), notes ? `No notes were found in ${THEIRS[part]}.` : `${ABSENT} (${THEIRS[part]})`)
    else $('changes-theirs').replaceChildren(...notes.map(note => {
      const item = document.createElement('div'), head = document.createElement('b')
      item.className = 'note-of'; item.dataset.version = note.version
      head.textContent = `${note.version} (${note.list})${note.date ? `, KingSong's note of ${note.date}` : ''}`
      if (note.english) {
        const ours = document.createElement('span'), theirs = document.createElement('span')
        ours.className = 'in-english'; ours.textContent = `${note.english}\n(our translation)`
        theirs.className = 'quiet as-written'; theirs.lang = 'zh'; theirs.textContent = note.text
        item.append(head, ours, theirs)
      } else item.append(head, note.text || '(no words)')
      return item
    }))
    if (html === null) say($('changes-ours'), `${ABSENT} (docs/${part}/changelog.md)`)
    else {
      $('changes-ours').innerHTML = html                                               // made by markdown.js, which escapes every character of the page
      // the headings' names are kept apart from the page's own ids
      for (const named of $('changes-ours').querySelectorAll('[id]')) { named.dataset.anchor = named.id; named.removeAttribute('id') }
    }
    const versions = [...new Set((notes ?? []).map(note => note.version))]
    $('changes-version').replaceChildren(new Option('All versions', ''), ...versions.map(v => new Option(v, v)))
    $('changes-version').value = versions.includes(version) ? version : ''
    point($('changes-version').value)
  }
  $('changes-part').addEventListener('change', () => show($('changes-part').value))
  $('changes-version').addEventListener('change', () => point($('changes-version').value))
  // A link to a heading of the page moves within the panel, wherever the panel is
  $('changes-ours').addEventListener('click', click => {
    const link = click.target.closest('a[href^="#"]')
    if (!link) return
    click.preventDefault()
    const id = decodeURIComponent(link.getAttribute('href').slice(1))
    ;[...$('changes-ours').querySelectorAll('[data-anchor]')].find(item => item.dataset.anchor === id)?.scrollIntoView({ block: 'start' })
  })
  return show
}
