# Progress: main

Larger work is done on branches, each in its own worktree with its own `PROGRESS.md`: see [AGENTS.md](AGENTS.md#worktrees-and-progress).

## Branches in progress
| Branch | Worktree | What it is for | State on 2026-12-26 |
|---|---|---|---|
| `rename-app` | `worktrees/rename-app` | Move `app/` to `software/android/softtuner/` | Done and up to date with main at `dd8cec2`. **Parked by the owner**: not important now. Its full verify is owed (a complete run, as the move changes every check's record). After a merge, move the ignored files in the main folder by hand (see its `PROGRESS.md`) |
| `real-parts` | `worktrees/real-parts` | Running KingSong's battery and display programs in the simulator | Display stages and charging merged. An agent (Opus 5.6, medium) is on the battery program: stage B0, the probe run of battery 2.19, is built and being written up; then B1 |
| `real-display` | `worktrees/real-display` | The real display: the strip timers' cost, the computer's microphone as its input | The strip-timer speed-up and the microphone input are finished and passed their own full verify at `ba040ff`. Nine files conflict with main now: an agent is bringing the branch up to main, then it can be merged |
| `bluetooth` | `worktrees/bluetooth` | A real phone app connected to the simulator over Bluetooth | Merged three times (see below). Nothing in hand. Not checked: the changed helper on the real radio; a real phone with the page link or the audit log |
| `architecture` | `worktrees/architecture` | The Architecture panel; panels that pop out into their own windows | Merged four times (see below). Nothing in hand |
| `suspension` | `worktrees/suspension` | A fuller suspension: the real hardware as far as public sources show, linkage, adjusters, coupling to the ride, a widget | Stage 1 merged (see below). Stage 2 (the tyre as a spring, bumpers, friction) is drafted outside the branch; it waits for the owner's answers on the adjusters, the spring's marking and the measured sag |
| `code-reading` | `worktrees/code-reading` | Two open questions read in KingSong's code: the converter input that is never read, the strips' LED counts | Merged (see below). Nothing in hand |
| `3d-models` | `worktrees/3d-models` | The wheel at 33 kg, the tests' rider brought into line with the riders | Merged three times (see below): the 33 kg wheel, then the fall picture and four riders. Nothing in hand. Open: whether the test rides take the default rider; with its inertia 2.37 to 2.53 swing their pedals at speed, and the page's riders do so today |
| `app-settings` | `worktrees/app-settings` | An App settings panel | Merged twice (see below). Nothing in hand. Open for the owner: a linked phone also gets the wheel's answers to the panel's commands |
| `firmware-bugs` | `worktrees/firmware-bugs` | Faults in the controller's program, checked in the emulator and the simulator | Findings committed. **Left out of every merge for now, by the owner's word** |

The checking rules are loosened for now ([AGENTS.md](AGENTS.md#rules)): a branch is merged once `--changed` passes on it
with main merged in, run by whoever merges; agents run only the tests of the files they touched; no full run is made
unless the owner asks. Worktrees and
branches stay after a merge, for more work. Branches stay on this computer; only main is pushed. New agents run on
Opus 5.6 at medium effort, by the owner's word.

## Merged
- `second-opinion` on 2026-12-26: the rp2040js second opinion on the interrupt rules and the notes on Unicorn. Checked before the merge: its engine test (12 pass), its new probe test, the doc links.
- `verify-speed` on 2026-12-26: `verify.py` runs only what a change calls for, remembers passes, limits its processes, and lets one heavy run go at a time. See [Checking](docs/tools.md#checking).
- `web-performance` on 2026-12-26: the 3D view draws in fewer calls, the worker posts a state per step and gives way between steps. Its worktree stays for more work.
- `sim-performance` on 2026-12-26: hot code is translated to JavaScript functions; a ride runs about 1.9 times faster in Node. Its worktree stays for more work.
- `bluetooth` on 2026-12-26: the study, a Swift helper that makes this Mac the radio, and the live simulated wheel a phone app can connect to (`sim/bluetooth/run.sh live`). KingSong's iPhone app connected to the replay in the owner's test; the live version was not yet tried with a phone. Its worktree stays for more work.
- `3d-models` on 2026-12-26: the wheel and the rider as two drawings, an S16 Pro-like wheel stored as a model file, two riders whose weight and height change the physics, a wheel-only view, a suspension travel bar; recorded rides are off in the page for now. Its worktree stays for more work.
- `architecture` on 2026-12-26: an Architecture panel in the 3D view: the simulated parts by kind, the links between them, lit from counts taken in the running simulator. Its worktree stays for more work; the owner has four questions open on how it looks.
- `real-parts`, the display stages, on 2026-12-26: KingSong's display program runs on its own simulated chip beside the controller and drives the screen and strips; the page's Display choice "KingSong's program"; the Architecture panel draws that chip when it is chosen. The default stays our model.
- On 2026-12-26, evening, seven branches in one batch, at the owner's word without a full run for each: `code-reading` (the
  converter input that is never read; what the strips' LED counts are), `real-parts` charging (a made-up charger, the battery
  level, what the controller does with a charger), `suspension` stage 1 (the shock behind a linkage, KingSong's published
  figures), `architecture` (the last stable version by default, the Changelog panel; then arrows on every link and parts named
  as what they emulate), `bluetooth` (the phone link in the 3D page, the audit log, what survives in flash), `3d-models` (the
  wheel weighs 33 kg under the page's riders), `app-settings` (the App settings panel). The conflicts were resolved by hand
  on main; where two branches met, the join is the coordinator's: the 33 kg wheel on the new linkage (sag 25.2 mm), and the
  real phone link making the App settings stand-in give up the Bluetooth line (no test of its own; being replaced).
- `3d-models` on 2026-12-26, late: after a fall the wheel lies on its side with no rider; four riders to choose from, with the average US man of 20 to 29 and "No rider". Its `--changed` passed (33 checks) with main merged in.
- `app-settings` and `bluetooth` on 2026-12-26, late: the App settings panel reads the settings from the chip's memory and writes through one queue on serial line 1, shared with the phone link (no stand-in module, and none is needed: all 20 versions take commands with nothing answering); the helper's replay mode is gone and `run.sh` and the page's Phone link say plainly what to run. Checked on main after both merges: every "3D view" and Bluetooth check, 40 of 40.

## On main itself
Main is the copy the owner tests in the browser: keep it committed and passing. Only small fixes are made here directly.

- **Last full verify:** 103 of 105 checks passed on 2026-12-26 after the batch of seven merges (24.8 minutes, the computer busy). The two that failed, "3D view, worker" and "linkage", still expected the 30 kg wheel; both were corrected and pass when run by name, with the Architecture checks. No full run has been made since those fixes, the second `architecture` merge, or the page fixes below.
- **Pushed:** `66102a1` is on GitHub (2026-12-26). The commits after it are local only.
- **Small fixes made on main on 2026-12-26:** standing a fallen wheel up restarts it still and upright; the Road choice is in the Scene panel; a run on main goes ahead of waiting worktree runs; a choice on the Architecture drawing starts a new ride at once; the scene's time follows the computer's clock until set by hand; a controller file is taken as KingSong publishes it or already readable (`sim/web/image.js`), and the page no longer speaks of the cipher. Seen in Chrome: the choice and the clock. Not seen: a file picked by hand. Later the same day: sound is a speaker button in the bottom left corner and at the Beeper's box, with a choice of speaker; `tools/serve.py` serves the page at the bare address and lets the browser keep no copy; KingSong's Chinese release notes have our English beside them in the Changelog panel.
- **The 3D view** (`sim/web/`) starts a live ride by default. Looked at in Chrome by the `3d-models` agent with 2.55 on its branch after merging main; not looked at on main itself since the last three merges.
