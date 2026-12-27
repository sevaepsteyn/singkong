--------------------------------- MODULE Keys ---------------------------------
(* The keyboard in the page (sim/web/app.js: keydown, keyup, hold): the set of keys the page takes to be down, the
   'held' mark on the power button, and the button's level in the worker. A key's "up" reaches the page only while the
   page's window has the keyboard, and the page drops both events while the keyboard is in a text field.

   Fix = TRUE models the repair: a window that loses the keyboard lets every key go (as sim/web/windows.js already does
   for a panel's own window), and a key's "up" is heard in a text field too. *)
CONSTANTS Keys, Power, Fix    \* Power: the key that is the power button, one of Keys

VARIABLES down,     \* the keys a finger is on
          focus,    \* where the keyboard is: "page", a text "field" of the page, or "away" in another window
          keys,     \* the page's `keys`
          mark,     \* the power button has the 'held' class
          button    \* the power button's level as the worker has it

vars == <<down, focus, keys, mark, button>>

Init == down = {} /\ focus = "page" /\ keys = {} /\ mark = FALSE /\ button = FALSE

\* hold()'s set(level): only a change is sent
Set(level) == IF mark = level THEN UNCHANGED <<mark, button>> ELSE mark' = level /\ button' = level

Press(k) == /\ k \notin down /\ down' = down \cup {k} /\ UNCHANGED focus
            /\ IF focus = "page"
                 THEN /\ keys' = keys \cup {k}
                      /\ IF k = Power THEN Set(TRUE) ELSE UNCHANGED <<mark, button>>
                 ELSE UNCHANGED <<keys, mark, button>>

Release(k) == /\ k \in down /\ down' = down \ {k} /\ UNCHANGED focus
              /\ IF focus = "page" \/ (Fix /\ focus = "field")
                   THEN /\ keys' = keys \ {k}
                        /\ IF k = Power THEN Set(FALSE) ELSE UNCHANGED <<mark, button>>
                   ELSE UNCHANGED <<keys, mark, button>>

\* The keyboard goes elsewhere: a click in a text field, another window, or back
Move(to) == /\ to # focus /\ focus' = to /\ UNCHANGED down
            /\ IF Fix /\ to = "away" THEN keys' = {} /\ Set(FALSE) ELSE UNCHANGED <<keys, mark, button>>

Next == (\E k \in Keys : Press(k) \/ Release(k)) \/ (\E to \in {"page", "field", "away"} : Move(to))

Spec == Init /\ [][Next]_vars

\* The mark on the button and the worker's level are the same
MarkIsLevel == mark = button

\* With no finger on a key, the page has no key down and the wheel's power button is up. The fault: a key let go while
\* the keyboard is elsewhere stays down for the page, and the wheel's button stays pressed
NothingStuck == down = {} => (keys = {} /\ ~button)
===============================================================================
