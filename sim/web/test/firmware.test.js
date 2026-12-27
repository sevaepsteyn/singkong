// The list of controller files the page offers when it is served from a copy of the repository that has them.
// Run: node --test sim/web/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { listed, released, runnable, BOOTLOADER } from '../firmware.js'

const MANIFEST = `file,bytes,sha256,source_file,source_sha256,checksum
KS-S16PB_v248-decrypted.bin,93184,46b3,KS-S16PB_v248.bin,4165,not filled in
KS-S16P_v237-decrypted.bin,97792,cdb7,KS-S16P_v237.bin,9e0d,matches
KS-S16Pt_v255-decrypted.bin,94720,aaaa,KS-S16Pt_v255.bin,bbbb,not filled in
KS-S16Pdb_v248-decrypted.bin,93312,cccc,KS-S16Pdb_v248.bin,dddd,not filled in
`

test('the manifest gives the files newest first, each with its version and list name', () => {
  assert.deepEqual(listed(MANIFEST), [
    { file: 'KS-S16Pt_v255-decrypted.bin', label: '2.55 (KS-S16Pt)', name: 'KS-S16Pt' },
    { file: 'KS-S16PB_v248-decrypted.bin', label: '2.48 (KS-S16PB)', name: 'KS-S16PB' },
    { file: 'KS-S16Pdb_v248-decrypted.bin', label: '2.48 (KS-S16Pdb)', name: 'KS-S16Pdb' },
    { file: 'KS-S16P_v237-decrypted.bin', label: '2.37 (KS-S16P)', name: 'KS-S16P' },
  ])
})

test('lines that are not controller files are left out, and an empty manifest gives nothing', () => {
  assert.deepEqual(listed('file,bytes\nnotes.txt,12\n\n'), [])
  assert.deepEqual(listed(''), [])
})

test('the battery and display lists give each program in the list\'s order, with what the part calls itself', () => {
  const bms = `kind,name,version,id,model,compiled,created,intro,file,sha256,url
bms,KSS16+A,219,1049,KS-S16PRO,3062,2026-11-13 18:26:53,"Increase the threshold, a little",KSS16+A_v219_id1049.bin,89d8,https://example.invalid/a.bin
bms,KSS16+B_Temp1_2,318,1041,KS-S16PRO,3062,2026-11-09 13:45:51,Temp1_2,KSS16+B_Temp1_2_v318_id1041.bin,ddc1,https://example.invalid/b.bin
`
  assert.deepEqual(released(bms), [
    { name: 'KSS16+A', version: [2, 19], compiled: '3062', label: '2.19 (KSS16+A)' },
    { name: 'KSS16+B_Temp1_2', version: [3, 18], compiled: '3062', label: '3.18 (KSS16+B_Temp1_2)' },
  ])
  assert.deepEqual(released('kind,name,version,id,model,compiled\ndisplay,KS-S16DIS,113,41,KS-S16PRO,,2025-08-19\n'), [{ name: 'KS-S16DIS', version: [1, 13], compiled: '', label: '1.13 (KS-S16DIS)', name: 'KS-S16DIS' }])
  assert.deepEqual(released(''), [])
})

test('of the battery files, only those that the simulated battery chip can run are offered, 2.19 first, and none without the bootloader', () => {
  const file = name => ({ file: `${name}.bin` }), held = ['KSS16+B_Temp1_2_v318_id1041', 'KSS16pA_v218_id865', 'KSS16+A_v218_id1032', 'KSS16+A_v191_id853', 'KSS16+A_v219_id1049'].map(file)
  assert.deepEqual(runnable([...held, { file: BOOTLOADER }]).map(f => f.file), ['KSS16+A_v219_id1049.bin', 'KSS16+A_v218_id1032.bin', 'KSS16+B_Temp1_2_v318_id1041.bin'])
  assert.deepEqual(runnable(held), []); assert.deepEqual(runnable([]), [])
})
