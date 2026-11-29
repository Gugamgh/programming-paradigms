#ifndef LIST_H_INCLUDED
#define LIST_H_INCLUDED

#include <stdbool.h>

/* Frees whatever an element owns. Pass NULL if elements own nothing. */
typedef void (*ListFreeFn)(void *elemAddr);

/* Deep-copies one element into destAddr. Pass NULL to copy bytes. */
typedef void (*ListCopyFn)(void *destAddr, const void *srcAddr);

/* Returns <0, 0 or >0, like strcmp. */
typedef int (*ListCmpFn)(const void *elemAddr1, const void *elemAddr2);

/* Called on each element by ListForEach; auxData is passed through unchanged. */
typedef void (*ListMapFn)(void *elemAddr, void *auxData);

/* One node of the doubly linked list. A ListNode * also works as an iterator. */
typedef struct ListNode {
    struct ListNode *prev;
    struct ListNode *next;
    void *data;
} ListNode;

typedef struct {
    ListNode *head;
    ListNode *tail;
    int elemSize;
    int logicalLen;
    ListFreeFn freeFn;
} List;

/* Creates an empty list of elements that are elemSize bytes each. */
void ListNew(List *l, int elemSize, ListFreeFn freeFn);

/* Frees every element, every node and the list's memory. */
void ListDispose(List *l);

/* Makes dest (not yet created) an independent copy of src. */
void ListCopy(List *dest, const List *src, ListCopyFn copyFn);

/* Returns the address of the first element. List must not be empty. */
void *ListFront(const List *l);

/* Returns the address of the last element. List must not be empty. */
void *ListBack(const List *l);

/* Returns true if the list has no elements. */
bool ListIsEmpty(const List *l);

/* Returns the number of elements. */
int ListSize(const List *l);

/* Frees every element and node; the size becomes 0. */
void ListClear(List *l);

/* Returns the first node, or NULL if the list is empty. */
ListNode *ListBegin(const List *l);

/* Returns the node after node, or NULL at the end. */
ListNode *ListNodeNext(const ListNode *node);

/* Returns the node before node, or NULL at the start. */
ListNode *ListNodePrev(const ListNode *node);

/* Returns the address of the element stored in node. */
void *ListNodeData(const ListNode *node);

/* Copies the element at elemAddr onto the front. */
void ListPushFront(List *l, const void *elemAddr);

/* Copies the element at elemAddr onto the back. */
void ListPushBack(List *l, const void *elemAddr);

/* Adds an empty element at the front and returns its address for the caller to fill. */
void *ListEmplaceFront(List *l);

/* Adds an empty element at the back and returns its address for the caller to fill. */
void *ListEmplaceBack(List *l);

/* Frees the first element. List must not be empty. */
void ListPopFront(List *l);

/* Frees the last element. List must not be empty. */
void ListPopBack(List *l);

/* Inserts a copy of elemAddr before pos (NULL = at the end) and returns the new node. */
ListNode *ListInsert(List *l, ListNode *pos, const void *elemAddr);

/* Frees the element in node and the node itself; returns the node that followed it. */
ListNode *ListErase(List *l, ListNode *node);

/* Frees every element equal to keyAddr. */
void ListRemove(List *l, const void *keyAddr, ListCmpFn cmpFn);

/* Reverses the order of the elements. */
void ListReverse(List *l);

/* Sorts the elements using cmpFn (merge sort, by relinking nodes). */
void ListSort(List *l, ListCmpFn cmpFn);

/* Frees each element that is equal to the one right before it. */
void ListUnique(List *l, ListCmpFn cmpFn);

/* Moves all of other's nodes into l, both sorted; other becomes empty. */
void ListMerge(List *l, List *other, ListCmpFn cmpFn);

/* Moves all of other's nodes into l before pos (NULL = at the end); other becomes empty. */
void ListSplice(List *l, ListNode *pos, List *other);

/* Exchanges the contents of two lists. */
void ListSwap(List *l1, List *l2);

/* Compares two lists front to back. Returns <0, 0 or >0. Pass NULL to compare bytes. */
int ListCompare(const List *l1, const List *l2, ListCmpFn cmpFn);

/* Calls fn on every element, front to back. */
void ListForEach(List *l, ListMapFn fn, void *auxData);

#endif // LIST_H_INCLUDED
