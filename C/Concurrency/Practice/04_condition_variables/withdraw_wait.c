/*******************************************************************************
*
* Program: Condition Variable Example (no global variables)
*
* Description: A withdraw of 400 can only happen once the balance is at least
* 400.  Two deposits (300 and 200) arrive later.  The withdraw thread must
* WAIT until there is enough money - without busy waiting.
*
* A mutex alone can't do this: it only stops two threads being in the critical
* section at once.  A CONDITION VARIABLE lets a thread sleep until another
* thread says "something changed".
*
* Everything shared lives in the Bank struct: the balance, the mutex that
* protects it, and the condition variable used to wait for it to change.
*
* Compile: gcc -pthread withdraw_wait.c -o withdraw && ./withdraw
*
*******************************************************************************/
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

typedef struct {
  int balance;
  pthread_mutex_t mutex;            // protects balance
  pthread_cond_t balance_changed;   // "the balance has changed, check again"
} Bank;

typedef struct {
  Bank *bank;
  int amount;
} Args;

void* deposit(void *arg);
void* withdraw(void *arg);

int main()
{
  Bank bank = { .balance = 0 };
  pthread_mutex_init(&bank.mutex, NULL);
  pthread_cond_init(&bank.balance_changed, NULL);

  Args withdraw_args = { .bank = &bank, .amount = 400 };
  Args deposit_args1 = { .bank = &bank, .amount = 300 };
  Args deposit_args2 = { .bank = &bank, .amount = 200 };

  pthread_t withdraw_thread, deposit_thread1, deposit_thread2;

  // start the withdraw FIRST - it has to wait, the balance is 0
  pthread_create(&withdraw_thread, NULL, withdraw, &withdraw_args);
  usleep(300000);
  pthread_create(&deposit_thread1, NULL, deposit, &deposit_args1);
  usleep(300000);
  pthread_create(&deposit_thread2, NULL, deposit, &deposit_args2);

  pthread_join(withdraw_thread, NULL);
  pthread_join(deposit_thread1, NULL);
  pthread_join(deposit_thread2, NULL);

  pthread_cond_destroy(&bank.balance_changed);
  pthread_mutex_destroy(&bank.mutex);

  printf("After: %d (expected 100)\n", bank.balance);
  return 0;
}

void* deposit(void *arg)
{
  Args *args = (Args *) arg;
  Bank *bank = args->bank;

  pthread_mutex_lock(&bank->mutex);
  bank->balance += args->amount;
  printf("Deposited %d, balance is now %d\n", args->amount, bank->balance);

  // wake up EVERYONE waiting for the balance to change.  Each woken thread
  // re-checks its own condition in its while loop.
  pthread_cond_broadcast(&bank->balance_changed);
  pthread_mutex_unlock(&bank->mutex);
  return NULL;
}

void* withdraw(void *arg)
{
  Args *args = (Args *) arg;
  Bank *bank = args->bank;

  pthread_mutex_lock(&bank->mutex);

  // pthread_cond_wait does 3 things:
  //   1) UNLOCKS the mutex (so deposits can get in and change the balance)
  //   2) SLEEPS until someone calls signal/broadcast on balance_changed
  //   3) LOCKS the mutex again before returning
  //
  // WHILE, not IF: after waking up the condition may still be false
  // (after the first deposit the balance is only 300), and threads can also
  // wake up for no reason ("spurious wakeup").
  while (bank->balance < args->amount)
  {
    printf("Withdraw of %d waiting... (balance is %d)\n", args->amount, bank->balance);
    pthread_cond_wait(&bank->balance_changed, &bank->mutex);
  }

  bank->balance -= args->amount;
  printf("Withdrew %d, balance is now %d\n", args->amount, bank->balance);

  pthread_mutex_unlock(&bank->mutex);
  return NULL;
}

//  Withdraw thread            Deposit #1             Deposit #2       Balance
//  lock
//  0 < 400 -> wait (unlocks, sleeps)                                      0
//                             lock, +300                                300
//                             broadcast -> wakes withdraw, unlock
//  (wakes, locks) 300 < 400 -> wait again                               300
//                                                    lock, +200         500
//                                                    broadcast, unlock
//  (wakes, locks) 500 >= 400 -> leave while
//  -400                                                                 100
//  unlock
