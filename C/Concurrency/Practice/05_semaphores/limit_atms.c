/*******************************************************************************
*
* Program: Semaphore as a LIMIT - starts at N (no global variables)
*
* Description: 6 customers, only 2 ATMs.  At most 2 customers may use an ATM
* at the same time; the rest wait in line.
*
*   sem_wait(&s) -> if s > 0: s--, continue.  if s == 0: sleep until s > 0
*   sem_post(&s) -> s++, wake up one sleeping thread
* Starting the semaphore at 2 means "2 free ATMs".
*
* The mutex is still needed for the balance (read-modify-write), and a second
* small counter proves the limit is never broken.
*
* Compile: gcc -pthread limit_atms.c -o limit && ./limit
*
*******************************************************************************/
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_CUSTOMERS 6
#define NUM_ATMS 2

typedef struct {
  int balance;
  pthread_mutex_t mutex;     // protects balance and at_atms
  sem_t free_atms;           // how many ATMs are free
  int at_atms;               // how many customers are at an ATM right now
  int max_at_atms;           // the biggest value at_atms ever reached
} Branch;

typedef struct {
  int id;
  int amount;
  Branch *branch;
} Customer;

void* use_atm(void *arg);

int main()
{
  Branch branch = { .balance = 0, .at_atms = 0, .max_at_atms = 0 };
  pthread_mutex_init(&branch.mutex, NULL);
  sem_init(&branch.free_atms, 0, NUM_ATMS);

  pthread_t threads[NUM_CUSTOMERS];
  Customer customers[NUM_CUSTOMERS];

  for (int i = 0; i < NUM_CUSTOMERS; i++)
  {
    customers[i] = (Customer){ .id = i, .amount = 100, .branch = &branch };
    pthread_create(&threads[i], NULL, use_atm, &customers[i]);
  }
  for (int i = 0; i < NUM_CUSTOMERS; i++)
    pthread_join(threads[i], NULL);

  sem_destroy(&branch.free_atms);
  pthread_mutex_destroy(&branch.mutex);

  printf("After: %d (expected 600)\n", branch.balance);
  printf("Max customers at ATMs at once: %d (must be <= %d)\n",
         branch.max_at_atms, NUM_ATMS);
  return 0;
}

void* use_atm(void *arg)
{
  Customer *c = (Customer *) arg;
  Branch *b = c->branch;

  printf("Customer %d is in line\n", c->id);

  sem_wait(&b->free_atms);              // take an ATM (sleep if both are busy)

  pthread_mutex_lock(&b->mutex);
  b->at_atms++;
  if (b->at_atms > b->max_at_atms) b->max_at_atms = b->at_atms;
  b->balance += c->amount;              // the deposit
  printf("Customer %d at an ATM (at ATMs: %d)\n", c->id, b->at_atms);
  pthread_mutex_unlock(&b->mutex);

  usleep(200000);                       // using the ATM - outside the mutex!

  pthread_mutex_lock(&b->mutex);
  b->at_atms--;
  printf("Customer %d leaves\n", c->id);
  pthread_mutex_unlock(&b->mutex);

  sem_post(&b->free_atms);              // give the ATM back, wakes one in line
  return NULL;
}

//  free_atms [2]
//  C0: wait -> [1], at ATM        C1: wait -> [0], at ATM
//  C2: wait -> [0] -> SLEEPS      C3: wait -> [0] -> SLEEPS ...
//  C0: post -> wakes C2           C1: post -> wakes C3 ...
//  never more than 2 at the ATMs
