// A small reader for the Markdown that this project's changelog pages use: headings, paragraphs, lists, tables, and in
// a line bold, slanted, code and links. It gives HTML as text. Every character of the page is escaped first, so nothing
// in a page can become markup of its own, and a link is kept only if it leads to a page (http, https, or a path).

// The text with HTML's own characters made harmless
function plain(text) { return text.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;').replace(/"/g, '&quot;') }

// The address GitHub gives a heading: small letters, spaces to dashes, other marks dropped
export function slug(text) { return text.toLowerCase().replace(/[^\w\s-]/g, '').trim().replace(/\s+/g, '-') }

// One link: inside the page for "#…", else in a tab of its own, its address taken from the page's own (base)
function link(words, address, base) {
  if (address.startsWith('#')) return `<a href="${plain(address)}">${words}</a>`
  if (/^[a-z][\w+.-]*:/i.test(address) && !/^https?:/i.test(address)) return words
  let whole = address
  try { if (base) whole = new URL(address, base).href } catch { return words }
  return `<a href="${plain(whole)}" target="_blank" rel="noopener">${words}</a>`
}

// One line's worth of text: code first, so that nothing inside it is read as a mark, then links, bold and slanted
function inline(text, base) {
  return text.split(/(`[^`]+`)/).map(piece => {
    if (/^`[^`]+`$/.test(piece)) return `<code>${plain(piece.slice(1, -1))}</code>`
    return plain(piece)
      .replace(/\[([^\]]+)\]\(([^()\s]+)\)/g, (_, words, address) => link(words, address.replace(/&amp;/g, '&'), base))
      .replace(/\*\*([^*]+)\*\*/g, '<b>$1</b>')
      .replace(/\*([^*\s][^*]*)\*/g, '<i>$1</i>')
  }).join('')
}

// A table's line → its cells. A bar inside code, written \|, is not a cell's edge
function cells(line) {
  return line.trim().replace(/^\||\|$/g, '').split(/(?<!\\)\|/).map(cell => cell.trim().replace(/\\\|/g, '|'))
}

// The whole page → HTML. base is the page's own address, for its links to other pages. The page's "#" becomes h3,
// since the panel's own heading is h2
export function render(text, base) {
  const lines = text.replace(/\r/g, '').split('\n'), out = []
  let k = 0
  const more = () => k < lines.length
  while (more()) {
    const line = lines[k]
    const heading = line.match(/^(#{1,4}) +(.*)$/)
    if (!line.trim()) k++
    else if (heading) { const level = heading[1].length + 2; out.push(`<h${level} id="${slug(heading[2])}">${inline(heading[2], base)}</h${level}>`); k++ }
    else if (/^\|/.test(line) && /^\|[\s:|-]+\|$/.test(lines[k + 1] ?? '')) {
      const head = cells(line), rows = []
      for (k += 2; more() && /^\|/.test(lines[k]); k++) rows.push(cells(lines[k]))
      const row = (list, tag) => `<tr>${list.map(cell => `<${tag}>${inline(cell, base)}</${tag}>`).join('')}</tr>`
      out.push(`<table><thead>${row(head, 'th')}</thead><tbody>${rows.map(r => row(r, 'td')).join('')}</tbody></table>`)
    } else if (/^(- |\d+\. )/.test(line)) {
      const numbered = /^\d/.test(line), mark = numbered ? /^\d+\. / : /^- /, items = []
      for (; more() && (mark.test(lines[k]) || (/^ +\S/.test(lines[k]) && items.length)); k++)
        if (mark.test(lines[k])) items.push(lines[k].replace(mark, '')); else items[items.length - 1] += ' ' + lines[k].trim()
      out.push(`<${numbered ? 'ol' : 'ul'}>${items.map(item => `<li>${inline(item, base)}</li>`).join('')}</${numbered ? 'ol' : 'ul'}>`)
    } else {
      const words = []
      for (; more() && lines[k].trim() && !/^(#{1,4} |- |\d+\. |\|)/.test(lines[k]); k++) words.push(lines[k].trim())
      out.push(`<p>${inline(words.join(' '), base)}</p>`)
    }
  }
  return out.join('')
}
