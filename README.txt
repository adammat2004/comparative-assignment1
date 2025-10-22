README
======

Build & Run (C)
---------------
Requirements: `gcc` and `make` on Linux.

```
cd c
make
./fsa
```

Build & Run (Java)
------------------
Requirements: `javac` (Java 17+ recommended).

```
cd java
./build.sh
java -cp out fsa.Demo
```

What you should see
-------------------
Both programs:
- construct the sample NFA for `(a|b)*abb`,
- print `closure(3)` and `next(4,'b')`,
- evaluate several test strings with `accepts`,
- report whether the input NFA is deterministic,
- build and print an equivalent DFA via `toDFA`, and
- test acceptance on the DFA too.

Files
-----
- `c/` — C implementation
  - `set.[ch]` — small dynamic bitset for state sets
  - `fsa.[ch]` — NFA/DFA core operations (addState, addTransition, closure, next, accepts, deterministic, toDFA)
  - `main.c` — builds the sample automaton and exercises the API
  - `Makefile` — build rules
- `java/` — Java implementation
  - `src/fsa/*.java` — OO design: `Automaton` interface, `FiniteAutomaton` abstract base, `NFA` and `DFA` concrete classes, `State`, `Transition`
  - `build.sh` — convenience compile script

Notes
-----
- Epsilon transitions are represented as `symbol == 0` in C, and `null` in Java.
- `toDFA` performs classic subset construction; the returned structure has no epsilon transitions.
- `deterministic()` returns `false` if any epsilon transition exists or if any `(state,symbol)` has multiple targets.