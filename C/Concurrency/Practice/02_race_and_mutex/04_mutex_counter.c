// Lecture 15 - Part 4: fixing the race with a MUTEX.
// Only one thread at a time can be between lock() and unlock() - the "critical region".
// Now the result is always exactly 4,000,000.
// Compile: gcc -pthread 04_mutex_counter.c -o mutex && ./mutex
#include <pthread.h>
#include <stdio.h>

#define NUM_THREADS 4
#define ITERATIONS 1000000

typedef struct {
    long counter;
    pthread_mutex_t lock;   // protects counter
} Shared;

void* Increment(void* arg) {
    Shared* s = (Shared*)arg;
    for (int i = 0; i < ITERATIONS; i++) {
        pthread_mutex_lock(&s->lock);     // enter critical region (sleep if someone else is inside)
        s->counter++;
        pthread_mutex_unlock(&s->lock);   // leave critical region (wake up a waiting thread)
    }
    return NULL;
}

int main() {
    Shared s = { .counter = 0 };
    pthread_mutex_init(&s.lock, NULL);    // init BEFORE creating threads

    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++)
        pthread_create(&threads[i], NULL, Increment, &s);
    for (int i = 0; i < NUM_THREADS; i++)
        pthread_join(threads[i], NULL);

    pthread_mutex_destroy(&s.lock);       // destroy AFTER all threads are joined
    printf("expected %d, got %ld\n", NUM_THREADS * ITERATIONS, s.counter);
    return 0;
}
