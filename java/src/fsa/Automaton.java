package fsa;

import java.util.Set;

public interface Automaton {
    State addState(boolean start, boolean accept);
    void addTransition(State from, Character symbol, State to);
    boolean accepts(String input);
    Set<State> closure(State s);
    Set<State> next(State s, char symbol);
    boolean deterministic();
    DFA toDFA();
}