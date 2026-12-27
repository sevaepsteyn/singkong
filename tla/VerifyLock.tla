------------------------------ MODULE VerifyLock ------------------------------
(* Runs of tools/verify.py on one computer: the lock that lets one heavy run go at a time (tools/verify_lib.py, Lock),
   the place ahead of the queue for a run in the main folder (`first`), and the passes that are remembered under a
   hash of the files (Hashes, Passes; main() in tools/verify.py).

   Two files are locked with flock, which the system drops when a process ends:
     lock    verify.lock: held by the run that is checking
     ahead   verify.lock.first: held by a first run while it waits; the other runs try it before every attempt on the
             lock (passed_over) and let it go at once

   A run: hash the files -> try the lock once -> if it is held, try again every second -> run the checks -> remember
   the passes under the hash taken at the start -> let the lock go.

   Fix = TRUE models one repair: the files are hashed again when the checks have run, and a pass is remembered only
   if the two hashes are the same. *)
EXTENDS Naturals, FiniteSets

CONSTANTS Firsts,     \* the runs in the main folder
          Others,     \* the runs in worktrees
          MaxEdits,   \* how many times somebody changes the files meanwhile
          Fix
None == "none"
Runs == Firsts \cup Others

VARIABLES pc, lock, ahead, mark, waited, found, jumped, content, key, cache, ran, edits

vars == <<pc, lock, ahead, mark, waited, found, jumped, content, key, cache, ran, edits>>

Init == /\ pc = [r \in Runs |-> "hash"]
        /\ lock = None /\ ahead = None
        /\ mark = [r \in Runs |-> FALSE]      \* r holds `ahead` as its mark that it goes first
        /\ waited = [r \in Runs |-> FALSE]    \* r is past its one try without waiting
        /\ found = [r \in Runs |-> FALSE]     \* r has found the lock held, and waits
        /\ jumped = FALSE                     \* a worktree's run took the lock while a first run waited for it
        /\ content = 0 /\ edits = 0
        /\ key = [r \in Runs |-> 0]
        /\ cache = {} /\ ran = {}

Attempt(r) == IF r \in Firsts THEN "flock" ELSE "probe"

\* Somebody changes a file that the checks read
Edit == /\ edits < MaxEdits /\ content' = content + 1 /\ edits' = edits + 1
        /\ UNCHANGED <<pc, lock, ahead, mark, waited, found, jumped, key, cache, ran>>

\* main(): the keys are made from the files as they are at the start
Hash(r) == /\ pc[r] = "hash" /\ key' = [key EXCEPT ![r] = content]
           /\ pc' = [pc EXCEPT ![r] = Attempt(r)]
           /\ UNCHANGED <<lock, ahead, mark, waited, found, jumped, content, cache, ran, edits>>

\* passed_over(): a worktree's run tries the second file; if it gets it, no first run waits
Probe(r) == /\ pc[r] = "probe"
            /\ IF ahead = None THEN ahead' = r /\ pc' = [pc EXCEPT ![r] = "unprobe"]
               ELSE UNCHANGED ahead /\ pc' = [pc EXCEPT ![r] = "failed"]
            /\ UNCHANGED <<lock, mark, waited, found, jumped, content, key, cache, ran, edits>>

Unprobe(r) == /\ pc[r] = "unprobe" /\ ahead' = None /\ pc' = [pc EXCEPT ![r] = "flock"]
              /\ UNCHANGED <<lock, mark, waited, found, jumped, content, key, cache, ran, edits>>

\* attempt(): the lock itself. Got: a first run lets its mark go
Flock(r) == /\ pc[r] = "flock"
            /\ IF lock = None
                 THEN /\ lock' = r /\ pc' = [pc EXCEPT ![r] = "run"]
                      /\ ahead' = IF mark[r] THEN None ELSE ahead
                      /\ mark' = [mark EXCEPT ![r] = FALSE] /\ found' = [found EXCEPT ![r] = FALSE]
                      /\ jumped' = (jumped \/ (r \in Others /\ \E f \in Firsts : found[f]))
                 ELSE /\ pc' = [pc EXCEPT ![r] = "announce"] /\ found' = [found EXCEPT ![r] = TRUE]
                      /\ UNCHANGED <<lock, ahead, mark, jumped>>
            /\ UNCHANGED <<waited, content, key, cache, ran, edits>>

\* announce(): a first run that found the lock held takes the second file, if it can
Announce(r) == /\ pc[r] = "announce" /\ pc' = [pc EXCEPT ![r] = "failed"]
               /\ IF r \in Firsts /\ ~mark[r] /\ ahead = None
                    THEN ahead' = r /\ mark' = [mark EXCEPT ![r] = TRUE]
                    ELSE UNCHANGED <<ahead, mark>>
               /\ UNCHANGED <<lock, waited, found, jumped, content, key, cache, ran, edits>>

\* The attempt failed. The first one was take(wait=False), which lets the mark go before the waiting take() starts;
\* later ones sleep a second. Either way the next attempt follows
Failed(r) == /\ pc[r] = "failed" /\ pc' = [pc EXCEPT ![r] = Attempt(r)]
             /\ IF ~waited[r]
                  THEN /\ waited' = [waited EXCEPT ![r] = TRUE]
                       /\ ahead' = (IF mark[r] THEN None ELSE ahead) /\ mark' = [mark EXCEPT ![r] = FALSE]
                  ELSE UNCHANGED <<waited, ahead, mark>>
             /\ UNCHANGED <<lock, found, jumped, content, key, cache, ran, edits>>

\* The checks run on the files as they are now, and pass. With the repair, the pass is remembered under what was run
Run(r) == /\ pc[r] = "run" /\ ran' = ran \cup {content} /\ pc' = [pc EXCEPT ![r] = "record"]
          /\ key' = IF Fix THEN [key EXCEPT ![r] = content] ELSE key
          /\ UNCHANGED <<lock, ahead, mark, waited, found, jumped, content, cache, edits>>

\* The pass is remembered, and the lock let go
Record(r) == /\ pc[r] = "record" /\ cache' = cache \cup {key[r]} /\ lock' = None /\ pc' = [pc EXCEPT ![r] = "done"]
             /\ UNCHANGED <<ahead, mark, waited, found, jumped, content, key, ran, edits>>

\* A run is killed at any moment: the system drops what it held
Kill(r) == /\ pc[r] \notin {"done", "killed"} /\ pc' = [pc EXCEPT ![r] = "killed"]
           /\ lock' = (IF lock = r THEN None ELSE lock) /\ ahead' = (IF ahead = r THEN None ELSE ahead)
           /\ mark' = [mark EXCEPT ![r] = FALSE] /\ found' = [found EXCEPT ![r] = FALSE]
           /\ UNCHANGED <<waited, jumped, content, key, cache, ran, edits>>

Step(r) == Hash(r) \/ Probe(r) \/ Unprobe(r) \/ Flock(r) \/ Announce(r) \/ Failed(r) \/ Run(r) \/ Record(r)

Next == Edit \/ \E r \in Runs : Step(r) \/ Kill(r)

Spec == Init /\ [][Next]_vars /\ \A r \in Runs : WF_vars(Step(r))

\* ---- what should hold ----

\* Only one run checks at a time
OneAtATime == Cardinality({r \in Runs : pc[r] \in {"run", "record"}}) <= 1

\* The files are held only by runs that are alive and where they should be
HeldByTheLiving == /\ lock # None => pc[lock] \in {"run", "record"}
                   /\ ahead # None => pc[ahead] \in {"unprobe", "flock", "announce", "failed"}

\* Every run that is not killed gets its turn and ends
AllEnd == \A r \in Runs : <>(pc[r] \in {"done", "killed"})

\* A remembered pass is for files that the checks really ran on. The fault: the hash is taken before the wait for the
\* lock, which can last many minutes, and the files may be changed in that time
RememberedWasRun == cache \subseteq ran

\* No worktree's run takes the lock while a run in the main folder waits for it. The gaps: see docs/state-machines.md
MainGoesFirst == ~jumped
===============================================================================
