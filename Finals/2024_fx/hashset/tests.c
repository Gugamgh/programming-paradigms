#include "hash_set.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "vector.h"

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
      printf("%s:%d Assertion failed: expected %s got %s\n", __FILE__, __LINE__, expected, actual); \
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

int HashInt(void* a) {
  return (*(int*)a) % 10;
}

int CmpInt(void* a, void* b) {
  return *(int*)a - *(int*)b;
}

bool Empty() {
  // ასეთ ტესტებს საბოლოო შეფასების დასაწერად არ ვიყენებთ.
  HashSet s;
  HashSetInit(&s, sizeof(int), HashInt, CmpInt, NULL);
  HashSetDestroy(&s);
  return true;
}

// Ints

bool Ints() {
  HashSet s;
  HashSetInit(&s, sizeof(int), HashInt, CmpInt, NULL);
  int k = 1;
  HashSetInsert(&s, &k);
  k = 2;
  HashSetInsert(&s, &k);
  k = 3;
  HashSetInsert(&s, &k);
  k = 1;
  ASSERT_TRUE(HashSetContains(&s, &k));
  k = 2;
  ASSERT_TRUE(HashSetContains(&s, &k));
  k = 3;
  ASSERT_TRUE(HashSetContains(&s, &k));
  HashSetDestroy(&s);
  return true;
}

bool Ints_Many_Unique() {
  HashSet s;
  HashSetInit(&s, sizeof(int), HashInt, CmpInt, NULL);
  for (int i = 0; i < 100; ++i) {
	HashSetInsert(&s, &i);
  }
  for (int i = 0; i < 100; ++i) {
	ASSERT_TRUE(HashSetContains(&s, &i));
  }
  for (int i = 100; i < 110; ++i) {
	ASSERT_FALSE(HashSetContains(&s, &i));
  }
  HashSetDestroy(&s);
  return true;
}

bool Ints_Many() {
  HashSet s;
  HashSetInit(&s, sizeof(int), HashInt, CmpInt, NULL);
  for (int i = 0; i < 100; ++i) {
	HashSetInsert(&s, &i);
  }
  for (int i = 99; i >= 0; --i) {
	HashSetInsert(&s, &i);
  }
  for (int i = 0; i < 100; ++i) {
	ASSERT_TRUE(HashSetContains(&s, &i));
  }
  for (int i = 100; i < 110; ++i) {
	ASSERT_FALSE(HashSetContains(&s, &i));
  }
  HashSetDestroy(&s);
  return true;
}

bool Ints_Many_Remove() {
  HashSet s;
  HashSetInit(&s, sizeof(int), HashInt, CmpInt, NULL);
  for (int i = 0; i < 100; ++i) {
	HashSetInsert(&s, &i);
  }
  for (int i = 0; i < 100; ++i) {
	ASSERT_TRUE(HashSetContains(&s, &i));
  }
  for (int i = 1; i < 100; i += 2) {
	HashSetRemove(&s, &i);
  }
  for (int i = 0; i < 100; ++i) {
	if (i % 2 == 0) {
	  ASSERT_TRUE(HashSetContains(&s, &i));
	} else {
	  ASSERT_FALSE(HashSetContains(&s, &i));
	}
  }
  HashSetDestroy(&s);
  return true;
}

bool Ints_Many_Size() {
  HashSet s;
  HashSetInit(&s, sizeof(int), HashInt, CmpInt, NULL);
  for (int i = 0; i < 100; ++i) {
	HashSetInsert(&s, &i);
  }
  ASSERT_INT_EQ(100, HashSetSize(&s));
  HashSetDestroy(&s);
  return true;
}

bool Ints_Many_CheckActuallyUsesHashFunction() {
  HashSet s;
  HashSetInit(&s, sizeof(int), HashInt, CmpInt, NULL);
  for (int i = 0; i < 100; ++i) {
	HashSetInsert(&s, &i);
	HashSetInsert(&s, &i);
	HashSetInsert(&s, &i);
  }
  ASSERT_INT_EQ(100, HashSetSize(&s));
  ASSERT_INT_EQ(10, VectorSize(&s.v));
  HashSetDestroy(&s);
  return true;
}

// Strings

int HashStr(void* elem) {
  char* s = *(char**)elem;
  int n = strlen(s);
  int ret = 0;
  for (int i = 0; i < n; ++i) {
	ret = (ret + s[i]) % 100;
  }
  return ret;
}

int CmpStr(void* a, void* b) {
  return strcmp(*(char**)a, *(char**)b);
}

void FreeStr(void* elem) {
  free(*(char**)elem);
}

bool Strings() {
  HashSet s;
  HashSetInit(&s, sizeof(char*), HashStr, CmpStr, FreeStr);
  char* x = strdup("foo");
  char* y = strdup("bar");
  char* z = strdup("freeuni");
  HashSetInsert(&s, &x);
  HashSetInsert(&s, &y);
  HashSetInsert(&s, &z);
  x = strdup("foo");
  y = strdup("bar");
  z = strdup("freeuni");
  ASSERT_TRUE(HashSetContains(&s, &x));
  ASSERT_TRUE(HashSetContains(&s, &y));
  ASSERT_TRUE(HashSetContains(&s, &z));
  free(x);
  free(y);
  free(z);
  HashSetDestroy(&s);
  return true;
}

bool Strings_Many() {
  HashSet s;
  HashSetInit(&s, sizeof(char*), HashStr, CmpStr, FreeStr);
  for (int i = 0; i < 100; ++i) {
	char* tmp = malloc(10);
	sprintf(tmp, "%d", i);
	HashSetInsert(&s, &tmp);
  }
  ASSERT_INT_EQ(100, HashSetSize(&s));
  char* tmp = strdup("29");
  HashSetRemove(&s, &tmp);
  free(tmp);
  ASSERT_INT_EQ(99, HashSetSize(&s));
  tmp = strdup("92");
  ASSERT_TRUE(HashSetContains(&s, &tmp));
  free(tmp);
  HashSetDestroy(&s);
  return true;
}

int main(int argc, char** argv) {
  TEST(Empty);
  TEST(Ints);
  TEST(Ints_Many_Unique);
  TEST(Ints_Many);
  TEST(Ints_Many_Remove);
  TEST(Ints_Many_Size);
  TEST(Ints_Many_CheckActuallyUsesHashFunction);
  TEST(Strings);
  TEST(Strings_Many);
  return 0;
}
