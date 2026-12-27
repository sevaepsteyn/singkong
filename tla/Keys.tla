--------------------------------- MODULE Keys ---------------------------------
(* The keyboard in the page (sim/web/app.js: keydown, keyup, hold): the set of keys the page takes to be down, the
   'held' mark on the power button, and the button's level in the worker. A key's "up" reaches the page only while the
   page's window has the keyboard; in a text field the page takes a key's "up" but not its "down". When the window loses
   the keyboard, the page lets every key go (letGo() in app.js, sim/web/held.js).

   Old = TRUE models the code before its repair: nothing was let go then, and a text field took a key's "up" too. *)
CONSTANTS Keys, Power, Old    \* Power: the key that is the power button, one of Keys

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
              /\ IF focus = "page" \/ (~Old /\ focus = "field")
                   THEN /\ keys' = keys \ {k}
                        /\ IF k = Power THEN Set(FALSE) ELSE UNCHANGED <<mark, button>>
                   ELSE UNCHANGED <<keys, mark, button>>

\* The keyboard goes elsewhere: a click in a text field, another window, or back
Move(to) == /\ to # focus /\ focus' = to /\ UNCHANGED down
            /\ IF ~Old /\ to = "away" THEN keys' = {} /\ Set(FALSE) ELSE UNCHANGED <<keys, mark, button>>

Next == (\E k \in Keys : Press(k) \/ Release(k)) \/ (\E to \in {"page", "field", "away"} : Move(to))

Spec == Init /\ [][Next]_vars

\* The mark on the button and the worker's level are the same
MarkIsLevel == mark = button

\* With no finger on a key, the page has no key down and the wheel's power button is up. The fault that was
\* repaired: a key let go while the keyboard was elsewhere stayed down for the page, and the wheel's button stayed pressed
NothingStuck == down = {} => (keys = {} /\ ~button)
===============================================================================
