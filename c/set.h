#ifndef SET_H
#define SET_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    size_t nbits;
    uint64_t *words;
    size_t nwords;
} BitSet;

BitSet *set_create(size_t nbits);
void set_free(BitSet *s);
void set_clear(BitSet *s);
void set_set(BitSet *s, size_t bit);
bool set_get(const BitSet *s, size_t bit);
void set_union(BitSet *dst, const BitSet *src);
void set_copy(BitSet *dst, const BitSet *src);
bool set_equal(const BitSet *a, const BitSet *b);
size_t set_count(const BitSet *s);
size_t set_next(const BitSet *s, size_t start); // returns next set bit >= start, or nbits
uint64_t set_hash(const BitSet *s);
void set_print(const BitSet *s);

#endif