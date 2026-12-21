/*******************************************************************************
* Exercise 1: Ticket agents from scratch (mutex)
*
* 10 agents (threads) sell 150 tickets.  Write the struct fields and the
* SellTickets function so that EXACTLY 150 tickets are sold, 0 are left, and
* the program never hangs.  No global variables.
*
* Try it WITHOUT looking at 02_race_and_mutex/06_tickets_fixed.c.
*
* Compile: gcc -pthread ex1_tickets.c -o ex1 && ./ex1
* The test runs the whole simulation 20 times and prints PASS or FAIL.
*******************************************************************************/
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>

#define NUM_AGENTS 10
#define NUM_TICKETS 150

typedef struct {
  int tickets;      // tickets left
  int sold;         // tickets sold
  // TODO: add what you need to protect tickets and sold
} Shared;

typedef struct {
  int id;
  Shared *shared;
} AgentArgs;

void shared_init(Shared *s)
{
  s->tickets = NUM_TICKETS;
  s->sold = 0;
  // TODO: initialize your synchronization variable(s)
}

void shared_destroy(Shared *s)
{
  // TODO: destroy your synchronization variable(s)
}

void* SellTickets(void *arg)
{
  AgentArgs *a = (AgentArgs *) arg;
  Shared *s = a->shared;
  // TODO: keep selling while there are tickets left.
  //       for every sale: tickets--, sold++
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
