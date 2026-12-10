#include "List.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>

static ListNode *ListNewNode(List *l)
{

}

static void ListFreeNode(List *l, ListNode *node)
{

}

void ListNew(List *l, int elemSize, ListFreeFn freeFn)
{

}

void ListDispose(List *l)
{

}

void ListCopy(List *dest, const List *src, ListCopyFn copyFn)
{

}

void *ListFront(const List *l)
{

}

void *ListBack(const List *l)
{

}

bool ListIsEmpty(const List *l)
{

}

int ListSize(const List *l)
{

}

void ListClear(List *l)
{

}

ListNode *ListBegin(const List *l)
{

}

ListNode *ListNodeNext(const ListNode *node)
{

}

ListNode *ListNodePrev(const ListNode *node)
{

}

void *ListNodeData(const ListNode *node)
{

}

void ListPushFront(List *l, const void *elemAddr)
{

}

void ListPushBack(List *l, const void *elemAddr)
{

}

void *ListEmplaceFront(List *l)
{

}

void *ListEmplaceBack(List *l)
{

}

void ListPopFront(List *l)
{

}

void ListPopBack(List *l)
{

}

ListNode *ListInsert(List *l, ListNode *pos, const void *elemAddr)
{

}

ListNode *ListErase(List *l, ListNode *node)
{

}

void ListRemove(List *l, const void *keyAddr, ListCmpFn cmpFn)
{

}

void ListReverse(List *l)
{

}

void ListSort(List *l, ListCmpFn cmpFn)
{

}

void ListUnique(List *l, ListCmpFn cmpFn)
{

}

void ListMerge(List *l, List *other, ListCmpFn cmpFn)
{

}

void ListSplice(List *l, ListNode *pos, List *other)
{

}

void ListSwap(List *l1, List *l2)
{

}

int ListCompare(const List *l1, const List *l2, ListCmpFn cmpFn)
{

}

void ListForEach(List *l, ListMapFn fn, void *auxData)
{

}
