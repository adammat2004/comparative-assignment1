#include "fsa.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/* Ensure memory for exactly `new_size` states, without incrementing num_states repeatedly */
static void ensure_capacity(NFA *nfa, int new_size) {
    if (new_size <= nfa->capacity) return;

    nfa->adj = realloc(nfa->adj, new_size * sizeof(Transition *));
    for (int i = nfa->capacity; i < new_size; i++) nfa->adj[i] = NULL;

    BitSet *newacc = set_create(new_size);
    if (nfa->accepting) {
        set_copy(newacc, nfa->accepting);
        set_free(nfa->accepting);
    }
    nfa->accepting = newacc;
    nfa->capacity = new_size;
}

NFA *nfa_create(int initial_states) {
    NFA *nfa = calloc(1, sizeof(NFA));
    nfa->num_states = 0;
    nfa->capacity = 0;
    nfa->start_state = -1;
    nfa->adj = NULL;
    nfa->accepting = NULL;
    memset(nfa->alphabet, 0, sizeof(nfa->alphabet));
    ensure_capacity(nfa, initial_states);
    return nfa;
}

void nfa_free(NFA *nfa) {
    if (!nfa) return;
    for (int i = 0; i < nfa->capacity; i++) {
        Transition *t = nfa->adj[i];
        while (t) {
            Transition *nx = t->next;
            free(t);
            t = nx;
        }
    }
    free(nfa->adj);
    set_free(nfa->accepting);
    free(nfa);
}

int addState(NFA *nfa, bool start, bool accept) {
    ensure_capacity(nfa, nfa->num_states + 1);
    int id = nfa->num_states++;
    if (start) nfa->start_state = id;
    if (accept) set_set(nfa->accepting, id);
    return id;
}

void addTransition(NFA *nfa, int from, char symbol, int to) {
    if (from >= nfa->num_states || to >= nfa->num_states) {
        fprintf(stderr, "Invalid state in addTransition: %d -> %d\n", from, to);
        return;
    }
    Transition *t = malloc(sizeof(Transition));
    t->from = from;
    t->to = to;
    t->symbol = symbol;
    t->next = nfa->adj[from];
    nfa->adj[from] = t;
    if (symbol != 0) nfa->alphabet[(unsigned char)symbol] = 1;
}

static BitSet *closure_set(const NFA *nfa, const BitSet *start) {
    BitSet *res = set_create(nfa->num_states);
    set_copy(res, start);
    int *stack = malloc(nfa->num_states * sizeof(int));
    int top = 0;
    for (int i = 0; i < nfa->num_states; i++)
        if (set_get(res, i)) stack[top++] = i;

    while (top) {
        int s = stack[--top];
        for (Transition *t = nfa->adj[s]; t; t = t->next) {
            if (t->symbol == 0 && !set_get(res, t->to)) {
                set_set(res, t->to);
                stack[top++] = t->to;
            }
        }
    }
    free(stack);
    return res;
}

BitSet *closure(const NFA *nfa, int state) {
    BitSet *s = set_create(nfa->num_states);
    set_set(s, state);
    BitSet *res = closure_set(nfa, s);
    set_free(s);
    return res;
}

BitSet *next_states(const NFA *nfa, int state, char symbol) {
    BitSet *start = closure(nfa, state);
    BitSet *tmp = set_create(nfa->num_states);
    for (int i = 0; i < nfa->num_states; i++) {
        if (set_get(start, i)) {
            for (Transition *t = nfa->adj[i]; t; t = t->next) {
                if (t->symbol == symbol) set_set(tmp, t->to);
            }
        }
    }
    BitSet *res = closure_set(nfa, tmp);
    set_free(start);
    set_free(tmp);
    return res;
}

bool deterministic(const NFA *nfa) {
    for (int i = 0; i < nfa->num_states; i++) {
        int seen[256] = {0};
        for (Transition *t = nfa->adj[i]; t; t = t->next) {
            if (t->symbol == 0) return false;
            unsigned char c = (unsigned char)t->symbol;
            if (seen[c]) return false;
            seen[c] = 1;
        }
    }
    return true;
}

bool accepts(const NFA *nfa, const char *input) {
    BitSet *cur = closure(nfa, nfa->start_state);
    for (const char *p = input; *p; ++p) {
        BitSet *next = set_create(nfa->num_states);
        for (int s = 0; s < nfa->num_states; s++) {
            if (set_get(cur, s)) {
                for (Transition *t = nfa->adj[s]; t; t = t->next) {
                    if (t->symbol == *p) set_set(next, t->to);
                }
            }
        }
        BitSet *cl = closure_set(nfa, next);
        set_free(cur);
        set_free(next);
        cur = cl;
    }
    bool accepted = false;
    for (int s = 0; s < nfa->num_states; s++) {
        if (set_get(cur, s) && set_get(nfa->accepting, s)) {
            accepted = true;
            break;
        }
    }
    set_free(cur);
    return accepted;
}

void nfa_print(const NFA *nfa, const char *title) {
    if (title) printf("== %s ==\n", title);
    printf("States: %d, start=%d, accepting=", nfa->num_states, nfa->start_state);
    set_print(nfa->accepting);
    printf("\n");
    for (int i = 0; i < nfa->num_states; i++) {
        for (Transition *t = nfa->adj[i]; t; t = t->next) {
            printf("(%d, %s, %d)\n", t->from, t->symbol ? (char[2]){t->symbol, 0} : "ε", t->to);
        }
    }
}

NFA *toDFA(const NFA *nfa) {
    typedef struct {
        BitSet *set;
        int id;
    } StateMap;

    StateMap map[512];
    int map_size = 0;

    // compute closure of start state
    BitSet *start = closure(nfa, nfa->start_state);
    map[0].set = start;
    map[0].id = 0;
    map_size = 1;

    NFA *dfa = nfa_create(1);
    dfa->num_states = 1;
    dfa->start_state = 0;
    dfa->accepting = set_create(512);
    memset(dfa->alphabet, 0, sizeof(dfa->alphabet));
    for (int i = 0; i < 256; i++)
        dfa->alphabet[i] = nfa->alphabet[i];

    if (accepts(nfa, "")) set_set(dfa->accepting, 0);

    int processed = 0;
    while (processed < map_size) {
        BitSet *cur = map[processed].set;
        int cur_id = map[processed].id;
        processed++;

        // mark as accepting if any NFA state is accepting
        for (int s = 0; s < nfa->num_states; s++) {
            if (set_get(cur, s) && set_get(nfa->accepting, s)) {
                set_set(dfa->accepting, cur_id);
                break;
            }
        }

        for (int c = 0; c < 256; c++) {
            if (!nfa->alphabet[c]) continue;
            BitSet *next = set_create(nfa->num_states);

            for (int s = 0; s < nfa->num_states; s++) {
                if (set_get(cur, s)) {
                    for (Transition *t = nfa->adj[s]; t; t = t->next) {
                        if (t->symbol == c)
                            set_set(next, t->to);
                    }
                }
            }

            BitSet *cl = closure_set(nfa, next);
            set_free(next);

            // check if this closure already exists
            int found = -1;
            for (int i = 0; i < map_size; i++) {
                if (set_equal(map[i].set, cl)) {
                    found = i;
                    break;
                }
            }

            if (found == -1) {
                map[map_size].set = cl;
                map[map_size].id = map_size;
                found = map_size;
                map_size++;
                addState(dfa, false, false);
            } else {
                set_free(cl);
            }

            addTransition(dfa, cur_id, c, found);
        }
    }

    return dfa;
}

