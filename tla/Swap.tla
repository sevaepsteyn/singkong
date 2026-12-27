--------------------------------- MODULE Swap ---------------------------------
(* Changing the rider during a ride: the page's list (sim/web/app.js: changeRider, swapped) and the worker's swap()
   (sim/web/worker.js). The page asks, the worker changes the rider only below 4 km/h and answers; a refusal puts the
   page's list back to the rider who is on the wheel.

   The page numbers its requests and acts on a refusal only if it answers the last one (sim/web/newest.js).

   Old = TRUE models the code before its repair: it acted on every refusal. *)
EXTENDS Naturals, Sequences

CONSTANTS Riders, Old, MaxChanges

VARIABLES chosen,    \* the rider the page's list shows
          rider,     \* the rider the page takes to be on the wheel
          who,       \* the worker's rider
          slow,      \* the wheel is slower than 4 km/h
          asks,      \* requests on their way to the worker: <<rider, number>>
          answers,   \* answers on their way to the page: <<rider, done, number>>
          number     \* requests made so far

vars == <<chosen, rider, who, slow, asks, answers, number>>

Init == /\ chosen \in Riders /\ rider = chosen /\ who = chosen
        /\ slow \in BOOLEAN /\ asks = <<>> /\ answers = <<>> /\ number = 0

\* Another rider is picked in the list: the page asks the worker at once
Choose(r) == /\ number < MaxChanges /\ r # chosen
             /\ chosen' = r /\ number' = number + 1 /\ asks' = Append(asks, <<r, number + 1>>)
             /\ UNCHANGED <<rider, who, slow, answers>>

\* The wheel speeds up past 4 km/h or slows down below it
Speed == slow' = ~slow /\ UNCHANGED <<chosen, rider, who, asks, answers, number>>

\* The worker's swap(): done only if slow
WorkerSwaps == /\ asks # <<>>
               /\ LET r == Head(asks)[1] n == Head(asks)[2] IN
                    /\ who' = IF slow THEN r ELSE who
                    /\ answers' = Append(answers, <<r, slow, n>>)
               /\ asks' = Tail(asks)
               /\ UNCHANGED <<chosen, rider, slow, number>>

\* The page's swapped(): done, the rider is on the wheel; not done, the list goes back to the one who is
PageHears == /\ answers # <<>>
             /\ LET r == Head(answers)[1] done == Head(answers)[2] n == Head(answers)[3] IN
                  IF done THEN rider' = r /\ UNCHANGED chosen
                  ELSE /\ chosen' = IF ~Old /\ n # number THEN chosen ELSE rider
                       /\ UNCHANGED rider
             /\ answers' = Tail(answers)
             /\ UNCHANGED <<who, slow, asks, number>>

Next == (\E r \in Riders : Choose(r)) \/ Speed \/ WorkerSwaps \/ PageHears

Spec == Init /\ [][Next]_vars

Quiet == asks = <<>> /\ answers = <<>>

\* With nothing on its way, the page knows who is on the wheel
PageKnowsTheRider == Quiet => rider = who

\* With nothing on its way, the list shows the rider who is on the wheel. The fault that was repaired: a refusal
\* that arrived while a later request was on its way put the list back, and the later request was then taken
ListShowsTheRider == Quiet => chosen = rider
===============================================================================
