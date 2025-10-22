package fsa;

public class Transition {
    public final State from;
    public final State to;
    public final Character symbol; // null for epsilon
    public Transition(State from, Character symbol, State to){
        this.from=from; this.symbol=symbol; this.to=to;
    }
    @Override public String toString(){
        return "(" + from + ", " + (symbol==null? "ε" : symbol) + ", " + to + ")";
    }
}