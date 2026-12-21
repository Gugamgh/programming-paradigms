/*******************************************************************************
*
* Program: Mutex Example (no global variables)
*
* Description: Same program as the Portfolio Courses mutex example, rewritten
* without global variables.  The mutex lives INSIDE the Bank struct, next to
* the balance it protects, so every thread that has a pointer to the bank also
* has the mutex.
*
* Compile: gcc -pthread mutex.c bank.c -o mutex && ./mutex
*
*******************************************************************************/
#include <stdio.h>
#include <pthread.h>
#include "bank.h"

typedef struct {
  Bank *bank;
  int amount;
} DepositArgs;

void* deposit(void *arg);

int main()
{
  Bank bank;
  bank_init(&bank);              // also initializes bank.mutex

  printf("Before: %d\n", read_balance(&bank));

  pthread_t thread1;
  pthread_t thread2;

  DepositArgs args1 = { .bank = &bank, .amount = 300 };
  DepositArgs args2 = { .bank = &bank, .amount = 200 };

  pthread_create(&thread1, NULL, deposit, (void*) &args1);
  pthread_create(&thread2, NULL, deposit, (void*) &args2);

  pthread_join(thread1, NULL);
  pthread_join(thread2, NULL);

  printf("After: %d\n", read_balance(&bank));

  bank_destroy(&bank);           // destroys bank.mutex - after the joins!
  return 0;
}

void* deposit(void *arg)
{
  DepositArgs *args = (DepositArgs *) arg;
  Bank *bank = args->bank;

  // The first thread to reach this line acquires the lock.  The second thread
  // waits here until the first one unlocks.  Everything between lock and
  // unlock is the CRITICAL SECTION: only one thread at a time can be in it.
  pthread_mutex_lock(&bank->mutex);

  // read - modify - write: ALL THREE must be inside the lock.  If the read
  // were outside, both threads could still read 0 before either one writes.
  int account_balance = read_balance(bank);
  account_balance += args->amount;
  write_balance(bank, account_balance);

  pthread_mutex_unlock(&bank->mutex);

  return NULL;
}

//  Thread #1             Thread #2              Bank Balance
//
//  lock (acquired)
//  Read Balance  <----------------------------------- 0
//                        lock (waits...)
//  Deposit +300
//  Write Balance  ----------------------------------> 300
//  unlock
//                        lock (acquired)
//                        Read Balance  <------------- 300
//                        Deposit +200
//                        Write Balance  ------------> 500
//                        unlock
