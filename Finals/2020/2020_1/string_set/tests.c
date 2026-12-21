#include "string_set.h"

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

bool OneElement() {
  StringSet s;
  StringSetInit(&s);
  ASSERT_FALSE(StringSetContains(&s, "foo"));
  ASSERT_TRUE(StringSetInsert(&s, strdup("foo"))); // !!! strdup
  ASSERT_TRUE(StringSetContains(&s, "foo"));
  ASSERT_INT_EQ(1, StringSetSize(&s));
  ASSERT_FALSE(StringSetRemove(&s, "bar"));
  ASSERT_INT_EQ(1, StringSetSize(&s));
  ASSERT_TRUE(StringSetRemove(&s, "foo"));
  ASSERT_FALSE(StringSetContains(&s, "foo"));
  ASSERT_INT_EQ(0, StringSetSize(&s));
  StringSetDestroy(&s);
  return true;
}

bool ThreeElements() {
  char* a = strdup("foo");
  char* b = strdup("bar");
  char* c = strdup("buzz");
  StringSet s;
  StringSetInit(&s);
  ASSERT_TRUE(StringSetInsert(&s, a));
  ASSERT_INT_EQ(1, StringSetSize(&s));
  ASSERT_TRUE(StringSetInsert(&s, b));
  ASSERT_INT_EQ(2, StringSetSize(&s));
  ASSERT_TRUE(StringSetInsert(&s, c));
  ASSERT_INT_EQ(3, StringSetSize(&s));
  ASSERT_TRUE(StringSetContains(&s, "foo"));
  ASSERT_TRUE(StringSetContains(&s, "bar"));
  ASSERT_TRUE(StringSetContains(&s, "buzz"));
  ASSERT_TRUE(StringSetRemove(&s, "foo"));
  ASSERT_TRUE(StringSetRemove(&s, "bar"));
  ASSERT_TRUE(StringSetRemove(&s, "buzz"));
  ASSERT_INT_EQ(0, StringSetSize(&s));
  StringSetDestroy(&s);
  return true;
}

bool ManyElements() {
  StringSet s;
  StringSetInit(&s);
  for (int i = 0; i < 100; i++) {
    char tmp[10];
    sprintf(tmp, "%d\0", i);
    ASSERT_TRUE(StringSetInsert(&s, strdup(tmp))); // !!! strdup
    ASSERT_INT_EQ(i + 1, StringSetSize(&s));
  }
  for (int i = 99; i >= 0; i--) {
    char tmp[10];
    sprintf(tmp, "%d\0", i);
    ASSERT_TRUE(StringSetRemove(&s, tmp));
    ASSERT_INT_EQ(i, StringSetSize(&s));
  }
  StringSetDestroy(&s);
  return true;
}

bool DuplicateElements() {
  char* a = strdup("foo");
  char* b = strdup("foo");
  StringSet s;
  StringSetInit(&s);
  ASSERT_TRUE(StringSetInsert(&s, a));
  ASSERT_INT_EQ(1, StringSetSize(&s));
  ASSERT_FALSE(StringSetInsert(&s, b));
  ASSERT_INT_EQ(1, StringSetSize(&s));
  ASSERT_TRUE(StringSetContains(&s, "foo"));
  ASSERT_FALSE(StringSetContains(&s, "bar"));
  ASSERT_FALSE(StringSetRemove(&s, "foo"));
  ASSERT_INT_EQ(1, StringSetSize(&s));
  ASSERT_TRUE(StringSetContains(&s, "foo"));
  ASSERT_TRUE(StringSetRemove(&s, "foo"));
  ASSERT_FALSE(StringSetContains(&s, "foo"));
  ASSERT_INT_EQ(0, StringSetSize(&s));
  StringSetDestroy(&s);
  return true;
}

int main(int argc, char** argv) {
  TEST(OneElement);
  TEST(ThreeElements);
  TEST(ManyElements);
  TEST(DuplicateElements);
  
  return 0;
}
