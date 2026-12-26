// The list of controller files the page offers when it is served from a copy of the repository that has them.
// Run: node --test sim/web/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { listed } from '../firmware.js'

const MANIFEST = `file,bytes,sha256,source_file,source_sha256,checksum
KS-S16PB_v248-decrypted.bin,93184,46b3,KS-S16PB_v248.bin,4165,not filled in
KS-S16P_v237-decrypted.bin,97792,cdb7,KS-S16P_v237.bin,9e0d,matches
KS-S16Pt_v255-decrypted.bin,94720,aaaa,KS-S16Pt_v255.bin,bbbb,not filled in
KS-S16Pdb_v248-decrypted.bin,93312,cccc,KS-S16Pdb_v248.bin,dddd,not filled in
`

test('the manifest gives the files newest first, each with its version and list name', () => {
  assert.deepEqual(listed(MANIFEST), [
    { file: 'KS-S16Pt_v255-decrypted.bin', label: '2.55 (KS-S16Pt)' },
    { file: 'KS-S16PB_v248-decrypted.bin', label: '2.48 (KS-S16PB)' },
    { file: 'KS-S16Pdb_v248-decrypted.bin', label: '2.48 (KS-S16Pdb)' },
    { file: 'KS-S16P_v237-decrypted.bin', label: '2.37 (KS-S16P)' },
  ])
})

test('lines that are not controller files are left out, and an empty manifest gives nothing', () => {
  assert.deepEqual(listed('file,bytes\nnotes.txt,12\n\n'), [])
  assert.deepEqual(listed(''), [])
})
