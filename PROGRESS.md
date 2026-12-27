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
- **Done:** all four steps of the plan. The write-up is in [simulator.md](docs/simulator.md#the-music-panel), sources 110 to 115.
- **Doing now:** nothing; ready for a look by the owner and a merge.
- **Tests run,** one file at a time, all passing: `music`, `microphone`, `architecture`, `choices`, `settings`, `popout` in `sim/web/test/`.
  `verify.py` was not run (the merge runs `--changed`).
- **Not checked, needs the owner:** the browser's real sharing question and the track's real sound on the display; the microphone hearing the speakers.
- **Open, for the owner:** SoundCloud's terms say "You must not copy, rip or capture" its content. Whether that covers sound that is only listened to is not clear.
- **Look at it:** `python3 tools/serve.py 8317` here, then http://127.0.0.1:8317/
