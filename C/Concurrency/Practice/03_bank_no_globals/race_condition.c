/*******************************************************************************
*
* Program: Race Condition Example (no global variables)
*
* Description: Same program as the Portfolio Courses race condition example,
* rewritten without global variables.  The Bank struct is created in main()
* and each thread gets a pointer to it inside a DepositArgs struct.
*
* Two threads deposit 300 and 200.  The correct result is 500, but because
* the read-modify-write of the balance is not protected, both threads read 0
* and the last one to write wins: the result is 300 or 200.
*
* Compile: gcc -pthread race_condition.c bank.c -o race && ./race
*
*******************************************************************************/
#include <stdio.h>
#include <pthread.h>
#include "bank.h"

// pthread_create only passes ONE void* to the thread function, so everything
// the thread needs (which bank, how much) goes into one struct
typedef struct {
  Bank *bank;
  int amount;
} DepositArgs;

void* deposit(void *arg);

int main()
{
  // the bank lives on main's stack - it exists until main returns, and main
  // joins both threads before that, so the pointer stays valid
  Bank bank;
  bank_init(&bank);

  printf("Before: %d\n", read_balance(&bank));

  pthread_t thread1;
  pthread_t thread2;

  // one args struct PER thread
  DepositArgs args1 = { .bank = &bank, .amount = 300 };
  DepositArgs args2 = { .bank = &bank, .amount = 200 };

  pthread_create(&thread1, NULL, deposit, (void*) &args1);
  pthread_create(&thread2, NULL, deposit, (void*) &args2);

  pthread_join(thread1, NULL);
  pthread_join(thread2, NULL);

  printf("After: %d\n", read_balance(&bank));

  bank_destroy(&bank);
  return 0;
}

void* deposit(void *arg)
{
  DepositArgs *args = (DepositArgs *) arg;

  // retrieve the bank balance
  int account_balance = read_balance(args->bank);

  // make the update locally
  account_balance += args->amount;

  // write the new bank balance
  write_balance(args->bank, account_balance);

  return NULL;
}

//  Thread #1             Thread #2              Bank Balance
//
//  Read Balance  <----------------------------------- 0
//  balance = 0
//                        Read Balance  <------------- 0
//                        balance = 0
//  Deposit +300
//  balance = 300
//                        Deposit +200
//                        balance  = 200
//  Write Balance  ----------------------------------> 300
//                        Write Balance  ------------> 200
