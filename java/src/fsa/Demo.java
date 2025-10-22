package fsa;

public class Demo {
    private static NFA buildExample(){
        NFA n = new NFA();
        State[] st = new State[11];
        for(int i=0;i<11;i++){
            st[i] = n.addState(i==0, i==10);
        }
        n.addTransition(st[0], null, st[1]);
        n.addTransition(st[0], null, st[7]);
        n.addTransition(st[1], null, st[2]);
        n.addTransition(st[1], null, st[4]);
        n.addTransition(st[2], 'a', st[3]);
        n.addTransition(st[4], 'b', st[5]);
        n.addTransition(st[3], null, st[6]);
        n.addTransition(st[5], null, st[6]);
        n.addTransition(st[6], null, st[1]);
        n.addTransition(st[6], null, st[7]);
        n.addTransition(st[7], 'a', st[8]);
        n.addTransition(st[8], 'b', st[9]);
        n.addTransition(st[9], 'b', st[10]);
        return n;
    }

    public static void main(String[] args){
        NFA n = buildExample();
        n.print("Example NFA");
        System.out.println("deterministic = " + n.deterministic());
        System.out.println("closure(3) = " + n.closure(new State(3)));
        System.out.println("next(4,'b') = " + n.next(new State(4), 'b'));
        String[] tests = {"abb","aabb","babb","abab","abbabb","","ab"};
        for(String s: tests){
            System.out.println("accepts(\""+s+"\") = " + n.accepts(s));
        }
        DFA d = n.toDFA();
        d.print("Equivalent DFA");
        for(String s: tests){
            System.out.println("[DFA] accepts(\""+s+"\") = " + d.accepts(s));
        }
    }
}