// Lecture 15 - Part 6: the ticket agents example, CORRECT version.
// Rules shown here:
//   - the CHECK and the CHANGE are inside the SAME lock
//   - EVERY way out (here: break) unlocks first
//   - slow work (printf, usleep) is done OUTSIDE the lock
//   - no global variables: everything is in a struct passed by pointer
// Compile: gcc -pthread 06_tickets_fixed.c -o fixed && ./fixed
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>

#define NUM_AGENTS 10
#define NUM_TICKETS 150

typedef struct {
    int tickets;
    int sold;
    pthread_mutex_t lock;   // protects tickets and sold
} Shared;

typedef struct {
    int id;
    Shared* shared;
} AgentArgs;

void* SellTickets(void* arg) {
    AgentArgs* a = (AgentArgs*)arg;
    Shared* s = a->shared;
    int my_sales = 0;

    while (true) {
        pthread_mutex_lock(&s->lock);
        if (s->tickets == 0) {                  // CHECK ...
            pthread_mutex_unlock(&s->lock);     // !!! unlock before leaving the loop
            break;
        }
        s->tickets--;                           // ... and CHANGE, under the same lock
        s->sold++;
        int left = s->tickets;                  // copy what we want to print
        pthread_mutex_unlock(&s->lock);

        my_sales++;                             // local variable - no lock needed
        printf("agent %d sold a ticket (%d left)\n", a->id, left);
        usleep(100);                            // "talking to the customer" - outside the lock
    }
    printf("agent %d done, sold %d\n", a->id, my_sales);
    return NULL;
}

int main() {
    Shared s = { .tickets = NUM_TICKETS, .sold = 0 };
    pthread_mutex_init(&s.lock, NULL);

    pthread_t threads[NUM_AGENTS];
    AgentArgs args[NUM_AGENTS];
    for (int i = 0; i < NUM_AGENTS; i++) {
        args[i] = (AgentArgs){ .id = i, .shared = &s };
        pthread_create(&threads[i], NULL, SellTickets, &args[i]);
    }
    for (int i = 0; i < NUM_AGENTS; i++)
        pthread_join(threads[i], NULL);

    pthread_mutex_destroy(&s.lock);
    printf("tickets left: %d, sold: %d\n", s.tickets, s.sold);
    return 0;
}
