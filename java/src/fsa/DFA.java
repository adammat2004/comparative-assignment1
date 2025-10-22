package fsa;

public class DFA extends FiniteAutomaton {
    // Inherits everything; transitions never use epsilon.
    @Override
    public DFA toDFA(){ return this; }
}