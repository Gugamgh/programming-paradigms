#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

void printNumber(int x);

typedef struct {
    int n;
    sem_t zeroSem;   // zero's turn (starts at 1 -> zero goes first)
    sem_t evenSem;   // even's turn
    sem_t oddSem;    // odd's turn
} ZeroEvenOdd;

ZeroEvenOdd* zeroEvenOddCreate(int n) {
    ZeroEvenOdd* obj = (ZeroEvenOdd*) malloc(sizeof(ZeroEvenOdd));
    obj->n = n;
    sem_init(&obj->zeroSem, 0, 1);
    sem_init(&obj->evenSem, 0, 0);
    sem_init(&obj->oddSem, 0, 0);
    return obj;
}

void zero(ZeroEvenOdd* obj) {
    for (int i = 1; i <= obj->n; i++) {
        sem_wait(&obj->zeroSem);
        printNumber(0);
        // next number is i: give the turn to odd or even
        (i % 2 == 1) ? sem_post(&obj->oddSem) : sem_post(&obj->evenSem);
    }
}

void even(ZeroEvenOdd* obj) {
    for (int i = 2; i <= obj->n; i += 2) {      // 2, 4, ... up to n
        sem_wait(&obj->evenSem);
        printNumber(i);
        sem_post(&obj->zeroSem);                // back to zero
    }
}

void odd(ZeroEvenOdd* obj) {
    for (int i = 1; i <= obj->n; i += 2) {      // 1, 3, ... up to n
        sem_wait(&obj->oddSem);
        printNumber(i);
        sem_post(&obj->zeroSem);                // back to zero
    }
}

void zeroEvenOddFree(ZeroEvenOdd* obj) {
    sem_destroy(&obj->zeroSem);
    sem_destroy(&obj->evenSem);
    sem_destroy(&obj->oddSem);
    free(obj);
}

// ---------------- test driver (plays the role of LeetCode) ----------------

void printNumber(int x) { printf("%d", x); fflush(stdout); }

void* runZero(void* arg) { zero((ZeroEvenOdd*)arg); return NULL; }
void* runEven(void* arg) { even((ZeroEvenOdd*)arg); return NULL; }
void* runOdd(void* arg)  { odd((ZeroEvenOdd*)arg);  return NULL; }

int main() {
    int tests[] = { 1, 2, 5, 10 };
    for (int k = 0; k < 4; k++) {
        int n = tests[k];
        ZeroEvenOdd* obj = zeroEvenOddCreate(n);
        pthread_t tz, te, to;

        // start them in a "bad" order on purpose
        pthread_create(&te, NULL, runEven, obj);
        pthread_create(&to, NULL, runOdd, obj);
        pthread_create(&tz, NULL, runZero, obj);

        pthread_join(tz, NULL);
        pthread_join(te, NULL);
        pthread_join(to, NULL);
        printf("   (n = %d)\n", n);             // n=5 -> 0102030405

        zeroEvenOddFree(obj);
    }
    return 0;
}