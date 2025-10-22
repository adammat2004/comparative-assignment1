#ifndef FSA_H
#define FSA_H

#include <stdbool.h>
#include <stddef.h>
#include "set.h"

typedef struct Transition {
    int from;
    int to;
    char symbol; // 'a'..'z' or 0 for epsilon
    struct Transition *next;
} Transition;

typedef struct {
    int num_states;
    int capacity;
    int start_state; // -1 if none yet
    BitSet *accepting; // size = num_states
    Transition **adj; // adjacency list per state
    int alphabet[256]; // map char->present (0/1)
} NFA;

NFA *nfa_create(int initial_states);
void nfa_free(NFA *nfa);

int addState(NFA *nfa, bool start, bool accept);
void addTransition(NFA *nfa, int from, char symbol, int to);

bool deterministic(const NFA *nfa);

// operations that return sets
BitSet *closure(const NFA *nfa, int state);
BitSet *next_states(const NFA *nfa, int state, char symbol);

// NFA acceptance (supports epsilon)
bool accepts(const NFA *nfa, const char *input);

// toDFA: subset construction; returns a new NFA that is actually DFA (no eps, at most one edge per symbol)
NFA *toDFA(const NFA *nfa);

// utilities
void nfa_print(const NFA *nfa, const char *title);

#endif