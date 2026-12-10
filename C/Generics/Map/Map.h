#ifndef MAP_H_INCLUDED
#define MAP_H_INCLUDED

#include <stdbool.h>

/* Returns <0, 0 or >0 for two keys, like strcmp. Keys are kept in this order. */
typedef int (*MapCmpFn)(const void *keyAddr1, const void *keyAddr2);

/* Frees whatever a key or a value owns. Pass NULL if it owns nothing. */
typedef void (*MapFreeFn)(void *addr);

/* Deep-copies one key or value into destAddr. Pass NULL to copy bytes. */
typedef void (*MapCopyFn)(void *destAddr, const void *srcAddr);

/* Called on each entry by MapForEach; auxData is passed through unchanged. */
typedef void (*MapMapFn)(void *keyAddr, void *valueAddr, void *auxData);

/* One node of the binary search tree. A MapNode * also works as an iterator. */
typedef struct MapNode {
    struct MapNode *left;
    struct MapNode *right;
    struct MapNode *parent;
    void *key;
    void *value;
} MapNode;

/* Like std::map: keys kept sorted in a binary search tree (not self-balancing). */
typedef struct {
    MapNode *root;
    int keySize;
    int valueSize;
    int count;
    MapCmpFn cmpFn;
    MapFreeFn keyFreeFn;
    MapFreeFn valueFreeFn;
} Map;

/* Creates an empty map. */
void MapNew(Map *m, int keySize, int valueSize, MapCmpFn cmpFn,
            MapFreeFn keyFreeFn, MapFreeFn valueFreeFn);

/* Frees every key, every value and every node. */
void MapDispose(Map *m);

/* Makes dest (not yet created) an independent copy of src. */
void MapCopy(Map *dest, const Map *src, MapCopyFn keyCopyFn, MapCopyFn valueCopyFn);

/* Returns true if the map has no entries. */
bool MapIsEmpty(const Map *m);

/* Returns the number of entries. */
int MapSize(const Map *m);

/* Copies in the key and value. Returns false (and copies nothing) if the key exists. */
bool MapInsert(Map *m, const void *keyAddr, const void *valueAddr);

/* Copies in the key and value, replacing (and freeing) the old value if the key exists. */
void MapInsertOrAssign(Map *m, const void *keyAddr, const void *valueAddr);

/* Returns the address of the value for keyAddr, or NULL if the key is missing. */
void *MapAt(const Map *m, const void *keyAddr);

/* Like map[key]: returns the value's address, first adding a zeroed value if the key is missing. */
void *MapSubscript(Map *m, const void *keyAddr);

/* Frees the entry with keyAddr. Returns false if there was none. */
bool MapErase(Map *m, const void *keyAddr);

/* Returns true if the key exists. */
bool MapContains(const Map *m, const void *keyAddr);

/* Frees every entry; the size becomes 0. */
void MapClear(Map *m);

/* Returns the node with the smallest key, or NULL if empty. */
MapNode *MapFirst(const Map *m);

/* Returns the node with the largest key, or NULL if empty. */
MapNode *MapLast(const Map *m);

/* Returns the node with the next larger key, or NULL at the end. */
MapNode *MapNodeNext(const MapNode *node);

/* Returns the node with the next smaller key, or NULL at the start. */
MapNode *MapNodePrev(const MapNode *node);

/* Returns the first node whose key is >= keyAddr, or NULL. */
MapNode *MapLowerBound(const Map *m, const void *keyAddr);

/* Returns the first node whose key is > keyAddr, or NULL. */
MapNode *MapUpperBound(const Map *m, const void *keyAddr);

/* Exchanges the contents of two maps. */
void MapSwap(Map *m1, Map *m2);

/* Calls fn on every entry in key order. */
void MapForEach(Map *m, MapMapFn fn, void *auxData);

#endif // MAP_H_INCLUDED
