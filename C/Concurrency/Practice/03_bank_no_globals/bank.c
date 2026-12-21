// A simple Bank account library that allows us to read and write a bank
// account balance.  Instead of a global "int balance", the balance lives in a
// Bank struct that the caller creates and passes around by pointer.
//
// usleep() simulates network delay (like an ATM talking to the bank server),
// which makes the race condition happen every time.
#include <unistd.h>
#include "bank.h"

// set the balance to 0 and initialize the mutex
void bank_init(Bank *bank)
{
  bank->balance = 0;
  pthread_mutex_init(&bank->mutex, NULL);
}

// destroy the mutex (call after all threads are joined)
void bank_destroy(Bank *bank)
{
  pthread_mutex_destroy(&bank->mutex);
}

// returns the balance (after a simulated 1/4 second delay)
int read_balance(Bank *bank)
{
  usleep(250000);
  return bank->balance;
}

// writes the new balance (after a simulated 1/4 second delay)
void write_balance(Bank *bank, int new_balance)
{
  usleep(250000);
  bank->balance = new_balance;
}
