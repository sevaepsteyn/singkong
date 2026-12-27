// What the page calls each version of a program, and which one it starts with. KingSong's server marks no file as
// stable or test: every file has the same status there. All that tells versions apart is the name of the list a file is
// on (docs/controller/versions.md, "What the list names may mean"), so each standing here says how it is known.

// A list's name → { status: 'stable' | 'test' | 'unknown', basis }
export function standing(name) {
  if (name === 'KS-S16P' || name === 'KS-S16DIS') return { status: 'stable', basis: 'main list' }
  if (name === 'KS-S16Pt') return { status: 'test', basis: 'guessed' }              // the t is likely "test": a guess from the name
  if (name === 'KS-S16PB') return { status: 'test', basis: "KingSong's note" }      // its note says "… update test"
  if (/^KS-S16(P|DIS)\w+$/.test(name ?? '')) return { status: 'unknown', basis: 'side list' }
  return { status: 'unknown', basis: 'not in a list we know' }
}

// The same in a few words, for a selector: "test (guessed)"
export function tag(name) { const { status, basis } = standing(name); return `${status} (${basis})` }

// What each standing means, said in the page next to the selector
export const WORDS = {
  stable: "Stable (main list): the file is on KingSong's main list for this part. KingSong does not call any version stable; this is the list with most versions and the usual release notes.",
  test: "Test: for the list KS-S16Pt (2.53 and 2.55) this is a guess from the name, not KingSong's word. For KS-S16PB, KingSong's own note says test.",
  unknown: 'Unknown: a side list whose purpose KingSong does not explain, or a file chosen by hand.',
}

// Which of the files, newest first, is the newest that is stable; if none is, the newest. -1 for none. The page starts
// with it for the display. For the controller it starts with the newest of all, 2.55 (the owner's choice)
export function preferred(files) {
  const stable = files.findIndex(file => standing(file.name).status === 'stable')
  return stable >= 0 ? stable : files.length ? 0 : -1
}
