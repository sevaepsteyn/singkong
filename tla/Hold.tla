--------------------------------- MODULE Hold ---------------------------------
(* Who holds the wheel in the page's worker (sim/web/worker.js: handle, upright, stand, supply, swap, mount, and the
   flags of sim/engine/wheel.js): the motor, a hand, the stand, the ground, or nobody; whether the rider is on it;
   and the charger's cable.

   KingSong's program and the physics are not modelled: in each step the program may start or stop the motor or switch
   itself off, and the wheel may come to rest, park or fall, in any way the worker's own code allows. One thing is taken
   from the program: it does not start the motor while the lift switch is held (the worker's own words to the page say
   so). So what holds here holds for any program; what fails here may need a program that does what KingSong's does not,
   and has to be tried with the real one. *)
CONSTANTS RiderChanges   \* whether the rider may be changed during the ride (swap)

VARIABLES powered,   \* board.powered
          driven,    \* the program drives the motor: timer.drives(1)
          still,     \* slower than 0.3 m/s
          slow,      \* slower than 4 km/h: the rider may be changed
          lift,      \* the lift switch is held
          picked,    \* brought upright by hand since the switch was last pressed
          aboard,    \* the rider is on the wheel
          mass,      \* the ride has a rider at all (who.mass > 0); FALSE: "No rider"
          held,      \* a hand holds the wheel
          raising,   \* that hand is still bringing it upright
          loose,     \* nobody and nothing holds it: it tips back onto its stand
          parked,    \* it rests on its stand
          fallen,    \* it lies on the ground
          plugged    \* a charger's cable is in

vars == <<powered, driven, still, slow, lift, picked, aboard, mass, held, raising, loose, parked, fallen, plugged>>

\* A ride starts with the wheel on its stand, switched off, and its rider beside it
Init == /\ mass \in BOOLEAN
        /\ powered = FALSE /\ driven = FALSE /\ still = TRUE /\ slow = TRUE /\ lift = FALSE /\ picked = FALSE
        /\ aboard = FALSE /\ held = FALSE /\ raising = FALSE /\ loose = FALSE /\ parked = TRUE /\ fallen = FALSE
        /\ plugged = FALSE

\* ---- one step of the ride: the program and the physics, then handle() ----

Step ==
  \E powered1 \in (IF powered THEN BOOLEAN ELSE {FALSE}), driven1, still1, slow1, fallen1, parked1, raising1, calm \in BOOLEAN :
    LET frozen == held \/ fallen \/ parked                      \* wheel.step() moves nothing
        release == ~fallen1 /\ driven1 /\ held /\ powered1 /\ ~raising1 /\ (~picked \/ calm)
        stepOff == ~fallen1 /\ ~driven1 /\ lift /\ still1 /\ ~picked
        hand    == ~fallen1 /\ ~driven1 /\ ~stepOff /\ ~powered1 /\ still1 /\ aboard
        held1   == IF release \/ stepOff THEN FALSE ELSE IF hand THEN TRUE ELSE held
        aboard1 == IF release /\ ~aboard /\ mass THEN TRUE ELSE IF stepOff THEN FALSE ELSE aboard
    IN /\ driven1 => powered1
       /\ (driven1 /\ ~driven) => ~lift                         \* the program does not start with the switch held
       /\ still1 => slow1
       /\ frozen => (still1 /\ fallen1 = fallen /\ parked1 = parked)
       /\ ~frozen => /\ parked1 => (loose /\ ~fallen1)           \* only a loose wheel reaches its stand
                     /\ (parked1 \/ fallen1) => still1
       /\ raising1 = (raising /\ (~held \/ raising1))            \* the hand may finish; nothing else ends it here
       /\ powered' = powered1 /\ driven' = driven1 /\ still' = still1 /\ slow' = slow1
       /\ fallen' = fallen1 /\ parked' = parked1 /\ raising' = raising1
       /\ held' = held1 /\ aboard' = aboard1
       /\ picked' = IF release THEN FALSE ELSE picked
       /\ loose' = IF fallen1 THEN FALSE ELSE ~aboard1 /\ ~driven1 /\ ~held1 /\ ~parked1
       /\ UNCHANGED <<lift, mass, plugged>>

\* ---- what the page asks for, between steps ----

\* upright(): by hand, from the stand or on the way there, but not with the cable in
Up == /\ ~plugged /\ (parked \/ loose)
      /\ picked' = TRUE /\ loose' = FALSE /\ held' = TRUE /\ parked' = FALSE /\ raising' = TRUE
      /\ UNCHANGED <<powered, driven, still, slow, lift, aboard, mass, fallen, plugged>>

Space == Up

\* "Stand it up": upright() where that makes sense, a new start after a fall, and nothing while it rides
StandButton ==
  \/ /\ (parked \/ loose \/ (picked /\ held)) /\ Up
  \/ /\ ~(parked \/ loose \/ (picked /\ held)) /\ fallen
     \* stand(): the rider on, the wheel upright, the chip started again and run for four seconds with a hand on it
     /\ aboard' = mass /\ picked' = FALSE /\ fallen' = FALSE /\ parked' = FALSE /\ loose' = FALSE
     /\ raising' = FALSE /\ held' = FALSE /\ powered' = TRUE /\ still' = TRUE /\ slow' = TRUE
     /\ driven' \in (IF lift THEN {FALSE} ELSE BOOLEAN)
     /\ UNCHANGED <<lift, mass, plugged>>

LiftDown == /\ ~lift /\ lift' = TRUE /\ picked' = FALSE
            /\ UNCHANGED <<powered, driven, still, slow, aboard, mass, held, raising, loose, parked, fallen, plugged>>
LiftUp == /\ lift /\ lift' = FALSE
          /\ UNCHANGED <<powered, driven, still, slow, picked, aboard, mass, held, raising, loose, parked, fallen, plugged>>

\* The power button, pressed while off: the chip starts
PowerOn == /\ ~powered /\ powered' = TRUE
           /\ UNCHANGED <<driven, still, slow, lift, picked, aboard, mass, held, raising, loose, parked, fallen, plugged>>

\* supply(): in only on the stand; a charger wakes a wheel that is off
PlugIn == /\ parked /\ ~plugged /\ plugged' = TRUE /\ powered' = TRUE
          /\ UNCHANGED <<driven, still, slow, lift, picked, aboard, mass, held, raising, loose, parked, fallen>>
PlugOut == /\ plugged /\ plugged' = FALSE
           /\ UNCHANGED <<powered, driven, still, slow, lift, picked, aboard, mass, held, raising, loose, parked, fallen>>

\* swap(): another rider (m = TRUE) or nobody (m = FALSE), only below 4 km/h
Swap(m) ==
  /\ RiderChanges /\ slow /\ mass' = m
  /\ LET alone == ~aboard /\ driven /\ ~held /\ ~parked /\ ~loose /\ ~fallen IN
       IF fallen THEN aboard' = (aboard /\ m) /\ UNCHANGED held
       ELSE IF aboard /\ m THEN UNCHANGED <<aboard, held>>
       ELSE IF aboard THEN aboard' = FALSE /\ held' = (IF driven THEN held ELSE FALSE)
       ELSE IF alone /\ m THEN aboard' = TRUE /\ UNCHANGED held
       ELSE UNCHANGED <<aboard, held>>
  /\ UNCHANGED <<powered, driven, still, slow, lift, picked, raising, loose, parked, fallen, plugged>>

Next == Step \/ Space \/ StandButton \/ LiftDown \/ LiftUp \/ PowerOn \/ PlugIn \/ PlugOut \/ \E m \in BOOLEAN : Swap(m)

Spec == Init /\ [][Next]_vars

\* ---- what should hold ----

\* The page's rule: a cable is in only while the wheel is on its stand
CableOnlyOnTheStand == plugged => parked

\* The wheel is on its stand, on the ground or in a hand, never two of them
OnePlace == /\ ~(parked /\ fallen) /\ ~(parked /\ held) /\ ~(fallen /\ held)
            /\ loose => (~parked /\ ~fallen /\ ~held)

\* Nobody rides a wheel that is on its stand or loose, and "No rider" is never on it
RiderWhereOneCanBe == /\ (parked \/ loose) => ~aboard
                      /\ aboard => mass

\* The motor runs only with the power on; a wheel picked up is in a hand, and its rider beside it
Consistent == /\ driven => powered
              /\ picked => (held /\ ~aboard)

\* The hand that brings the wheel upright holds it. This fails and does no harm: the lift switch takes the hand away
\* while it raises, and `raising` is left set; nothing reads it until a hand holds the wheel again, and upright() and
\* stand() set it anew
RaisingHandHolds == raising => held

\* The program never balances the wheel by itself while its rider stands beside it: the page then says
\* "Riding. Lean with the arrow keys", the keys do nothing, and neither Space nor "Stand it up" puts the rider on
NoRideWithoutItsRider == ~(mass /\ ~aboard /\ driven /\ ~held /\ ~parked /\ ~fallen)

\* A rider is on a wheel that nothing holds up only while the motor drives. (Else it falls: so it does when the
\* program will not start, for a locked wheel)
NothingHoldsARider == ~(aboard /\ ~driven /\ ~held /\ ~fallen /\ powered /\ ~lift)
===============================================================================
