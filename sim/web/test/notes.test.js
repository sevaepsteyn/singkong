// KingSong's own notes, as this project keeps them, made ready for the page. Run with: node --test sim/web/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { table, fromServer, fromList, translated } from '../notes.js'

test('a list with commas and line ends inside quotes is read as rows', () => {
  assert.deepEqual(table('a,b,c\n1,"x, y",3\n4,"two\nlines ""q""",6\n'), [
    { a: '1', b: 'x, y', c: '3' }, { a: '4', b: 'two\nlines "q"', c: '6' }])
  assert.deepEqual(table(''), [])
})

test("the controller's notes: newest first, with the list's name and the note's date", () => {
  const notes = fromServer(JSON.stringify({
    'KS-S16P': [{ firmwareName: 'KS-S16P', versionNumber: '252', createtime: '1760583461', introduction: 'speed unlimit odc 5km' }],
    'KS-S16Pt': [{ firmwareName: 'KS-S16Pt', versionNumber: '255', createtime: '1784087544', introduction: 'x' }, { firmwareName: 'KS-S16Pt', versionNumber: '253', createtime: 'soon', introduction: 'y' }],
  }))
  assert.deepEqual(notes, [
    { version: '2.55', list: 'KS-S16Pt', date: '2026-07-15', text: 'x' },
    { version: '2.53', list: 'KS-S16Pt', date: '', text: 'y' },
    { version: '2.52', list: 'KS-S16P', date: '2025-10-16', text: 'speed unlimit odc 5km' },
  ])
  assert.deepEqual(fromServer('not json'), [])
  assert.deepEqual(fromServer('{"a": 3}'), [])
})

test("the battery's and display's notes come from their lists", () => {
  assert.deepEqual(fromList('kind,name,version,id,model,compiled,created,intro,file\ndisplay,KS-S16DIS,113,41,KS-S16PRO,,2025-08-19 11:42:55,findmy,a.bin\ndisplay,KS-S16DISdb,108,18,KS-S16,,2023-10-30 17:17:40,"RGB switch\nmore",b.bin\n'), [
    { version: '1.13', list: 'KS-S16DIS', date: '2025-08-19', text: 'findmy' },
    { version: '1.08', list: 'KS-S16DISdb', date: '2023-10-30', text: 'RGB switch\nmore' },
  ])
})

test("this project's own files give a note for every version", () => {
  const read = name => readFileSync(new URL(`../../../firmware/${name}`, import.meta.url), 'utf8')
  const controller = fromServer(read('controller/release-notes.json'))
  assert.equal(controller.length, 21)                       // 20 files, and 2.42 listed a second time under KS-S16
  assert.equal(controller[0].version, '2.55')
  assert.ok(controller.every(note => note.text && /^\d{4}-\d\d-\d\d$/.test(note.date)))
  assert.equal(fromList(read('display/manifest.csv')).length, 11)
  assert.equal(fromList(read('bms/manifest.csv')).length, 21)
})

test('a note gets English beside it where this project has a translation for its list and version', () => {
  const notes = [{ version: '2.54', list: 'KS-S16P', date: '', text: '翘板' }, { version: '2.52', list: 'KS-S16P', date: '', text: 'speed' }, { version: '2.48', list: 'KS-S16PB', date: '', text: '测试' }]
  const out = translated(notes, JSON.stringify({ about: 'words', 'KS-S16P': { 254: 'Tilt-back', 248: 'not this list' }, 'KS-S16PB': { 248: 'Test' } }))
  assert.deepEqual(out.map(n => n.english), ['Tilt-back', undefined, 'Test'])
  assert.deepEqual(out.map(n => n.text), ['翘板', 'speed', '测试'])                    // KingSong's words are kept
  assert.deepEqual(translated(notes, 'not json'), notes)
})

test("every note of KingSong's in Chinese has this project's English, and no translation is left over", () => {
  const read = name => readFileSync(new URL(`../../../${name}`, import.meta.url), 'utf8')
  const english = read('docs/controller/release-notes-en.json'), notes = translated(fromServer(read('firmware/controller/release-notes.json')), english)
  const chinese = notes.filter(note => /[\u4e00-\u9fff]/.test(note.text))
  assert.equal(chinese.length, 18)
  for (const note of notes) assert.equal(Boolean(note.english), chinese.includes(note), `${note.list} ${note.version}`)
  for (const note of chinese) assert.doesNotMatch(note.english, /[\u4e00-\u9fff]/)
  const { about, ...lists } = JSON.parse(english)
  assert.equal(typeof about, 'string')
  assert.equal(Object.values(lists).reduce((n, list) => n + Object.keys(list).length, 0), chinese.length)
  // a numbered note keeps its number of items
  for (const note of chinese) assert.equal(note.english.split('\n').length, note.text.trim().split('\n').length, `${note.list} ${note.version}`)
})
