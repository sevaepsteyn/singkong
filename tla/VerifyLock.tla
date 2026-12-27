------------------------------ MODULE VerifyLock ------------------------------
(* Runs of tools/verify.py on one computer: the lock that lets one heavy run go at a time (tools/verify_lib.py, Lock),
   the place ahead of the queue for a run in the main folder (`first`), and the passes that are remembered under a
   hash of the files (Hashes, Passes; main() in tools/verify.py).

   Two files are locked with flock, which the system drops when a process ends:
     lock    verify.lock: held by the run that is checking
     ahead   verify.lock.first: a shared lock on it is the mark of a first run, from before its first try until it has
             the lock; another run has it for itself while it tries the lock, and does not try if it cannot have it

   A run: hash the files -> try the lock -> if it is held, try again every second -> hash the files, run the checks and
   hash the files again -> remember the passes if the two hashes are the same -> let the lock go. (The first hash only
   chooses the checks. The code takes the last two for each check, and looks at when the files were written too.)

   Old = TRUE models the code before its repairs: the passes were remembered under the hash taken at the start; a first
   run marked its place only after a try that failed, if nobody looked just then, and let the mark go after its first
   try; the others let the second file go before they tried the lock. *)
EXTENDS Naturals, FiniteSets

CONSTANTS Firsts,     \* the runs in the main folder
          Others,     \* the runs in worktrees
          MaxEdits,   \* how many times somebody changes the files meanwhile
          Old
None == "none"
Runs == Firsts \cup Others

VARIABLES pc, lock, ahead, mark, waited, found, jumped, content, key, cache, ran, edits

vars == <<pc, lock, ahead, mark, waited, found, jumped, content, key, cache, ran, edits>>

Init == /\ pc = [r \in Runs |-> "hash"]
        /\ lock = None /\ ahead = None
        /\ mark = [r \in Runs |-> FALSE]      \* r has the shared lock on `ahead` as its mark that it goes first
        /\ waited = [r \in Runs |-> FALSE]    \* r is past its one try without waiting
        /\ found = [r \in Runs |-> FALSE]     \* r has found the lock held, and waits
        /\ jumped = FALSE                     \* a worktree's run took the lock while a first run waited for it
        /\ content = 0 /\ edits = 0
        /\ key = [r \in Runs |-> 0]
        /\ cache = {} /\ ran = {}

\* A first run marks its place before it tries; the others look first
Attempt(r) == IF r \in Others THEN "look" ELSE IF Old THEN "flock" ELSE "announce"

\* A first run has its mark on the second file
Marked == \E f \in Firsts : mark[f]

\* Somebody changes a file that the checks read
Edit == /\ edits < MaxEdits /\ content' = content + 1 /\ edits' = edits + 1
        /\ UNCHANGED <<pc, lock, ahead, mark, waited, found, jumped, key, cache, ran>>

\* main(): the checks are chosen by the files as they are at the start
Hash(r) == /\ pc[r] = "hash" /\ key' = [key EXCEPT ![r] = content]
           /\ pc' = [pc EXCEPT ![r] = Attempt(r)]
           /\ UNCHANGED <<lock, ahead, mark, waited, found, jumped, content, cache, ran, edits>>

\* A worktree's run takes the second file for itself; if it cannot, a first run waits (or another run looks just now)
Look(r) == /\ pc[r] = "look"
           /\ IF ahead = None /\ ~Marked THEN ahead' = r /\ pc' = [pc EXCEPT ![r] = IF Old THEN "unlook" ELSE "flock"]
              ELSE UNCHANGED ahead /\ pc' = [pc EXCEPT ![r] = "failed"]
           /\ UNCHANGED <<lock, mark, waited, found, jumped, content, key, cache, ran, edits>>

\* Before the repair it let the second file go before it tried the lock
Unlook(r) == /\ pc[r] = "unlook" /\ ahead' = None /\ pc' = [pc EXCEPT ![r] = "flock"]
             /\ UNCHANGED <<lock, mark, waited, found, jumped, content, key, cache, ran, edits>>

\* grab(): the lock itself. Got: a first run lets its mark go.
Flock(r) == /\ pc[r] = "flock"
            /\ IF lock = None
                 THEN /\ lock' = r /\ pc' = [pc EXCEPT ![r] = "ready"]
                      /\ mark' = [mark EXCEPT ![r] = FALSE] /\ found' = [found EXCEPT ![r] = FALSE]
                      /\ jumped' = (jumped \/ (r \in Others /\ \E f \in Firsts : found[f]))
                 ELSE /\ pc' = [pc EXCEPT ![r] = IF Old /\ r \in Firsts THEN "announce" ELSE "failed"]
                      /\ found' = [found EXCEPT ![r] = TRUE]
                      /\ UNCHANGED <<lock, mark, jumped>>
            /\ ahead' = (IF ahead = r THEN None ELSE ahead)
            /\ UNCHANGED <<waited, content, key, cache, ran, edits>>

\* announce(): a first run marks its place, once nobody has the second file for itself. Before the repair it did so
\* after a try that failed, and went without if somebody had the file just then
Announce(r) == /\ pc[r] = "announce"
               /\ IF Old THEN /\ mark' = [mark EXCEPT ![r] = mark[r] \/ (ahead = None /\ ~Marked)]
                              /\ pc' = [pc EXCEPT ![r] = "failed"]
                  ELSE /\ ahead = None /\ mark' = [mark EXCEPT ![r] = TRUE] /\ pc' = [pc EXCEPT ![r] = "flock"]
               /\ UNCHANGED <<lock, ahead, waited, found, jumped, content, key, cache, ran, edits>>

\* The attempt failed: the next one follows. The first was take(wait=False), which before the repair let the mark go
Failed(r) == /\ pc[r] = "failed" /\ pc' = [pc EXCEPT ![r] = Attempt(r)]
             /\ waited' = [waited EXCEPT ![r] = TRUE]
             /\ mark' = [mark EXCEPT ![r] = mark[r] /\ ~(Old /\ ~waited[r])]
             /\ UNCHANGED <<lock, ahead, found, jumped, content, key, cache, ran, edits>>

\* timed(): the files are hashed again just before a check. Before the repair the hash of the start was kept
Ready(r) == /\ pc[r] = "ready" /\ pc' = [pc EXCEPT ![r] = "run"]
            /\ key' = IF Old THEN key ELSE [key EXCEPT ![r] = content]
            /\ UNCHANGED <<lock, ahead, mark, waited, found, jumped, content, cache, ran, edits>>

\* The checks run on the files as they are now, and pass
Run(r) == /\ pc[r] = "run" /\ ran' = ran \cup {content} /\ pc' = [pc EXCEPT ![r] = "record"]
          /\ UNCHANGED <<lock, ahead, mark, waited, found, jumped, content, key, cache, edits>>

\* The pass is remembered, if the files are still those of the hash (before the repair: always), and the lock let go
Record(r) == /\ pc[r] = "record" /\ lock' = None /\ pc' = [pc EXCEPT ![r] = "done"]
             /\ cache' = IF Old \/ key[r] = content THEN cache \cup {key[r]} ELSE cache
             /\ UNCHANGED <<ahead, mark, waited, found, jumped, content, key, ran, edits>>

\* A run is killed at any moment: the system drops what it held
Kill(r) == /\ pc[r] \notin {"done", "killed"} /\ pc' = [pc EXCEPT ![r] = "killed"]
           /\ lock' = (IF lock = r THEN None ELSE lock) /\ ahead' = (IF ahead = r THEN None ELSE ahead)
           /\ mark' = [mark EXCEPT ![r] = FALSE] /\ found' = [found EXCEPT ![r] = FALSE]
           /\ UNCHANGED <<waited, jumped, content, key, cache, ran, edits>>

Step(r) == Hash(r) \/ Look(r) \/ Unlook(r) \/ Flock(r) \/ Announce(r) \/ Failed(r) \/ Ready(r) \/ Run(r) \/ Record(r)

Next == Edit \/ \E r \in Runs : Step(r) \/ Kill(r)

Spec == Init /\ [][Next]_vars /\ \A r \in Runs : WF_vars(Step(r))

\* ---- what should hold ----

\* Only one run checks at a time
OneAtATime == Cardinality({r \in Runs : pc[r] \in {"ready", "run", "record"}}) <= 1

\* The files are held only by runs that are alive and where they should be
HeldByTheLiving == /\ lock # None => pc[lock] \in {"ready", "run", "record"}
                   /\ ahead # None => pc[ahead] \in {"unlook", "flock"}

\* Every run that is not killed gets its turn and ends
AllEnd == \A r \in Runs : <>(pc[r] \in {"done", "killed"})

\* A remembered pass is for files that the checks really ran on. The fault that was repaired: the hash was
\* taken before the wait for the lock, which can last many minutes, and the files could be changed in that time
RememberedWasRun == cache \subseteq ran

\* No worktree's run takes the lock while a run in the main folder waits for it. The fault that was
\* repaired: three short gaps, see docs/state-machines.md
MainGoesFirst == ~jumped
===============================================================================
