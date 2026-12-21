// Lecture 15 - Part 3: a RACE CONDITION.
// 4 threads each add 1 to a shared counter 1,000,000 times. Expected: 4,000,000.
// Run it several times - you will usually get LESS, and a different number each time.
// Why: counter++ is 3 instructions (load, add, store). Two threads can both load
// the same old value, both add 1, both store -> one increment is lost.
// Compile: gcc -pthread 03_race_counter.c -o race && ./race
#include <pthread.h>
#include <stdio.h>

#define NUM_THREADS 4
#define ITERATIONS 1000000

typedef struct {
    long counter;           // SHARED by all threads (they all get a pointer to the same struct)
} Shared;

void* Increment(void* arg) {
    Shared* s = (Shared*)arg;
    for (int i = 0; i < ITERATIONS; i++)
        s->counter++;       // NOT atomic -> race condition
    return NULL;
}

int main() {
    Shared s = { .counter = 0 };
    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++)
        pthread_create(&threads[i], NULL, Increment, &s);
    for (int i = 0; i < NUM_THREADS; i++)
        pthread_join(threads[i], NULL);

    printf("expected %d, got %ld\n", NUM_THREADS * ITERATIONS, s.counter);
    return 0;
}
