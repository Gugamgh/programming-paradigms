#ifndef PARADIGMS_PROBLEMS_STRING_SET_STRING_SET_H_
#define PARADIGMS_PROBLEMS_STRING_SET_STRING_SET_H_

#include <stdbool.h>

#include "vector.h"

typedef Vector StringSet;

void StringSetInit(StringSet* s);
void StringSetDestroy(StringSet* s);
bool StringSetInsert(StringSet* s, char* elem);
bool StringSetRemove(StringSet* s, char* elem);
bool StringSetContains(StringSet* s, char* elem);
int StringSetSize(StringSet* s);

#endif // PARADIGMS_PROBLEMS_STRING_SET_STRING_SET_H_
