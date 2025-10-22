package fsa;

import java.util.*;

public class NFA extends FiniteAutomaton {
    @Override
    public DFA toDFA(){
        Map<Set<State>, State> map = new HashMap<>(128, 0.75f);
        Deque<Set<State>> queue = new ArrayDeque<>();

        Set<State> startSet = closure(start);
        DFA dfa = new DFA();
        State dStart = dfa.addState(true, containsAccepting(startSet));
        map.put(startSet, dStart);
        queue.add(startSet);

        while(!queue.isEmpty()){
            Set<State> set = queue.remove();
            State fromD = map.get(set);
            for(char a: alphabet){
                Set<State> move = new HashSet<>();
                for(State s: set){
                    for(Transition t: adj.get(s)){
                        if(t.symbol!=null && t.symbol==a){
                            move.add(t.to);
                        }
                    }
                }
                // epsilon-closure of move
                Set<State> clos = new HashSet<>();
                for(State m: move) clos.addAll(closure(m));
                if(clos.isEmpty()) continue;
                State toD = map.get(clos);
                if(toD==null){
                    toD = dfa.addState(false, containsAccepting(clos));
                    map.put(clos, toD);
                    queue.add(clos);
                }
                dfa.addTransition(fromD, a, toD);
            }
        }
        return dfa;
    }

    private boolean containsAccepting(Set<State> set){
        for(State s: set) if(accepting.contains(s)) return true;
        return false;
    }
}