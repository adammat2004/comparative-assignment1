#include "set.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static size_t words_for(size_t nbits){ return (nbits + 63) / 64; }

BitSet *set_create(size_t nbits){
    BitSet *s = malloc(sizeof(BitSet));
    s->nbits = nbits;
    s->nwords = words_for(nbits);
    s->words = calloc(s->nwords, sizeof(uint64_t));
    return s;
}

void set_free(BitSet *s){
    if(!s) return;
    free(s->words);
    free(s);
}

void set_clear(BitSet *s){
    memset(s->words, 0, s->nwords*sizeof(uint64_t));
}

void set_set(BitSet *s, size_t bit){
    if(bit >= s->nbits) return;
    s->words[bit/64] |= (uint64_t)1 << (bit%64);
}

bool set_get(const BitSet *s, size_t bit){
    if(bit >= s->nbits) return false;
    return (s->words[bit/64] >> (bit%64)) & 1;
}

void set_union(BitSet *dst, const BitSet *src){
    size_t n = dst->nwords < src->nwords ? dst->nwords : src->nwords;
    for(size_t i=0;i<n;i++) dst->words[i] |= src->words[i];
}

void set_copy(BitSet *dst, const BitSet *src){
    size_t n = dst->nwords < src->nwords ? dst->nwords : src->nwords;
    memcpy(dst->words, src->words, n*sizeof(uint64_t));
}

bool set_equal(const BitSet *a, const BitSet *b){
    if(a->nbits != b->nbits) return false;
    for(size_t i=0;i<a->nwords;i++){
        if(a->words[i]!=b->words[i]) return false;
    }
    return true;
}

size_t set_count(const BitSet *s){
    size_t c=0;
    for(size_t i=0;i<s->nwords;i++){
        c += __builtin_popcountll(s->words[i]);
    }
    return c;
}

size_t set_next(const BitSet *s, size_t start){
    for(size_t i=start;i<s->nbits;i++) if(set_get(s,i)) return i;
    return s->nbits;
}

uint64_t set_hash(const BitSet *s){
    // simple 64-bit mix of all words
    uint64_t h=1469598103934665603ull;
    for(size_t i=0;i<s->nwords;i++){
        h ^= s->words[i];
        h *= 1099511628211ull;
    }
    return h;
}

void set_print(const BitSet *s){
    printf("{");
    bool first=true;
    for(size_t i=0;i<s->nbits;i++){
        if(set_get(s,i)){
            if(!first) printf(",");
            printf("%zu", i);
            first=false;
        }
    }
    printf("}");
}