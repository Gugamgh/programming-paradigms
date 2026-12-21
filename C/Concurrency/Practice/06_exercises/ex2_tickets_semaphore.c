/*******************************************************************************
* Exercise 2: Ticket agents with a SEMAPHORE as the lock (no mutex allowed)
*
* Same task as exercise 1, but protect the shared data with a sem_t instead of
* a pthread_mutex_t.  Hint: what start value makes a semaphore act like a lock?
*
* Compile: gcc -pthread ex2_tickets_semaphore.c -o ex2 && ./ex2
*******************************************************************************/
#include <pthread.h>
#include <semaphore.h>
#include <stdbool.h>
#include <stdio.h>

#define NUM_AGENTS 10
#define NUM_TICKETS 150

typedef struct {
  int tickets;
  int sold;
  // TODO: a semaphore (NOT a mutex)
} Shared;

typedef struct {
  int id;
  Shared *shared;
} AgentArgs;

void shared_init(Shared *s)
{
  s->tickets = NUM_TICKETS;
  s->sold = 0;
  // TODO: sem_init(..., 0, ???)
}

void shared_destroy(Shared *s)
{
  // TODO
}

void* SellTickets(void *arg)
{
  AgentArgs *a = (AgentArgs *) arg;
  Shared *s = a->shared;
  // TODO: same as exercise 1, but with sem_wait / sem_post
  (void) s;
  return NULL;
}

// ======================= DO NOT CHANGE BELOW THIS LINE =======================
int main()
{
  bool ok = true;
  for (int run = 0; run < 20 && ok; run++)
  {
    Shared s;
    shared_init(&s);
    pthread_t t[NUM_AGENTS];
    AgentArgs args[NUM_AGENTS];
    for (int i = 0; i < NUM_AGENTS; i++)
    {
      args[i] = (AgentArgs){ .id = i, .shared = &s };
      pthread_create(&t[i], NULL, SellTickets, &args[i]);
    }
    for (int i = 0; i < NUM_AGENTS; i++) pthread_join(t[i], NULL);
    shared_destroy(&s);
    if (s.tickets != 0 || s.sold != NUM_TICKETS)
    {
      printf("run %d: tickets left = %d, sold = %d\n", run, s.tickets, s.sold);
      ok = false;
    }
  }
  printf(ok ? "PASS\n" : "FAIL\n");
  return 0;
}
