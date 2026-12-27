------------------------------- MODULE Choices -------------------------------
(* Choosing the programs of a ride in the page (sim/web/app.js: the `ride` button, again(), chooseDisplay(),
   startLive()). Each choice fetches a file and goes on when the file has come. The files may come back in any order; an
   answer is used only if it is the answer to the last choice, of the controller and of the display apart (newest.js).

   Two choices are modelled apart:
   - the controller program: `version` -> fetch -> startLive(name, bytes);
   - the display: `screen-kind` (our model, or KingSong's program) and `screen-file` -> fetch -> realDisplay -> a new ride,
     whose label is read from the lists at that moment.

   Old = TRUE models the code before its repair: every answer was used. *)
EXTENDS Naturals

CONSTANTS Files, Old, MaxChoices
None == "none"

VARIABLES version,    \* the controller program the list shows
          running,    \* the controller program of the ride
          fetches,    \* controller files on their way: <<file, number>>
          kind,       \* "model" or "real": the display's list
          file,       \* the display program the list shows
          realDisplay,\* the page's realDisplay: the display program's bytes to run, None for our model
          display,    \* the ride's display: None for our model, or the program it runs
          label,      \* what the page says the ride's display is: None for our model, or a program
          loads,      \* display files on their way: <<file, number>>
          nv, nd      \* choices made so far: of the controller, of the display

vars == <<version, running, fetches, kind, file, realDisplay, display, label, loads, nv, nd>>

Init == /\ version \in Files /\ running = version /\ fetches = {}
        /\ kind = "model" /\ file \in Files /\ realDisplay = None /\ display = None /\ label = None
        /\ loads = {} /\ nv = 0 /\ nd = 0

\* What the page says of a display, from its two lists
Said(k, f) == IF k = "real" THEN f ELSE None

\* A new ride: startLive() reads realDisplay and the lists as they are at that moment
Start(k, f, bytes) == display' = bytes /\ label' = Said(k, f)

\* ---- the controller ----
PickVersion(f) == /\ nv + nd < MaxChoices /\ f # version
                  /\ version' = f /\ nv' = nv + 1 /\ fetches' = fetches \cup {<<f, nv + 1>>}
                  /\ UNCHANGED <<running, kind, file, realDisplay, display, label, loads, nd>>

VersionCame(x) == /\ x \in fetches /\ fetches' = fetches \ {x}
                  /\ IF ~Old /\ x[2] # nv THEN UNCHANGED <<running, display, label>>
                     ELSE running' = x[1] /\ Start(kind, file, realDisplay)
                  /\ UNCHANGED <<version, kind, file, realDisplay, loads, nv, nd>>

\* ---- the display ----
\* "Our model" is chosen: realDisplay is emptied at once, and a new ride starts
PickModel == /\ nv + nd < MaxChoices /\ kind = "real"
             /\ kind' = "model" /\ nd' = nd + 1 /\ realDisplay' = None /\ Start("model", file, None)
             /\ UNCHANGED <<version, running, fetches, file, loads, nv>>

\* KingSong's program is chosen, or another file of it: the file is fetched first
PickReal(f) == /\ nv + nd < MaxChoices /\ (kind = "model" \/ f # file)
               /\ kind' = "real" /\ file' = f /\ nd' = nd + 1 /\ loads' = loads \cup {<<f, nd + 1>>}
               /\ UNCHANGED <<version, running, fetches, realDisplay, display, label, nv>>

DisplayCame(x) == /\ x \in loads /\ loads' = loads \ {x}
                  /\ IF ~Old /\ x[2] # nd THEN UNCHANGED <<realDisplay, display, label>>
                     ELSE realDisplay' = x[1] /\ Start(kind, file, x[1])
                  /\ UNCHANGED <<version, running, fetches, kind, file, nv, nd>>

Next == \/ \E f \in Files : PickVersion(f) \/ PickReal(f)
        \/ PickModel
        \/ \E x \in fetches : VersionCame(x)
        \/ \E x \in loads : DisplayCame(x)

Spec == Init /\ [][Next]_vars

Quiet == fetches = {} /\ loads = {}

\* Once every file has come, the ride runs the controller program that the list shows.
\* The fault that was repaired: the file of an earlier choice could come last and be used
RunsThePickedProgram == Quiet => running = version

\* Once every file has come, the page says of the ride's display what is so. (While a display file is on its way, a
\* ride started for another reason is labelled with the new choice and runs the old: that passes when the file comes.)
\* The fault that was repaired: a display file that came after "our model" was chosen again started a ride with
\* KingSong's program, labelled as our model
SaysWhatRuns == Quiet => label = display
===============================================================================
