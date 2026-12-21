#include "vector.h"
#include "multi_set.h"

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

int StrCmp(void* a, void* b) {
  return strcmp(*(char**)a, *(char**)b);
}

void StrFree(void* a) {
  printf("%s\n", *(char**)a);
  return free(*(char**)a);
}

bool Empty_Init_Destroy() {
  MultiSet ms;
  MultiSetInit(&ms, sizeof(char*), StrCmp, StrFree);
  ASSERT_INT_EQ(0, MultiSetSize(&ms));
  MultiSetDestroy(&ms);
  return true;
}

bool OneElement_Insert() {
  MultiSet ms;
  MultiSetInit(&ms, sizeof(char*), StrCmp, StrFree);
  ASSERT_INT_EQ(0, MultiSetSize(&ms));
  char* x = strdup("foo");
  ASSERT_TRUE(MultiSetInsert(&ms, &x));
  ASSERT_INT_EQ(1, MultiSetSize(&ms));
  MultiSetDestroy(&ms);
  return true;
}

bool OneElement_Insert_Remove() {
  MultiSet ms;
  MultiSetInit(&ms, sizeof(char*), StrCmp, StrFree);
  ASSERT_INT_EQ(0, MultiSetSize(&ms));
  char* x = strdup("foo");
  ASSERT_TRUE(MultiSetInsert(&ms, &x));
  ASSERT_INT_EQ(1, MultiSetSize(&ms));
  char* y = "foo";
  ASSERT_TRUE(MultiSetRemove(&ms, &y));
  ASSERT_INT_EQ(0, MultiSetSize(&ms));
  MultiSetDestroy(&ms);
  return true;
}

bool OneElement_Insert_Count_Remove_Count() {
  MultiSet ms;
  MultiSetInit(&ms, sizeof(char*), StrCmp, StrFree);
  ASSERT_INT_EQ(0, MultiSetSize(&ms));
  char* x = strdup("foo");
  ASSERT_TRUE(MultiSetInsert(&ms, &x));
  ASSERT_INT_EQ(1, MultiSetSize(&ms));
  char* y = "foo";
  ASSERT_INT_EQ(1, MultiSetCount(&ms, &y));
  ASSERT_TRUE(MultiSetRemove(&ms, &y));
  ASSERT_INT_EQ(0, MultiSetSize(&ms));
  ASSERT_INT_EQ(0, MultiSetCount(&ms, &y));
  MultiSetDestroy(&ms);
  return true;
}

bool Empty_Count() {
  MultiSet ms;
  MultiSetInit(&ms, sizeof(char*), StrCmp, StrFree);
  ASSERT_INT_EQ(0, MultiSetSize(&ms));
  char* x = "unknown";
  ASSERT_INT_EQ(0, MultiSetCount(&ms, &x));
  MultiSetDestroy(&ms);
  return true;
}

bool OneElement_Repeated() {
  MultiSet ms;
  MultiSetInit(&ms, sizeof(char*), StrCmp, StrFree);
  for (int i = 0; i < 3; ++i) {
    char* x = strdup("foo");
    bool new_element_created = MultiSetInsert(&ms, &x);
    if (i == 0) {
      ASSERT_TRUE(new_element_created);
    } else {
      ASSERT_FALSE(new_element_created);
    }
  }
  char* x = "foo";
  for (int i = 0; i < 3; ++i) {
    bool size_decreased = MultiSetRemove(&ms, &x);
    if (i == 2) {
      ASSERT_TRUE(size_decreased);
      ASSERT_INT_EQ(0, MultiSetSize(&ms));
    } else {
      ASSERT_FALSE(size_decreased);
      ASSERT_INT_EQ(1, MultiSetSize(&ms));
    }
  }
  MultiSetDestroy(&ms);
  return true;
}

bool OnlyInserts() {
  MultiSet ms;
  MultiSetInit(&ms, sizeof(char*), StrCmp, StrFree);
  ASSERT_INT_EQ(0, MultiSetSize(&ms));
  char* x = strdup("foo");
  char* y = strdup("bar");
  char* z = strdup("dev");
  ASSERT_TRUE(MultiSetInsert(&ms, &x));
  ASSERT_INT_EQ(1, MultiSetSize(&ms));
  ASSERT_TRUE(MultiSetInsert(&ms, &y));
  ASSERT_INT_EQ(2, MultiSetSize(&ms));
  ASSERT_TRUE(MultiSetInsert(&ms, &z));
  ASSERT_INT_EQ(3, MultiSetSize(&ms));
  MultiSetDestroy(&ms);
  return true;
}

bool RemoveUnknown() {
  MultiSet ms;
  MultiSetInit(&ms, sizeof(char*), StrCmp, StrFree);
  ASSERT_INT_EQ(0, MultiSetSize(&ms));
  char* x = strdup("foo");
  ASSERT_TRUE(MultiSetInsert(&ms, &x));
  ASSERT_INT_EQ(1, MultiSetSize(&ms));
  char* y = "bar";
  ASSERT_FALSE(MultiSetRemove(&ms, &y));
  ASSERT_INT_EQ(1, MultiSetSize(&ms));
  MultiSetDestroy(&ms);
  return true;
}

int main(int argc, char** argv) {
  TEST(Empty_Init_Destroy);
  TEST(OneElement_Insert);
  TEST(OneElement_Insert_Remove);
  TEST(OneElement_Insert_Count_Remove_Count);
  TEST(Empty_Count);
  TEST(OneElement_Repeated);
  TEST(OnlyInserts);
  TEST(RemoveUnknown);
  return 0;
}
