// Lecture 15 - Part 7: what happens if you FORGET to unlock before break.
// The first agent that sees tickets == 0 leaves the loop while still HOLDING the lock.
// Every other agent then sleeps forever in pthread_mutex_lock -> the program hangs.
// This is a DEADLOCK. Press Ctrl+C to stop it.
// Compile: gcc -pthread 07_tickets_deadlock.c -o deadlock && ./deadlock
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>

#define NUM_AGENTS 10
#define NUM_TICKETS 150

typedef struct {
    int tickets;
    pthread_mutex_t lock;
} Shared;

typedef struct {
    int id;
    Shared* shared;
} AgentArgs;

void* SellTickets(void* arg) {
    AgentArgs* a = (AgentArgs*)arg;
    Shared* s = a->shared;
    while (true) {
        pthread_mutex_lock(&s->lock);
        if (s->tickets == 0) {
            // BUG: missing pthread_mutex_unlock(&s->lock);
            printf("agent %d leaves while still holding the lock!\n", a->id);
            break;
        }
        s->tickets--;
        pthread_mutex_unlock(&s->lock);
    }
    return NULL;
}

int main() {
    Shared s = { .tickets = NUM_TICKETS };
    pthread_mutex_init(&s.lock, NULL);

    pthread_t threads[NUM_AGENTS];
    AgentArgs args[NUM_AGENTS];
    for (int i = 0; i < NUM_AGENTS; i++) {
        args[i] = (AgentArgs){ .id = i, .shared = &s };
        pthread_create(&threads[i], NULL, SellTickets, &args[i]);
    }
    printf("main: waiting for agents... (if nothing happens, it's a deadlock - Ctrl+C)\n");
    for (int i = 0; i < NUM_AGENTS; i++)
        pthread_join(threads[i], NULL);

    printf("this line is never printed\n");
    return 0;
}
