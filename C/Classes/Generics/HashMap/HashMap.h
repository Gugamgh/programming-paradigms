#ifndef HASHMAP_H_INCLUDED
#define HASHMAP_H_INCLUDED

#include <stdbool.h>
#include "../Vector/Vector.h"

/* Returns a bucket number in the range [0, numBuckets) for a key. */
typedef int (*HashMapHashFn)(const void *keyAddr, int numBuckets);

/* Returns 0 if the two keys are equal (<0 or >0 otherwise). */
typedef int (*HashMapCmpFn)(const void *keyAddr1, const void *keyAddr2);

/* Frees whatever a key or a value owns. Pass NULL if it owns nothing. */
typedef void (*HashMapFreeFn)(void *addr);

/* Called on each entry by HashMapForEach; auxData is passed through unchanged. */
typedef void (*HashMapMapFn)(void *keyAddr, void *valueAddr, void *auxData);

/* Like std::unordered_map. Each bucket is a Vector of entries; an entry is
 * keySize bytes of key followed by valueSize bytes of value. */
typedef struct {
    Vector *buckets;
    int numBuckets;
    int keySize;
    int valueSize;
    int count;
    HashMapHashFn hashFn;
    HashMapCmpFn cmpFn;
    HashMapFreeFn keyFreeFn;
    HashMapFreeFn valueFreeFn;
} HashMap;

/* Creates an empty map with numBuckets buckets. */
void HashMapNew(HashMap *m, int keySize, int valueSize, int numBuckets,
                HashMapHashFn hashFn, HashMapCmpFn cmpFn,
                HashMapFreeFn keyFreeFn, HashMapFreeFn valueFreeFn);

/* Frees every key, every value, every bucket and the map's memory. */
void HashMapDispose(HashMap *m);

/* Returns true if the map has no entries. */
bool HashMapIsEmpty(const HashMap *m);

/* Returns the number of entries. */
int HashMapSize(const HashMap *m);

/* Copies in the key and value. Returns false (and copies nothing) if the key exists. */
bool HashMapInsert(HashMap *m, const void *keyAddr, const void *valueAddr);

/* Copies in the key and value, replacing (and freeing) the old value if the key exists. */
void HashMapInsertOrAssign(HashMap *m, const void *keyAddr, const void *valueAddr);

/* Returns the address of the value for keyAddr, or NULL if the key is missing. */
void *HashMapAt(const HashMap *m, const void *keyAddr);

/* Like map[key]: returns the value's address, first adding a zeroed value if the key is missing. */
void *HashMapSubscript(HashMap *m, const void *keyAddr);

/* Frees the entry with keyAddr. Returns false if there was none. */
bool HashMapErase(HashMap *m, const void *keyAddr);

/* Returns true if the key exists. */
bool HashMapContains(const HashMap *m, const void *keyAddr);

/* Frees every entry; the size becomes 0. */
void HashMapClear(HashMap *m);

/* Returns the number of buckets. */
int HashMapBucketCount(const HashMap *m);

/* Returns the average number of entries per bucket. */
double HashMapLoadFactor(const HashMap *m);

/* Moves every entry into a new array of newNumBuckets buckets. */
void HashMapRehash(HashMap *m, int newNumBuckets);

/* Exchanges the contents of two maps. */
void HashMapSwap(HashMap *m1, HashMap *m2);

/* Calls fn on every entry, in no particular order. */
void HashMapForEach(HashMap *m, HashMapMapFn fn, void *auxData);

#endif // HASHMAP_H_INCLUDED
