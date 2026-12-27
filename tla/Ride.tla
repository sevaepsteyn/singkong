--------------------------------- MODULE Ride ---------------------------------
(* The ride's loop in the page's worker (sim/web/worker.js): begin(), ride() and its turn(), pause(), stand(), and the
   page's messages that reach them (sim/web/app.js: startLive, visibilitychange, the Stand button).

   The loop is a chain: each turn() ends by asking for the next one (a timer, or soon()), or leaves itself in `resume`
   while the page is out of sight, or ends when the chip has stopped. Once there is a new chip, take() starts it again.

   Old = TRUE models the code before its repair: nothing started a loop that had ended. *)
EXTENDS Naturals, Sequences

CONSTANTS Old,          \* the code before the repair: a loop that has ended stays so
          MaxMessages   \* how many messages the page sends after the first, to keep the model finite

VARIABLES phase,    \* "making": begin() is waiting for the chip; "riding": ride() was called
          channel,  \* the page's messages on their way to the worker, in order
          hidden,   \* the page is out of sight (document.hidden)
          paused,   \* the worker's `paused`
          timers,   \* how many turn() calls are asked for and have not run yet
          resume,   \* the worker's `resume` holds a turn
          chip,     \* "ok" or "stopped" (board.machine.stopped)
          fallen,   \* the wheel lies on the ground
          busy,     \* the page's live.busy: the last word from the worker was a "busy" one
          sent      \* messages sent so far, for the bound

vars == <<phase, channel, hidden, paused, timers, resume, chip, fallen, busy, sent>>

Pause(on) == [kind |-> "pause", on |-> on]
Stand == [kind |-> "stand"]

Init == /\ hidden \in BOOLEAN
        /\ phase = "making"            \* the first message, with the program in it, has arrived; its `pause` is taken after begin()
        /\ channel = <<Pause(hidden)>>
        /\ paused = FALSE /\ timers = 0 /\ resume = FALSE
        /\ chip = "ok" /\ fallen = FALSE /\ busy = TRUE /\ sent = 0

\* ---- the page ----

\* The page goes out of sight or comes back: visibilitychange
Visibility == /\ sent < MaxMessages
              /\ hidden' = ~hidden /\ channel' = Append(channel, Pause(~hidden)) /\ sent' = sent + 1
              /\ UNCHANGED <<phase, paused, timers, resume, chip, fallen, busy>>

\* "Stand it up" is pressed. The page sends it whatever the wheel does; the worker decides
PressStand == /\ sent < MaxMessages
              /\ channel' = Append(channel, Stand) /\ sent' = sent + 1
              /\ UNCHANGED <<phase, hidden, paused, timers, resume, chip, fallen, busy>>

\* ---- the worker ----

\* begin() is done: the messages that waited are taken after this, and ride() calls the first turn()
Made == /\ phase = "making"
        /\ phase' = "riding" /\ timers' = timers + 1
        /\ UNCHANGED <<channel, hidden, paused, resume, chip, fallen, busy, sent>>

\* What a turn() does once it runs and is not paused: some steps of the ride, in which the chip may stop or the wheel
\* may fall; a word to the page that ends "busy"; and the next turn asked for, unless the chip has stopped
Steps(chipNow, fallenNow) ==
  /\ chip' = chipNow /\ fallen' = fallenNow /\ busy' = FALSE
  /\ timers' = IF chipNow = "stopped" THEN timers ELSE timers + 1

\* A turn that was asked for runs
Turn == /\ timers > 0
        /\ IF paused
             THEN /\ resume' = TRUE /\ timers' = timers - 1 /\ UNCHANGED <<chip, fallen, busy>>
             ELSE /\ \E chipNow \in {chip, "stopped"}, fallenNow \in {fallen, TRUE} :
                       /\ chip' = chipNow /\ fallen' = fallenNow /\ busy' = FALSE
                       /\ timers' = IF chipNow = "stopped" THEN timers - 1 ELSE timers
                  /\ UNCHANGED resume
        /\ UNCHANGED <<phase, channel, hidden, paused, sent>>

\* One message is taken: only once the ride is made, as `waiting` keeps them until then
Take == /\ phase = "riding" /\ channel # <<>>
        /\ LET m == Head(channel) IN
             /\ channel' = Tail(channel)
             /\ \/ /\ m.kind = "pause"
                   /\ paused' = m.on
                   \* pause(false) runs the turn that waited, at once
                   /\ IF ~m.on /\ resume
                        THEN /\ resume' = FALSE
                             /\ \E chipNow \in {chip, "stopped"}, fallenNow \in {fallen, TRUE} : Steps(chipNow, fallenNow)
                        ELSE UNCHANGED <<resume, timers, chip, fallen, busy>>
                \/ /\ m.kind = "stand"
                   /\ IF fallen \/ chip = "stopped"
                        \* stand(): a new board, the wheel upright, and "Standing it up…" with busy
                        THEN /\ chip' = "ok" /\ fallen' = FALSE /\ busy' = TRUE
                             /\ timers' = IF ~Old /\ timers = 0 /\ ~resume THEN 1 ELSE timers
                        ELSE UNCHANGED <<chip, fallen, busy, timers>>
                   /\ UNCHANGED <<paused, resume>>
        /\ UNCHANGED <<phase, hidden, sent>>

Next == Visibility \/ PressStand \/ Made \/ Turn \/ Take

Spec == Init /\ [][Next]_vars /\ WF_vars(Made) /\ WF_vars(Turn) /\ WF_vars(Take)

\* ---- what should hold ----

TypeOK == /\ phase \in {"making", "riding"} /\ paused \in BOOLEAN /\ resume \in BOOLEAN /\ timers \in 0..2
          /\ chip \in {"ok", "stopped"} /\ fallen \in BOOLEAN /\ busy \in BOOLEAN /\ hidden \in BOOLEAN

Chains == timers + (IF resume THEN 1 ELSE 0)

\* Never two loops at once: the ride would run at twice the speed
OneLoop == Chains <= 1

\* A turn waits in `resume` only while the worker is paused
WaitsOnlyPaused == resume => paused

\* When every message has been taken, the worker is paused exactly when the page is out of sight
FollowsThePage == (phase = "riding" /\ channel = <<>>) => (paused = hidden)

\* A ride whose chip runs has a loop. The fault that was repaired: after "The chip
\* stopped", stand() made a new chip and no loop
LoopWhileChipRuns == (phase = "riding" /\ chip = "ok") => Chains = 1

\* "busy" always ends, if the page is in sight
BusyEnds == (busy /\ ~hidden) ~> (~busy \/ hidden)
===============================================================================
