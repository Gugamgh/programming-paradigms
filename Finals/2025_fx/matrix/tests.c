#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <assert.h>
#include "matrix.h"

// ===================== Testing Macros =====================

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

#define ASSERT_PTR_EQ(a, b) {						\
    void* expected = (a);							\
    void* actual = (b);							\
    if (expected != actual) {						\
      printf("%s:%d Assertion failed: expected %p got %p\n", __FILE__, __LINE__, expected, actual); \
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
      passed_tests++; \
    }						\
    else {					\
      printf("TEST %s: FAILED\n", #t);		\
      failed_tests++; \
    }						\
    printf("####\n\n");				\
  }

static int passed_tests = 0;
static int failed_tests = 0;

void StrFree(void* elem) {
    char** str_ptr = (char**)elem;
    if (*str_ptr != NULL) {
        free(*str_ptr);
        *str_ptr = NULL;
    }
}

// ===================== Basic Matrix Tests =====================

bool MatrixInitDestroy() {
    Matrix m;
    MatrixInit(&m, sizeof(int), 3, 4, NULL);
    ASSERT_INT_EQ(3, MatrixRows(&m));
    ASSERT_INT_EQ(4, MatrixCols(&m));
    MatrixDestroy(&m);
    return true;
}

bool MatrixGetSetInt() {
    Matrix m;
    MatrixInit(&m, sizeof(int), 2, 3, NULL);

    int values[6] = {10, 20, 30, 40, 50, 60};
    for (int r = 0; r < 2; r++) {
        for (int c = 0; c < 3; c++) {
            MatrixSet(&m, r, c, &values[r * 3 + c]);
        }
    }

    ASSERT_INT_EQ(10, *(int*)MatrixGet(&m, 0, 0));
    ASSERT_INT_EQ(20, *(int*)MatrixGet(&m, 0, 1));
    ASSERT_INT_EQ(30, *(int*)MatrixGet(&m, 0, 2));
    ASSERT_INT_EQ(40, *(int*)MatrixGet(&m, 1, 0));
    ASSERT_INT_EQ(50, *(int*)MatrixGet(&m, 1, 1));
    ASSERT_INT_EQ(60, *(int*)MatrixGet(&m, 1, 2));

    MatrixDestroy(&m);
    return true;
}

bool MatrixOverwrite() {
    Matrix m;
    MatrixInit(&m, sizeof(int), 2, 2, NULL);

    int v1 = 100, v2 = 200;
    MatrixSet(&m, 0, 0, &v1);
    ASSERT_INT_EQ(100, *(int*)MatrixGet(&m, 0, 0));

    MatrixSet(&m, 0, 0, &v2);
    ASSERT_INT_EQ(200, *(int*)MatrixGet(&m, 0, 0));

    MatrixDestroy(&m);
    return true;
}

// ===================== Contiguous Memory Test (30% penalty if fails) =====================

bool ContiguousMemory() {
    Matrix m;
    MatrixInit(&m, sizeof(int), 3, 4, NULL);  // 3 rows, 4 cols

    // Get pointers to elements
    int* p00 = (int*)MatrixGet(&m, 0, 0);
    int* p01 = (int*)MatrixGet(&m, 0, 1);
    int* p10 = (int*)MatrixGet(&m, 1, 0);
    int* p23 = (int*)MatrixGet(&m, 2, 3);

    // Check contiguous row-major layout:
    // Adjacent columns should be 1 int apart
    ASSERT_PTR_EQ(p00 + 1, p01);

    // Next row starts 4 ints after current row start
    ASSERT_PTR_EQ(p00 + 4, p10);

    // Element (2,3) should be at offset 2*4 + 3 = 11
    ASSERT_PTR_EQ(p00 + 11, p23);

    MatrixDestroy(&m);
    return true;
}

bool ContiguousMemoryDifferentSizes() {
    // Test with larger elem_size (double)
    Matrix m;
    MatrixInit(&m, sizeof(double), 2, 5, NULL);

    double* p00 = (double*)MatrixGet(&m, 0, 0);
    double* p04 = (double*)MatrixGet(&m, 0, 4);
    double* p10 = (double*)MatrixGet(&m, 1, 0);

    ASSERT_PTR_EQ(p00 + 4, p04);
    ASSERT_PTR_EQ(p00 + 5, p10);

    MatrixDestroy(&m);
    return true;
}

// ===================== Map Test =====================

typedef struct {
    int sum;
    int count;
} SumAux;

void sum_mapper(void* elem, void* aux) {
    SumAux* sa = (SumAux*)aux;
    sa->sum += *(int*)elem;
    sa->count++;
}

bool MatrixMapTest() {
    Matrix m;
    MatrixInit(&m, sizeof(int), 2, 3, NULL);

    int val = 0;
    for (int r = 0; r < 2; r++) {
        for (int c = 0; c < 3; c++) {
            val++;
            MatrixSet(&m, r, c, &val);
        }
    }
    // Matrix now contains: 1 2 3 / 4 5 6

    SumAux aux = {0, 0};
    MatrixMap(&m, sum_mapper, &aux);

    ASSERT_INT_EQ(21, aux.sum);   // 1+2+3+4+5+6 = 21
    ASSERT_INT_EQ(6, aux.count);

    MatrixDestroy(&m);
    return true;
}

// Test that map visits elements in row-major order
static int order_counter = 0;
static int expected_order[6] = {1, 2, 3, 4, 5, 6};
static bool order_correct = true;

void order_checker(void* elem, void* aux) {
    (void)aux;
    if (*(int*)elem != expected_order[order_counter]) {
        order_correct = false;
    }
    order_counter++;
}

bool MatrixMapOrder() {
    Matrix m;
    MatrixInit(&m, sizeof(int), 2, 3, NULL);

    int val = 0;
    for (int r = 0; r < 2; r++) {
        for (int c = 0; c < 3; c++) {
            val++;
            MatrixSet(&m, r, c, &val);
        }
    }

    order_counter = 0;
    order_correct = true;
    MatrixMap(&m, order_checker, NULL);
    ASSERT_TRUE(order_correct);
    ASSERT_INT_EQ(6, order_counter);

    MatrixDestroy(&m);
    return true;
}

// ===================== FreeFn Tests =====================

static int free_call_count = 0;

typedef struct {
    char* name;
} NamedItem;

void named_item_free(void* elem) {
    NamedItem* item = (NamedItem*)elem;
    if (item->name != NULL) {
        free(item->name);
        item->name = NULL;
        free_call_count++;
    }
}

bool MatrixWithFreeFn() {
    Matrix m;
    MatrixInit(&m, sizeof(NamedItem), 2, 2, named_item_free);

    free_call_count = 0;

    NamedItem items[4];
    items[0].name = strdup("Alice");
    items[1].name = strdup("Bob");
    items[2].name = strdup("Charlie");
    items[3].name = strdup("Diana");

    MatrixSet(&m, 0, 0, &items[0]);
    MatrixSet(&m, 0, 1, &items[1]);
    MatrixSet(&m, 1, 0, &items[2]);
    MatrixSet(&m, 1, 1, &items[3]);

    MatrixDestroy(&m);

    // Should have called free_fn for all 4 elements
    ASSERT_INT_EQ(4, free_call_count);

    return true;
}

bool MatrixOverwriteWithFreeFn() {
    Matrix m;
    MatrixInit(&m, sizeof(NamedItem), 1, 1, named_item_free);

    free_call_count = 0;

    NamedItem item1 = {strdup("First")};
    MatrixSet(&m, 0, 0, &item1);

    NamedItem item2 = {strdup("Second")};
    MatrixSet(&m, 0, 0, &item2);  // Should free "First"

    ASSERT_INT_EQ(1, free_call_count);  // One free for overwrite

    MatrixDestroy(&m);
    ASSERT_INT_EQ(2, free_call_count);  // One more for destroy

    return true;
}

bool MatrixStringsWithDynamicMemory() {
    Matrix m;
    // Initialize matrix to store char* (string pointers)
    MatrixInit(&m, sizeof(char*), 2, 2, StrFree);

    // Add dynamically allocated strings
    char* s1 = strdup("Hello");
    char* s2 = strdup("World");
    char* s3 = strdup("Matrix");
    char* s4 = strdup("Test");

    MatrixSet(&m, 0, 0, &s1);
    MatrixSet(&m, 0, 1, &s2);
    MatrixSet(&m, 1, 0, &s3);
    MatrixSet(&m, 1, 1, &s4);

    // Verify strings are stored correctly
    ASSERT_STR_EQ("Hello", *(char**)MatrixGet(&m, 0, 0));
    ASSERT_STR_EQ("World", *(char**)MatrixGet(&m, 0, 1));

    // Overwrite with new dynamic string
    // StrFree should be called on "Hello" internally by MatrixSet
    char* new_s1 = strdup("Overwritten");
    MatrixSet(&m, 0, 0, &new_s1);

    ASSERT_STR_EQ("Overwritten", *(char**)MatrixGet(&m, 0, 0));

    MatrixDestroy(&m); // Should free all remaining strings
    return true;
}

// ===================== AddRow/AddCol Tests =====================

bool MatrixAddRowTest() {
    Matrix m;
    MatrixInit(&m, sizeof(int), 2, 3, NULL);

    // Fill initial 2x3 matrix
    int val = 0;
    for (int r = 0; r < 2; r++) {
        for (int c = 0; c < 3; c++) {
            val++;
            MatrixSet(&m, r, c, &val);
        }
    }
    // Matrix: 1 2 3 / 4 5 6

    MatrixAddRow(&m);
    ASSERT_INT_EQ(3, MatrixRows(&m));
    ASSERT_INT_EQ(3, MatrixCols(&m));

    // Old values should be preserved
    ASSERT_INT_EQ(1, *(int*)MatrixGet(&m, 0, 0));
    ASSERT_INT_EQ(6, *(int*)MatrixGet(&m, 1, 2));

    // New row should be accessible
    int newval = 99;
    MatrixSet(&m, 2, 1, &newval);
    ASSERT_INT_EQ(99, *(int*)MatrixGet(&m, 2, 1));

    MatrixDestroy(&m);
    return true;
}

bool MatrixAddColTest() {
    Matrix m;
    MatrixInit(&m, sizeof(int), 2, 3, NULL);

    // Fill initial 2x3 matrix
    int val = 0;
    for (int r = 0; r < 2; r++) {
        for (int c = 0; c < 3; c++) {
            val++;
            MatrixSet(&m, r, c, &val);
        }
    }
    // Matrix: 1 2 3 / 4 5 6

    MatrixAddCol(&m);
    ASSERT_INT_EQ(2, MatrixRows(&m));
    ASSERT_INT_EQ(4, MatrixCols(&m));

    // Old values should be preserved
    ASSERT_INT_EQ(1, *(int*)MatrixGet(&m, 0, 0));
    ASSERT_INT_EQ(3, *(int*)MatrixGet(&m, 0, 2));
    ASSERT_INT_EQ(4, *(int*)MatrixGet(&m, 1, 0));
    ASSERT_INT_EQ(6, *(int*)MatrixGet(&m, 1, 2));

    // New column should be accessible
    int newval = 77;
    MatrixSet(&m, 0, 3, &newval);
    MatrixSet(&m, 1, 3, &newval);
    ASSERT_INT_EQ(77, *(int*)MatrixGet(&m, 0, 3));
    ASSERT_INT_EQ(77, *(int*)MatrixGet(&m, 1, 3));

    MatrixDestroy(&m);
    return true;
}

bool MatrixAddRowContiguous() {
    Matrix m;
    MatrixInit(&m, sizeof(int), 2, 3, NULL);

    MatrixAddRow(&m);  // Now 3x3

    int* p00 = (int*)MatrixGet(&m, 0, 0);
    int* p20 = (int*)MatrixGet(&m, 2, 0);

    // Row 2 should start at offset 2 * 3 = 6
    ASSERT_PTR_EQ(p00 + 6, p20);

    MatrixDestroy(&m);
    return true;
}

bool MatrixAddColContiguous() {
    Matrix m;
    MatrixInit(&m, sizeof(int), 2, 3, NULL);

    MatrixAddCol(&m);  // Now 2x4

    int* p00 = (int*)MatrixGet(&m, 0, 0);
    int* p03 = (int*)MatrixGet(&m, 0, 3);
    int* p10 = (int*)MatrixGet(&m, 1, 0);

    // After adding column, layout should still be contiguous row-major
    ASSERT_PTR_EQ(p00 + 3, p03);
    ASSERT_PTR_EQ(p00 + 4, p10); // Row 1 starts at offset 4 (new cols count)

    MatrixDestroy(&m);
    return true;
}

// ===================== ShiftRows Tests =====================

bool MatrixShiftRowsByTest() {
    Matrix m;
    MatrixInit(&m, sizeof(int), 4, 2, NULL);

    // Matrix:
    // 0: 1 2
    // 1: 3 4
    // 2: 5 6
    // 3: 7 8
    int val = 1;
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 2; c++) {
            MatrixSet(&m, r, c, &val);
            val++;
        }
    }

    // Shift by 1:
    // 7 8
    // 1 2
    // 3 4
    // 5 6
    MatrixShiftRowsBy(&m, 1);
    ASSERT_INT_EQ(7, *(int*)MatrixGet(&m, 0, 0));
    ASSERT_INT_EQ(8, *(int*)MatrixGet(&m, 0, 1));
    ASSERT_INT_EQ(1, *(int*)MatrixGet(&m, 1, 0));

    // Shift by 2 more (total 3):
    // 3 4
    // 5 6
    // 7 8
    // 1 2
    MatrixShiftRowsBy(&m, 2);
    ASSERT_INT_EQ(3, *(int*)MatrixGet(&m, 0, 0));
    ASSERT_INT_EQ(4, *(int*)MatrixGet(&m, 0, 1));
    ASSERT_INT_EQ(5, *(int*)MatrixGet(&m, 1, 0));

    // Check contiguous memory
    int* p00 = (int*)MatrixGet(&m, 0, 0); 
    int* p10 = (int*)MatrixGet(&m, 1, 0);

    ASSERT_PTR_EQ(p00 + 2, p10);

    MatrixDestroy(&m);
    return true;
}

// ===================== Main =====================

int main(int argc, char** argv) {
    TEST(MatrixInitDestroy);
    TEST(MatrixGetSetInt);
    TEST(MatrixOverwrite);
    TEST(MatrixMapTest);
    TEST(MatrixMapOrder);

    TEST(ContiguousMemory);
    TEST(ContiguousMemoryDifferentSizes);

    TEST(MatrixWithFreeFn);
    TEST(MatrixOverwriteWithFreeFn);
    TEST(MatrixStringsWithDynamicMemory);

    TEST(MatrixShiftRowsByTest);
    TEST(MatrixAddColTest);
    TEST(MatrixAddRowContiguous);
    TEST(MatrixAddColContiguous);


    printf("\nPassed: %d\nFailed: %d\n", passed_tests, failed_tests);
    return failed_tests == 0 ? 0 : 1;
}
