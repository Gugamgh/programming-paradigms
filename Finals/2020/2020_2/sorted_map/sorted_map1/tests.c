#include "sorted_map.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ASSERT_TRUE(a) {						\
    bool actual = (a);							\
    if (!actual) {							\
      printf("%s:%d Assertion failed: expected true got false\n", __FILE__, __LINE__); \
      return false;							\
    }									\
  }

#define ASSERT_FALSE(a) {						\
    bool actual = (a);							\
    if (actual) {							\
      printf("%s:%d Assertion failed: expected false got true\n", __FILE__, __LINE__); \
      return false;							\
    }									\
  }

#define ASSERT_INT_EQ(a, b) {						\
    int expected = (a);							\
    int actual = (b);							\
    if (expected != actual) {						\
      printf("%s:%d Assertion failed: expected %d got %d\n", __FILE__, __LINE__, expected, actual); \
      return false;							\
    }									\
  }

#define ASSERT_STR_EQ(a, b) {						\
    char* expected = (a);						\
    char* actual = (b);							\
    if (strcmp(expected, actual) != 0) {				\
      printf("%s:%d Assertion failed: expected \"%s\" got \"%s\"\n", __FILE__, __LINE__, expected, actual); \
      return false;							\
    }									\
  }

#define TEST(t) {				\
    printf("-- TESTING: %s\n", #t);		\
    if (t()) {					\
      printf("TEST %s: SUCCEEDED\n", #t);	\
    }						\
    else {					\
      printf("TEST %s: FAILED\n", #t);		\
    }						\
    printf("####\n\n");				\
  }

int IntCmp(void* a, void* b) {
  return *(int*)a - *(int*)b;
}

int StrCmp(void* a, void* b) {
  return strcmp(*(char**)a, *(char**)b);
}

void StrFree(void* a) {
  free(*(char**)a);
}

// Integers

bool Empty() {
  SortedMap m;
  SortedMapInit(&m, sizeof(int), sizeof(int), IntCmp, /*key_free_fn=*/NULL, /*value_free_fn=*/NULL);
  ASSERT_INT_EQ(0, SortedMapSize(&m));
  SortedMapDestroy(&m);
  return true;
}

bool Ints_InsertGet() {
  int a = 1;
  int b = 2;
  int c = 3;
  int x = 10;
  int y = 11;
  int z = 12;
  SortedMap m;
  SortedMapInit(&m, sizeof(int), sizeof(int), IntCmp, /*key_free_fn=*/NULL, /*value_free_fn=*/NULL);
  ASSERT_INT_EQ(0, SortedMapSize(&m));
  
  // Insert (a, x)
  SortedMapInsert(&m, &a, &x);
  ASSERT_INT_EQ(1, SortedMapSize(&m));
  ASSERT_INT_EQ(a, *(int*)SortedMapGet(&m, 0));
  // Insert (c, z)
  SortedMapInsert(&m, &c, &z);
  ASSERT_INT_EQ(2, SortedMapSize(&m));
  ASSERT_INT_EQ(a, *(int*)SortedMapGet(&m, 0));
  ASSERT_INT_EQ(c, *(int*)SortedMapGet(&m, 1));
  // Insert (b, y)
  
  SortedMapInsert(&m, &b, &y);
  ASSERT_INT_EQ(3, SortedMapSize(&m));
  ASSERT_INT_EQ(a, *(int*)SortedMapGet(&m, 0));
  ASSERT_INT_EQ(b, *(int*)SortedMapGet(&m, 1));
  ASSERT_INT_EQ(c, *(int*)SortedMapGet(&m, 2));
  SortedMapDestroy(&m);
  return true;
}

bool Ints_InsertPopGet() {
  int a = 1;
  int b = 2;
  int c = 3;
  int x = 10;
  int y = 11;
  int z = 12;
  int v;
  SortedMap m;
  SortedMapInit(&m, sizeof(int), sizeof(int), IntCmp, /*key_free_fn=*/NULL, /*value_free_fn=*/NULL);
  ASSERT_INT_EQ(0, SortedMapSize(&m));
  // Insert (a, x)
  SortedMapInsert(&m, &a, &x);
  // Insert (c, z)
  SortedMapInsert(&m, &c, &z);
  // Pop a -> x
  ASSERT_TRUE(SortedMapPop(&m, &a, &v));
  ASSERT_INT_EQ(1, SortedMapSize(&m));
  ASSERT_INT_EQ(x, v);
  ASSERT_INT_EQ(c, *(int*)SortedMapGet(&m, 0));
  // Insert (b, y)
  SortedMapInsert(&m, &b, &y);
  // Pop c -> z
  ASSERT_TRUE(SortedMapPop(&m, &c, &v));
  ASSERT_INT_EQ(1, SortedMapSize(&m));
  ASSERT_INT_EQ(z, v);
  ASSERT_TRUE(SortedMapPop(&m, &b, &v));
  ASSERT_INT_EQ(0, SortedMapSize(&m));
  ASSERT_INT_EQ(y, v);
  SortedMapDestroy(&m);
  return true;
}

bool Ints_PopUnknown() {
  int a = 1;
  int b = 2;
  int x = 10;
  int y = 11;
  int u = 1000;
  int v;
  SortedMap m;
  SortedMapInit(&m, sizeof(int), sizeof(int), IntCmp, /*key_free_fn=*/NULL, /*value_free_fn=*/NULL);
  ASSERT_INT_EQ(0, SortedMapSize(&m));
  ASSERT_FALSE(SortedMapPop(&m, &u, &v));
  SortedMapInsert(&m, &a, &x);
  SortedMapInsert(&m, &b, &y);
  ASSERT_FALSE(SortedMapPop(&m, &u, &v));
  SortedMapDestroy(&m);
  return true;
}

bool Ints_Many() {
  const int n = 1000;
  SortedMap m;
  SortedMapInit(&m, sizeof(int), sizeof(int), IntCmp, /*key_free_fn=*/NULL, /*value_free_fn=*/NULL);
  for (int v = 0; v < n; ++v) {
    int k = n - v;
    SortedMapInsert(&m, &k, &v);
    ASSERT_INT_EQ(v + 1, SortedMapSize(&m));
  }
  for (int k = 1; k <= n; ++k) {
    int v;
    ASSERT_TRUE(SortedMapPop(&m, &k, &v));
    ASSERT_INT_EQ(n - k, v);
    ASSERT_INT_EQ(n - k, SortedMapSize(&m));
  }
  SortedMapDestroy(&m);
  return true;
}

// (String, Integer) pairs

bool StrInts_Empty() {
  SortedMap m;
  SortedMapInit(&m, sizeof(char*), sizeof(int), StrCmp, StrFree, /*value_free_fn=*/NULL);
  ASSERT_INT_EQ(0, SortedMapSize(&m));
  SortedMapDestroy(&m);
  return true;
}

bool StrInts_InsertGet() {
  char* a = strdup("1one");
  char* b = strdup("2two");
  char* c = strdup("3three");
  int x = 1;
  int y = 2;
  int z = 3;
  SortedMap m;
  SortedMapInit(&m, sizeof(char*), sizeof(int), StrCmp, StrFree, /*value_free_fn=*/NULL);
  ASSERT_INT_EQ(0, SortedMapSize(&m));
  // Insert (a, x)
  SortedMapInsert(&m, &a, &x);
  ASSERT_INT_EQ(1, SortedMapSize(&m));
  ASSERT_STR_EQ("1one", *(char**)SortedMapGet(&m, 0));
  // Insert (c, z)
  SortedMapInsert(&m, &c, &z);
  ASSERT_INT_EQ(2, SortedMapSize(&m));
  ASSERT_STR_EQ("1one", *(char**)SortedMapGet(&m, 0));
  ASSERT_STR_EQ("3three", *(char**)SortedMapGet(&m, 1));
  // Insert (b, y)
  SortedMapInsert(&m, &b, &y);
  ASSERT_INT_EQ(3, SortedMapSize(&m));
  ASSERT_STR_EQ("1one", *(char**)SortedMapGet(&m, 0));
  ASSERT_STR_EQ("2two", *(char**)SortedMapGet(&m, 1));
  ASSERT_STR_EQ("3three", *(char**)SortedMapGet(&m, 2));
  SortedMapDestroy(&m);
  return true;
}

bool StrInts_Many_PopUnknown() {
  const int n = 1000;
  SortedMap m;
  SortedMapInit(&m, sizeof(char*), sizeof(int), StrCmp, StrFree, /*value_free_fn=*/NULL);
  for (int v = 0; v < n; ++v) {
    char s[10];
    sprintf(s, "%d", n - v);
    char* k = strdup(s);
    SortedMapInsert(&m, &k, &v);
    ASSERT_INT_EQ(v + 1, SortedMapSize(&m));
  }
  for (int k = 1; k <= n; ++k) {
    char* s = malloc(10 * sizeof(char));
    sprintf(s, "%d", k);
    int v;
    ASSERT_TRUE(SortedMapPop(&m, &s, &v));
    ASSERT_INT_EQ(n - k, v);
    ASSERT_INT_EQ(n - k, SortedMapSize(&m));
    free(s);
  }
  char* unknown = "foobar";
  int v;
  ASSERT_FALSE(SortedMapPop(&m, &unknown, &v));
  SortedMapDestroy(&m);
  return true;
}

// (String, String) pairs

bool StrStrs_Many_PopUnknown() {
  const int n = 1000;
  SortedMap m;
  SortedMapInit(&m, sizeof(char*), sizeof(char*), StrCmp, StrFree, StrFree);
  for (int v = 0; v < n; ++v) {
    char s[10];
    sprintf(s, "%d", n - v);
    char* k = strdup(s);
    sprintf(s, "%d", v);
    char* w = strdup(s);
    SortedMapInsert(&m, &k, &w);
    ASSERT_INT_EQ(v + 1, SortedMapSize(&m));
  }
  // Popping only half of the elements
  for (int k = 1; k <= n / 2; ++k) {
    char* s = malloc(10 * sizeof(char));
    sprintf(s, "%d", k);
    char* w = malloc(10 * sizeof(char));
    sprintf(w, "%d", n - k);
    char* v;
    ASSERT_TRUE(SortedMapPop(&m, &s, &v));
    ASSERT_STR_EQ(w, v);
    ASSERT_INT_EQ(n - k, SortedMapSize(&m));
    free(s);
    free(w);
    free(v);
  }
  char* unknown = "foobar";
  int v;
  ASSERT_FALSE(SortedMapPop(&m, &unknown, &v));
  SortedMapDestroy(&m);
  return true;
}

// Duplicates

bool Ints_Duplicates() {
  int a = 1;
  int b = 2;
  int c = 3;
  int x = 10;
  int y = 11;
  int z = 12;
  int v;
  SortedMap m;
  SortedMapInit(&m, sizeof(int), sizeof(int), IntCmp, /*key_free_fn=*/NULL, /*value_free_fn=*/NULL);
  ASSERT_INT_EQ(0, SortedMapSize(&m));
  // Insert (a, x)
  SortedMapInsert(&m, &a, &x);
  // Insert (c, z)
  SortedMapInsert(&m, &c, &z);
  // Insert (a, y)
  SortedMapInsert(&m, &a, &y);
  // Pop a -> x
  ASSERT_TRUE(SortedMapPop(&m, &a, &v));
  ASSERT_INT_EQ(1, SortedMapSize(&m));
  ASSERT_INT_EQ(y, v);
  // Insert (b, y)
  SortedMapInsert(&m, &b, &y);
  // Insert (b, x)
  SortedMapInsert(&m, &b, &x);
  // Pop c -> z
  ASSERT_TRUE(SortedMapPop(&m, &c, &v));
  ASSERT_INT_EQ(1, SortedMapSize(&m));
  ASSERT_INT_EQ(z, v);
  ASSERT_TRUE(SortedMapPop(&m, &b, &v));
  ASSERT_INT_EQ(0, SortedMapSize(&m));
  ASSERT_INT_EQ(x, v);
  SortedMapDestroy(&m);
  return true;
}

bool StrStrs_Duplicates() {
  char* a = "1one";
  char* b = "2two";
  char* c = "3three";
  char* x = "11111111111";
  char* y = "222222";
  char* z = "33333333333333";
  char* k;
  char* v;
  char* w;
  SortedMap m;
  SortedMapInit(&m, sizeof(char*), sizeof(char*), StrCmp, StrFree, StrFree);
  ASSERT_INT_EQ(0, SortedMapSize(&m));
  // Insert (a, x)
  k = strdup(a);
  v = strdup(x);
  SortedMapInsert(&m, &k, &v);
  ASSERT_INT_EQ(1, SortedMapSize(&m));
  // Insert (c, z)
  k = strdup(c);
  v = strdup(z);
  SortedMapInsert(&m, &k, &v);
  ASSERT_INT_EQ(2, SortedMapSize(&m));
  // Insert (a, y)
  k = strdup(a);
  v = strdup(y);
  SortedMapInsert(&m, &k, &v);
  ASSERT_INT_EQ(2, SortedMapSize(&m));
  ASSERT_TRUE(SortedMapPop(&m, &a, &w));
  ASSERT_STR_EQ(y, w);
  free(w);
  SortedMapDestroy(&m);
  return true;
}

int main(int argc, char** argv) {
  TEST(Empty);
  TEST(Ints_InsertGet);
  TEST(Ints_InsertPopGet);
  TEST(Ints_PopUnknown);
  TEST(Ints_Many);
  TEST(StrInts_Empty);
  TEST(StrInts_InsertGet);
  TEST(StrInts_Many_PopUnknown);
  TEST(StrStrs_Many_PopUnknown);
  TEST(Ints_Duplicates);
  TEST(StrStrs_Duplicates);
  return 0;
}
