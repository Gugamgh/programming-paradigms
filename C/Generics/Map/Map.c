#include "Map.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>

static MapNode *MapFindNode(const Map *m, const void *keyAddr)
{

}

static void MapFreeSubtree(Map *m, MapNode *node)
{

}

void MapNew(Map *m, int keySize, int valueSize, MapCmpFn cmpFn, MapFreeFn keyFreeFn, MapFreeFn valueFreeFn)
{

}

void MapDispose(Map *m)
{

}

void MapCopy(Map *dest, const Map *src, MapCopyFn keyCopyFn, MapCopyFn valueCopyFn)
{

}

bool MapIsEmpty(const Map *m)
{

}

int MapSize(const Map *m)
{

}

bool MapInsert(Map *m, const void *keyAddr, const void *valueAddr)
{

}

void MapInsertOrAssign(Map *m, const void *keyAddr, const void *valueAddr)
{

}

void *MapAt(const Map *m, const void *keyAddr)
{

}

void *MapSubscript(Map *m, const void *keyAddr)
{

}

bool MapErase(Map *m, const void *keyAddr)
{

}

bool MapContains(const Map *m, const void *keyAddr)
{

}

void MapClear(Map *m)
{

}

MapNode *MapFirst(const Map *m)
{

}

MapNode *MapLast(const Map *m)
{

}

MapNode *MapNodeNext(const MapNode *node)
{

}

MapNode *MapNodePrev(const MapNode *node)
{

}

MapNode *MapLowerBound(const Map *m, const void *keyAddr)
{

}

MapNode *MapUpperBound(const Map *m, const void *keyAddr)
{

}

void MapSwap(Map *m1, Map *m2)
{

}

void MapForEach(Map *m, MapMapFn fn, void *auxData)
{

}
