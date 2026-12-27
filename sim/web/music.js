// The Music panel: one track, played by SoundCloud's own embedded player, and what the wheel's display still needs to draw its
// bars to it. The sound is SoundCloud's stream in SoundCloud's frame: this page cannot read it, and keeps no copy of it.
// It reaches the simulated display only if the person shares the tab's sound or lets the microphone hear the
// speakers (microphone.js). Nothing is asked of SoundCloud until the panel is opened: see Player.open.
// The pure parts, and the player with stand-ins, are tested in test/music.test.js.

// The one track. The title is as SoundCloud gives it
export const TRACK = { title: 'Transformation - Tycho Burning Man Sunrise 2026', artist: 'Tycho', url: 'https://soundcloud.com/tycho/transformation-burning-man' }

// The address of SoundCloud's player for a track (https://developers.soundcloud.com/docs/api/html5-widget): it waits for a press on play
export function playerAddress(track = TRACK) {
  return `https://w.soundcloud.com/player/?${new URLSearchParams({ url: track.url, auto_play: 'false', color: '#ff7a3d', show_artwork: 'false', show_user: 'true' })}`
}

// What the display's bars need, in order: { id, ok, text, act: the words of the button that puts it right, or null }.
// live, ready: a ride is there, and its wheel is made. real: it runs KingSong's display program; offered: there is one to
// choose. powered: the wheel is on. light: its "Music spectrum" setting, 1 or 0, undefined if not known. sound: microphone.js's mode
export function needs({ live, ready, real, offered, powered, light, sound }) {
  const display = live && real
  return [
    { id: 'display', ok: Boolean(display), text: display ? "KingSong's display program is running."
        : offered ? 'The small emulated display has no music bars. Changing it starts a new ride.'
        : "The small emulated display has no music bars, and no display program was found in this copy of the project.",
      act: display || !offered ? null : "Use KingSong's display" },
    { id: 'power', ok: Boolean(powered), text: powered ? 'The wheel is on.' : ready ? 'The wheel is off.' : 'The wheel is not ready yet.', act: !powered && ready ? 'Switch it on' : null },
    { id: 'light', ok: light !== 0, text: light === 0 ? 'Music spectrum is off.' : light === undefined ? 'Music spectrum: not known here. A new wheel has it on.' : 'Music spectrum is on.', act: light === 0 && powered ? 'Turn it on' : null },
    { id: 'sound', ok: sound === 'tab' || sound === 'live', text: sound === 'tab' ? "The display hears this tab's sound." : sound === 'live' ? "The display hears this computer's microphone." : 'The display does not hear the music yet.',
      act: sound !== 'tab' && sound !== 'live' && display ? "Share this tab's sound" : null },
  ]
}

// The needs in one sentence
export function sentence(list) {
  const missing = list.filter(need => !need.ok).length
  return missing ? `For the bars on the wheel's display, ${missing} thing${missing > 1 ? 's are' : ' is'} missing:` : "The bars on the wheel's display follow the sound."
}

// SoundCloud's player in an element of the page: a frame from their own site and nothing else, so nothing of theirs runs in
// this page or can read it. Playing and pausing is done in the frame; this page is not told of it
export class Player {
  #place; #home = null           // the element to fill, and the document its frame was made in

  constructor(place) { this.#place = place }

  get opened() { return this.#home !== null }

  // Make the frame: from here on the browser talks to SoundCloud
  open() {
    if (this.opened) return
    const document = this.#home = this.#place.ownerDocument, view = document.defaultView
    const frame = Object.assign(document.createElement('iframe'), { title: 'SoundCloud player', allow: 'encrypted-media', height: 166, src: playerAddress() })
    frame.setAttribute('frameborder', 'no'); frame.setAttribute('scrolling', 'no')
    this.#place.replaceChildren(frame)
    // a click in the frame takes the keyboard with it: it goes back to the ride. Who came with the Tab key keeps it
    let tab = false                                  // the last thing pressed in this page was the Tab key
    view.addEventListener('keydown', event => { tab = event.key === 'Tab' }, true); view.addEventListener('pointerdown', () => { tab = false }, true)
    view.addEventListener('blur', () => view.setTimeout(() => { if (document.activeElement === frame && !tab) { frame.blur(); view.focus() } }, 200))
  }

  // Call this now and then: a panel that was moved to another window has lost what its frame played, and is to be opened
  // again there. Returns whether that has happened
  follow() {
    if (!this.opened || this.#home === this.#place.ownerDocument) return false
    this.#home = null; this.#place.replaceChildren()
    return true
  }
}
