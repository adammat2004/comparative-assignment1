package fsa;

import java.util.Objects;

public class State {
    public final int id;
    public State(int id){ this.id = id; }
    @Override public boolean equals(Object o){ return (o instanceof State) && ((State)o).id==id; }
    @Override public int hashCode(){ return Objects.hash(id); }
    @Override public String toString(){ return String.valueOf(id); }
}