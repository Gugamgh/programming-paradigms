// Lecture 15 - Part 5: the ticket agents example, BUGGY version (no synchronization).
// 10 agents sell 150 tickets. Problems:
//   1) tickets-- is a race (like the counter).
//   2) the CHECK (tickets > 0) and the CHANGE (tickets--) are separate: two agents can
//      both see tickets == 1, both sell, and tickets goes negative / tickets get sold twice.
// usleep() between check and sell makes thread switches happen there (like ThreadSleep in
// the lecture), so the bug shows up almost every run.
// Compile: gcc -pthread 05_tickets_buggy.c -o buggy && ./buggy
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

#define NUM_AGENTS 10
#define NUM_TICKETS 150

typedef struct {
    int tickets;
    int sold;               // how many sales actually happened
} Shared;

typedef struct {
    int id;
    Shared* shared;
} AgentArgs;

void* SellTickets(void* arg) {
    AgentArgs* a = (AgentArgs*)arg;
    Shared* s = a->shared;
    while (s->tickets > 0) {        // CHECK ...
        usleep(100);                // ... a thread switch can happen right here ...
        s->tickets--;               // ... CHANGE - too late, someone else may have sold it
        s->sold++;
    }
    return NULL;
}

int main() {
    Shared s = { .tickets = NUM_TICKETS, .sold = 0 };
    pthread_t threads[NUM_AGENTS];
    AgentArgs args[NUM_AGENTS];

    for (int i = 0; i < NUM_AGENTS; i++) {
        args[i] = (AgentArgs){ .id = i, .shared = &s };
        pthread_create(&threads[i], NULL, SellTickets, &args[i]);
    }
    for (int i = 0; i < NUM_AGENTS; i++)
        pthread_join(threads[i], NULL);

    printf("tickets left: %d (should be 0)\n", s.tickets);
    printf("tickets sold: %d (should be %d)\n", s.sold, NUM_TICKETS);
    return 0;
}
