// The small Markdown reader for the changelog pages. Run with: node --test sim/web/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { render, slug } from '../markdown.js'

test('headings get the address GitHub gives them', () => {
  assert.equal(slug('2.54: tilt-back off'), '254-tilt-back-off')
  assert.equal(slug('Versions with more to say'), 'versions-with-more-to-say')
  assert.equal(render('# One\n\n### 2.39'), '<h3 id="one">One</h3><h5 id="239">2.39</h5>')
})

test('paragraphs, with bold, slanted, code and links', () => {
  assert.equal(render('A line\nand more.\n\nNext **bold** and *slanted* and `a*b*`.'),
    '<p>A line and more.</p><p>Next <b>bold</b> and <i>slanted</i> and <code>a*b*</code>.</p>')
  assert.equal(render('See [below](#254-tilt-back-off).'), '<p>See <a href="#254-tilt-back-off">below</a>.</p>')
  assert.equal(render('See [it](tilt-back.md#x) [1].', 'http://h/docs/controller/changelog.md'),
    '<p>See <a href="http://h/docs/controller/tilt-back.md#x" target="_blank" rel="noopener">it</a> [1].</p>')
})

test('nothing in the text becomes markup, and no link runs a script', () => {
  assert.equal(render('a <b> & "c" < 3'), '<p>a &lt;b&gt; &amp; &quot;c&quot; &lt; 3</p>')
  assert.equal(render('`<script>`'), '<p><code>&lt;script&gt;</code></p>')
  assert.doesNotMatch(render('[x](javascript:alert(1))'), /<a|href/)
  assert.equal(render('[x](javascript:alert)'), '<p>x</p>')
  assert.equal(render('[x](data:text/html,hi)'), '<p>x</p>')
})

test('lists, with lines that carry on', () => {
  assert.equal(render('- one\n- two\n  goes on\n\nafter'), '<ul><li>one</li><li>two goes on</li></ul><p>after</p>')
  assert.equal(render('1. one\n2. two'), '<ol><li>one</li><li>two</li></ol>')
})

test('tables', () => {
  assert.equal(render('| A | B |\n|---|---|\n| 1 | **x** |\n| `a\\|b` | |'),
    '<table><thead><tr><th>A</th><th>B</th></tr></thead><tbody><tr><td>1</td><td><b>x</b></td></tr><tr><td><code>a|b</code></td><td></td></tr></tbody></table>')
})

test("the three changelog pages are read whole: nothing of the Markdown is left over", () => {
  for (const part of ['controller', 'display', 'bms']) {
    const html = render(readFileSync(new URL(`../../../docs/${part}/changelog.md`, import.meta.url), 'utf8'), `http://h/docs/${part}/changelog.md`)
    const text = html.replace(/<code>[^]*?<\/code>/g, '').replace(/<[^>]+>/g, ' ')
    assert.doesNotMatch(text, /\*\*|\]\(|^\s*\||\|\s*$|^#+ |^- /m, part)
    assert.doesNotMatch(html, /<script|javascript:/i)
    for (const [, id] of html.matchAll(/href="#([^"]+)"/g)) assert.ok(html.includes(`id="${id}"`), `${part}: #${id} leads nowhere`)
  }
})
