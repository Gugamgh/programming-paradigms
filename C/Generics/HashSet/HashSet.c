#include "HashSet.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>

void HashSetNew(HashSet *h, int elemSize, int numBuckets, HashSetHashFn hashFn, HashSetCmpFn cmpFn, HashSetFreeFn freeFn)
{

}

void HashSetDispose(HashSet *h)
{

}

bool HashSetIsEmpty(const HashSet *h)
{

}

int HashSetSize(const HashSet *h)
{

}

bool HashSetInsert(HashSet *h, const void *elemAddr)
{

}

bool HashSetErase(HashSet *h, const void *keyAddr)
{

}

void *HashSetFind(const HashSet *h, const void *keyAddr)
{

}

bool HashSetContains(const HashSet *h, const void *keyAddr)
{

}

void HashSetClear(HashSet *h)
{

}

int HashSetBucketCount(const HashSet *h)
{

}

double HashSetLoadFactor(const HashSet *h)
{

}

void HashSetRehash(HashSet *h, int newNumBuckets)
{

}

void HashSetSwap(HashSet *h1, HashSet *h2)
{

}

void HashSetForEach(HashSet *h, HashSetMapFn fn, void *auxData)
{

}
