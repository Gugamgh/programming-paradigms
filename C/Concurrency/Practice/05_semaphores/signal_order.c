/*******************************************************************************
*
* Program: Semaphore as a SIGNAL - starts at 0 (no global variables)
*
* Description: Three steps on a new bank account, each in its own thread.
* The threads may START in any order, but the steps must happen in order:
*     1) open the account
*     2) deposit the first salary   (only after the account is open)
*     3) print the statement        (only after the deposit)
* This is LeetCode 1114 "Print in Order".
*
* A semaphore at 0 means "not allowed yet".  sem_wait on it sleeps until
* ANOTHER thread calls sem_post ("go ahead").  A mutex can't do this, because
* only the thread that locked a mutex may unlock it.
*
* Compile: gcc -pthread signal_order.c -o signal && ./signal
*
*******************************************************************************/
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

typedef struct {
  int balance;
  sem_t account_opened;     // 0 -> the deposit must wait
  sem_t salary_deposited;   // 0 -> the statement must wait
} Account;

void* open_account(void *arg);
void* deposit_salary(void *arg);
void* print_statement(void *arg);

int main()
{
  Account acc = { .balance = 0 };
  sem_init(&acc.account_opened, 0, 0);     // middle 0 = shared between threads
  sem_init(&acc.salary_deposited, 0, 0);   // last 0   = start value

  pthread_t t1, t2, t3;

  // start them in the WRONG order on purpose
  pthread_create(&t3, NULL, print_statement, &acc);
  pthread_create(&t2, NULL, deposit_salary, &acc);
  usleep(200000);
  pthread_create(&t1, NULL, open_account, &acc);

  pthread_join(t1, NULL);
  pthread_join(t2, NULL);
  pthread_join(t3, NULL);

  sem_destroy(&acc.account_opened);
  sem_destroy(&acc.salary_deposited);
  return 0;
}

void* open_account(void *arg)
{
  Account *acc = (Account *) arg;
  printf("1) Account opened\n");
  sem_post(&acc->account_opened);       // "deposit, you can go now"
  return NULL;
}

void* deposit_salary(void *arg)
{
  Account *acc = (Account *) arg;
  printf("   (deposit thread started, waiting for the account...)\n");
  sem_wait(&acc->account_opened);       // sleeps until open_account posts
  acc->balance += 1500;
  printf("2) Salary of 1500 deposited\n");
  sem_post(&acc->salary_deposited);     // "statement, you can go now"
  return NULL;
}

void* print_statement(void *arg)
{
  Account *acc = (Account *) arg;
  printf("   (statement thread started, waiting for the deposit...)\n");
  sem_wait(&acc->salary_deposited);     // sleeps until deposit_salary posts
  printf("3) Statement: balance is %d\n", acc->balance);
  return NULL;
}

//  statement thread        deposit thread          open thread
//  sem_wait(deposited)[0]
//  -> SLEEPS
//                          sem_wait(opened)[0]
//                          -> SLEEPS
//                                                  prints 1)
//                                                  sem_post(opened) -> wakes deposit
//                          prints 2)
//                          sem_post(deposited) -> wakes statement
//  prints 3)
