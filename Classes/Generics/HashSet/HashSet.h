#ifndef HASHSET_H_INCLUDED
#define HASHSET_H_INCLUDED

#include <stdbool.h>
#include "../Vector/Vector.h"

/* Returns a bucket number in the range [0, numBuckets). */
typedef int (*HashSetHashFn)(const void *elemAddr, int numBuckets);

/* Returns 0 if the two elements are equal (<0 or >0 otherwise). */
typedef int (*HashSetCmpFn)(const void *elemAddr1, const void *elemAddr2);

/* Frees whatever an element owns. Pass NULL if elements own nothing. */
typedef void (*HashSetFreeFn)(void *elemAddr);

/* Called on each element by HashSetForEach; auxData is passed through unchanged. */
typedef void (*HashSetMapFn)(void *elemAddr, void *auxData);

/* Like std::unordered_set: an array of buckets, each bucket a Vector of elements. */
typedef struct {
    Vector *buckets;
    int numBuckets;
    int elemSize;
    int count;
    HashSetHashFn hashFn;
    HashSetCmpFn cmpFn;
    HashSetFreeFn freeFn;
} HashSet;

/* Creates an empty set with numBuckets buckets. */
void HashSetNew(HashSet *h, int elemSize, int numBuckets,
                HashSetHashFn hashFn, HashSetCmpFn cmpFn, HashSetFreeFn freeFn);

/* Frees every element, every bucket and the set's memory. */
void HashSetDispose(HashSet *h);

/* Returns true if the set has no elements. */
bool HashSetIsEmpty(const HashSet *h);

/* Returns the number of elements. */
int HashSetSize(const HashSet *h);

/* Copies elemAddr into the set. Returns false (and copies nothing) if an equal element exists. */
bool HashSetInsert(HashSet *h, const void *elemAddr);

/* Frees the element equal to keyAddr. Returns false if there was none. */
bool HashSetErase(HashSet *h, const void *keyAddr);

/* Returns the address of the element equal to keyAddr, or NULL. */
void *HashSetFind(const HashSet *h, const void *keyAddr);

/* Returns true if an element equal to keyAddr exists. */
bool HashSetContains(const HashSet *h, const void *keyAddr);

/* Frees every element; the size becomes 0. */
void HashSetClear(HashSet *h);

/* Returns the number of buckets. */
int HashSetBucketCount(const HashSet *h);

/* Returns the average number of elements per bucket. */
double HashSetLoadFactor(const HashSet *h);

/* Moves every element into a new array of newNumBuckets buckets. */
void HashSetRehash(HashSet *h, int newNumBuckets);

/* Exchanges the contents of two sets. */
void HashSetSwap(HashSet *h1, HashSet *h2);

/* Calls fn on every element, in no particular order. */
void HashSetForEach(HashSet *h, HashSetMapFn fn, void *auxData);

#endif // HASHSET_H_INCLUDED
