#include "HashMap.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>

void HashMapNew(HashMap *m, int keySize, int valueSize, int numBuckets, HashMapHashFn hashFn, HashMapCmpFn cmpFn, HashMapFreeFn keyFreeFn, HashMapFreeFn valueFreeFn)
{

}

void HashMapDispose(HashMap *m)
{

}

bool HashMapIsEmpty(const HashMap *m)
{

}

int HashMapSize(const HashMap *m)
{

}

bool HashMapInsert(HashMap *m, const void *keyAddr, const void *valueAddr)
{

}

void HashMapInsertOrAssign(HashMap *m, const void *keyAddr, const void *valueAddr)
{

}

void *HashMapAt(const HashMap *m, const void *keyAddr)
{

}

void *HashMapSubscript(HashMap *m, const void *keyAddr)
{

}

bool HashMapErase(HashMap *m, const void *keyAddr)
{

}

bool HashMapContains(const HashMap *m, const void *keyAddr)
{

}

void HashMapClear(HashMap *m)
{

}

int HashMapBucketCount(const HashMap *m)
{

}

double HashMapLoadFactor(const HashMap *m)
{

}

void HashMapRehash(HashMap *m, int newNumBuckets)
{

}

void HashMapSwap(HashMap *m1, HashMap *m2)
{

}

void HashMapForEach(HashMap *m, HashMapMapFn fn, void *auxData)
{

}
