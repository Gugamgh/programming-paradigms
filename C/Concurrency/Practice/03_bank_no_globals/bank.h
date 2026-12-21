// A simple Bank account library - NO global variables.
// The account is a struct, and every function gets a pointer to it.

#ifndef BANK_H
#define BANK_H

#include <pthread.h>

typedef struct {
  int balance;              // the shared state
  pthread_mutex_t mutex;    // protects balance (only used in the mutex version)
} Bank;

void bank_init(Bank *bank);
void bank_destroy(Bank *bank);
int read_balance(Bank *bank);
void write_balance(Bank *bank, int new_balance);

#endif
