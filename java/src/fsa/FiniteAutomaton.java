package fsa;

import java.util.*;

public abstract class FiniteAutomaton implements Automaton {
    protected final Map<Integer, State> states = new HashMap<>();
    protected final Map<State, List<Transition>> adj = new HashMap<>();
    protected State start = null;
    protected final Set<State> accepting = new HashSet<>();
    protected final Set<Character> alphabet = new HashSet<>();

    @Override
    public State addState(boolean isStart, boolean isAccept){
        State s = new State(states.size());
        states.put(s.id, s);
        adj.put(s, new ArrayList<>());
        if(isStart) start = s;
        if(isAccept) accepting.add(s);
        return s;
    }

    @Override
    public void addTransition(State from, Character symbol, State to){
        if(symbol!=null) alphabet.add(symbol);
        adj.get(from).add(new Transition(from, symbol, to));
    }

    @Override
    public boolean deterministic(){
        for(State s: states.values()){
            Map<Character, Integer> seen = new HashMap<>();
            for(Transition t: adj.get(s)){
                if(t.symbol==null) return false;
                int c = seen.getOrDefault(t.symbol, 0);
                if(c>0) return false;
                seen.put(t.symbol, 1);
            }
        }
        return true;
    }

    @Override
    public Set<State> closure(State s){
        Set<State> res = new HashSet<>();
        Deque<State> stack = new ArrayDeque<>();
        res.add(s); stack.push(s);
        while(!stack.isEmpty()){
            State u = stack.pop();
            for(Transition t: adj.get(u)){
                if(t.symbol==null && !res.contains(t.to)){
                    res.add(t.to);
                    stack.push(t.to);
                }
            }
        }
        return res;
    }

    @Override
    public Set<State> next(State s, char ch){
        Set<State> startSet = closure(s);
        Set<State> tmp = new HashSet<>();
        for(State u: startSet){
            for(Transition t: adj.get(u)){
                if(t.symbol!=null && t.symbol==ch){
                    tmp.add(t.to);
                }
            }
        }
        // epsilon-closure of the union
        Set<State> res = new HashSet<>();
        for(State u: tmp) res.addAll(closure(u));
        return res;
    }

    @Override
    public boolean accepts(String input){
        Set<State> cur = closure(start);
        for(char ch: input.toCharArray()){
            Set<State> nxt = new HashSet<>();
            for(State u: cur){
                for(Transition t: adj.get(u)){
                    if(t.symbol!=null && t.symbol==ch){
                        nxt.add(t.to);
                    }
                }
            }
            Set<State> clos = new HashSet<>();
            for(State u: nxt) clos.addAll(closure(u));
            cur = clos;
        }
        for(State s: cur) if(accepting.contains(s)) return true;
        return false;
    }

    public void print(String title){
        System.out.println("== " + title + " ==");
        System.out.println("States: " + states.size() + ", start=" + start + ", accepting=" + accepting);
        for(State s: states.values()){
            for(Transition t: adj.get(s)){
                System.out.println(t);
            }
        }
    }
}