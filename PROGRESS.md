# Progress: branch `music`

**Goal** (the owner's words): "a play button that opens a widget that's a mini music player, for now only for
https://soundcloud.com/tycho/transformation-burning-man, that audio should be routed to the unicycle so the EQ works".
The "EQ" is the bars that KingSong's display program draws from its microphone input.

## Plan
1. A round play button beside the speaker, opening a Music panel (`sim/web/music.js`) with SoundCloud's own embedded player.
2. The sound to the simulated display: the browser's "share this tab" with sound, into the path the microphone uses
   (`sim/web/microphone.js`); the computer's microphone as the other way.
3. In the panel, what the bars still need, each with a button: KingSong's display program, the wheel on, Music spectrum, the sound.
4. Tests of the pure parts, a look in Chrome, docs.

## State, 2026-12-26
- Doing now: writing `music.js` and its tests.
- Found: SoundCloud's terms allow its embedded player on other sites, but also say "You must not copy, rip or capture"
  its content. Whether that covers a capture that keeps nothing is a question for the owner.
