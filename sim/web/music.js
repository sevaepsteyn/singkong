// The Music panel: one track, played by SoundCloud's own embedded player, and what the wheel's display still needs to draw its
// bars to it. The sound is SoundCloud's stream in SoundCloud's frame: this page cannot read it, and keeps no copy of it.
// It reaches the simulated display only if the person shares the tab's sound or lets the microphone hear the
// speakers (microphone.js). Nothing is asked of SoundCloud until the panel is opened: see Player.open.
// The pure parts, and the player with stand-ins, are tested in test/music.test.js.

// The one track. The title is as SoundCloud gives it
export const TRACK = { title: 'Transformation - Tycho Burning Man Sunrise 2026', artist: 'Tycho', url: 'https://soundcloud.com/tycho/transformation-burning-man' }
// SoundCloud's documented script for its player: https://developers.soundcloud.com/docs/api/html5-widget
export const API = 'https://w.soundcloud.com/player/api.js'

// The address of SoundCloud's player for a track: it waits for a press on play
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

// SoundCloud's player in an element of the page. state: 'closed', 'loading', 'ready', 'playing', 'paused' or 'failed'
export class Player {
  state = 'closed'
  changed = null                 // called after every change of the state
  #place; #home = null           // the element to fill, and the document its player was made in
  #widget = null; #wanted = false                    // SoundCloud's handle on the player; play was pressed before it was ready
  #made = 0                      // counts the players made, so that an old one is not heard

  constructor(place) { this.#place = place }

  get opened() { return this.#home !== null }

  // Make the player: from here on the browser talks to SoundCloud
  open() {
    if (this.opened) return
    const document = this.#home = this.#place.ownerDocument, view = document.defaultView, made = ++this.#made
    const frame = Object.assign(document.createElement('iframe'), { title: 'SoundCloud player', allow: 'autoplay', height: 166, src: playerAddress() })
    frame.setAttribute('frameborder', 'no'); frame.setAttribute('scrolling', 'no')
    this.#place.replaceChildren(frame); this.#set('loading')
    // Take SoundCloud's handle and follow its events
    const bind = () => {
      if (made !== this.#made) return
      const widget = this.#widget = view.SC.Widget(frame), { READY, PLAY, PAUSE, FINISH, ERROR } = view.SC.Widget.Events
      const on = (event, run) => widget.bind(event, () => { if (made === this.#made) run() })
      on(READY, () => { this.#set('ready'); if (this.#wanted) { this.#wanted = false; widget.play() } })
      // a click in SoundCloud's frame takes the keyboard with it: it goes back to the ride
      const back = () => { if (document.activeElement === frame) { frame.blur(); view.focus() } }
      on(PLAY, () => { this.#set('playing'); back() }); on(PAUSE, () => { this.#set('paused'); back() })
      on(FINISH, () => this.#set('paused')); on(ERROR, () => this.#set('failed'))
    }
    if (view.SC?.Widget) { bind(); return }
    const script = Object.assign(document.createElement('script'), { src: API, onload: bind, onerror: () => { if (made === this.#made) { script.remove(); this.#close('failed') } } })
    document.head.append(script)
  }

  // Play or pause. The first press may come before the player is ready
  toggle() {
    if (this.state === 'failed') this.#close('closed')
    this.open()
    if (this.state === 'loading') this.#wanted = !this.#wanted
    else if (this.state === 'playing') this.#widget.pause()
    else this.#widget.play()
    this.changed?.()
  }

  // Whether play was pressed and is still waited for
  get waiting() { return this.#wanted }

  // Call this now and then: a panel that was moved to another window has lost its player, and is to be opened again there.
  // Returns whether that has happened
  follow() {
    if (!this.opened || this.#home === this.#place.ownerDocument) return false
    this.#close('closed')
    return true
  }

  // Take the player away
  #close(state) { this.#made++; this.#home = this.#widget = null; this.#wanted = false; this.#place.replaceChildren(); this.#set(state) }
  #set(state) { this.state = state; this.changed?.() }
}
