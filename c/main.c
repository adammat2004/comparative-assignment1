#include "fsa.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/*
Builds the example NFA for (a|b)*abb as described in the assignment.
States: 0..10; start 0; accept 10.
*/
static NFA *build_example(){
    NFA *n = nfa_create(11);
    // add 11 states, marking start/accept
    for(int i=0;i<11;i++){
        addState(n, i==0, i==10);
    }
    // transitions
    addTransition(n,0,0,1); // epsilon
    addTransition(n,0,0,7);
    addTransition(n,1,0,2);
    addTransition(n,1,0,4);
    addTransition(n,2,'a',3);
    addTransition(n,4,'b',5);
    addTransition(n,3,0,6);
    addTransition(n,5,0,6);
    addTransition(n,6,0,1);
    addTransition(n,6,0,7);
    addTransition(n,7,'a',8);
    addTransition(n,8,'b',9);
    addTransition(n,9,'b',10);
    return n;
}

static void print_set(const char *label, BitSet *s){
    printf("%s = ", label);
    set_print(s);
    printf("\n");
}

int main(int argc, char **argv){
    NFA *n = build_example();
    nfa_print(n, "Example NFA");

    BitSet *cl3 = closure(n, 3);
    print_set("closure(3)", cl3);
    set_free(cl3);

    BitSet *next4b = next_states(n, 4, 'b');
    print_set("next(4,'b')", next4b);
    set_free(next4b);

    const char *tests[] = {"abb", "aabb", "babb", "abab", "abbabb", "", "ab"};
    for(size_t i=0;i<sizeof(tests)/sizeof(tests[0]); i++){
        printf("accepts(\"%s\") = %s\n", tests[i], accepts(n, tests[i])? "true":"false");
    }

    printf("deterministic = %s\n", deterministic(n)? "true":"false");

    NFA *d = toDFA(n);
    nfa_print(d, "Equivalent DFA");
    const char *dfa_tests[] = {"abb","aabb","abab","abbabb","bbaabb"};
    for(size_t i=0;i<sizeof(dfa_tests)/sizeof(dfa_tests[0]); i++){
        printf("[DFA] accepts(\"%s\") = %s\n", dfa_tests[i], accepts(d, dfa_tests[i])? "true":"false");
    }

    nfa_free(d);
    nfa_free(n);
    return 0;
}