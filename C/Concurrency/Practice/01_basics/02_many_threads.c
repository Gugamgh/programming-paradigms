// Lecture 15 - Part 2: many threads, each with its own argument.
// Run it several times: the order of the lines changes - the OS decides who runs when.
// Compile: gcc -pthread 02_many_threads.c -o many && ./many
#include <pthread.h>
#include <stdio.h>

#define NUM_THREADS 5

// pthread_create gives the thread only ONE void* - put several values in a struct.
typedef struct {
    int id;
    const char* name;
} ThreadArgs;

void* SayHello(void* arg) {
    ThreadArgs* a = (ThreadArgs*)arg;         // void* -> the real type
    printf("Thread %d (%s) says hello\n", a->id, a->name);
    return NULL;
}

int main() {
    const char* names[NUM_THREADS] = { "Ana", "Beka", "Gio", "Dato", "Eka" };
    pthread_t threads[NUM_THREADS];
    ThreadArgs args[NUM_THREADS];             // one struct PER thread - never share &i!

    for (int i = 0; i < NUM_THREADS; i++) {
        args[i].id = i;
        args[i].name = names[i];
        pthread_create(&threads[i], NULL, SayHello, &args[i]);
    }
    for (int i = 0; i < NUM_THREADS; i++)
        pthread_join(threads[i], NULL);

    printf("main: all threads finished\n");
    return 0;
}
