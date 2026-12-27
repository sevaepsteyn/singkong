-------------------------------- MODULE Remote --------------------------------
(* One setting of the App settings panel: the page's Remote (sim/web/remote.js), the worker's tell() (sim/web/worker.js)
   and the wheel's memory. The page sends a command and waits 1.5 s of the wheel's time for the value to show in what
   the worker reports; the worker reports only when what it read differs from what it last reported.

   Before it calls a change refused, the page compares it with what it knows the wheel holds.

   Old = TRUE models the code before its repair: it did not. *)
EXTENDS Naturals, Sequences

CONSTANTS Values, Old, MaxSets
None == "none"

VARIABLES wheel,     \* what the wheel's memory holds
          told,      \* what the worker last reported (its `shown`)
          known,     \* what the page knows the wheel to hold (remote.known)
          change,    \* the page's change on its way: None, or <<value, refused>>
          commands,  \* commands on their way to the wheel
          reports,   \* reports on their way to the page
          sets

vars == <<wheel, told, known, change, commands, reports, sets>>

Init == /\ wheel \in Values /\ told = wheel /\ known = wheel
        /\ change = None /\ commands = <<>> /\ reports = <<>> /\ sets = 0

\* What the control shows: the value just chosen while it is on its way, else what the wheel holds
Shown == IF change # None /\ ~change[2] THEN change[1] ELSE known

\* The control is moved to another value than it shows
Set(v) == /\ sets < MaxSets /\ v # Shown
          /\ change' = <<v, FALSE>> /\ commands' = Append(commands, v) /\ sets' = sets + 1
          /\ UNCHANGED <<wheel, told, known, reports>>

\* The program takes a command, or does not (many settings are taken only at a standstill)
Program == /\ commands # <<>> /\ commands' = Tail(commands)
           /\ (wheel' = Head(commands) \/ wheel' = wheel)
           /\ UNCHANGED <<told, known, change, reports, sets>>

\* The worker's tell(), ten times a second: a report only if the memory differs from the last report
Tell == /\ wheel # told /\ told' = wheel /\ reports' = Append(reports, wheel)
        /\ UNCHANGED <<wheel, known, change, commands, sets>>

\* The page's has()
Has == /\ reports # <<>> /\ reports' = Tail(reports)
       /\ known' = Head(reports)
       /\ change' = IF change # None /\ change[1] = Head(reports) THEN None ELSE change
       /\ UNCHANGED <<wheel, told, commands, sets>>

\* 1.5 s have gone by: long enough for every command and report to have arrived
Quiet == commands = <<>> /\ reports = <<>> /\ told = wheel
TimeOut == /\ Quiet /\ change # None /\ ~change[2]
           /\ change' = IF ~Old /\ change[1] = known THEN None ELSE <<change[1], TRUE>>
           /\ UNCHANGED <<wheel, told, known, commands, reports, sets>>

Next == (\E v \in Values : Set(v)) \/ Program \/ Tell \/ Has \/ TimeOut

Spec == Init /\ [][Next]_vars

\* Once all is quiet, the page knows what the wheel holds
PageKnows == Quiet => known = wheel

\* The page says "The wheel did not take this" only of a value the wheel does not hold. The fault that was repaired: a value
\* put back to what the wheel had all along is never reported again, so it was called refused
RefusedMeansNotTaken == (change # None /\ change[2]) => wheel # change[1]
===============================================================================
