/*******************************************************************************
* Exercise 4: Print in Order with MUTEX + CONDITION VARIABLE  (LeetCode 1114)
*
* Same as exercise 3, but use pthread_mutex_t + pthread_cond_t (no semaphores).
* Remember: wait inside a WHILE, and think about signal vs broadcast.
*
* Compile: gcc -pthread ex4_print_in_order_cond.c -o ex4 && ./ex4
*******************************************************************************/
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// ---- the "print" functions (like LeetCode's printFirst/printSecond/printThird)
pthread_mutex_t out_lock;
int out[3];
int out_len = 0;
void record(int x) { pthread_mutex_lock(&out_lock); out[out_len++] = x; pthread_mutex_unlock(&out_lock); }
void printFirst()  { record(1); }
void printSecond() { record(2); }
void printThird()  { record(3); }

// ============================== YOUR CODE ====================================
typedef struct {
  // TODO: a counter saying whose turn it is, a mutex, a condition variable
  int unused;
} Foo;

Foo* fooCreate()
{
  Foo *obj = malloc(sizeof(Foo));
  // TODO
  return obj;
}

void first(Foo *obj)  { /* TODO */ printFirst();  /* TODO */ }
void second(Foo *obj) { /* TODO */ printSecond(); /* TODO */ }
void third(Foo *obj)  { /* TODO */ printThird();  /* TODO */ }

void fooFree(Foo *obj)
{
  // TODO
  free(obj);
}

// ======================= DO NOT CHANGE BELOW THIS LINE =======================
// The test starts the 3 threads in a RANDOM order, 200 times, and checks that
// the output is always "first second third".

typedef struct { Foo *foo; int which; } Job;

void* run_job(void *arg)
{
  Job *j = (Job *) arg;
  usleep(rand() % 500);
  if (j->which == 1) first(j->foo);
  if (j->which == 2) second(j->foo);
  if (j->which == 3) third(j->foo);
  return NULL;
}

int main()
{
  srand(time(NULL));
  pthread_mutex_init(&out_lock, NULL);
  bool ok = true;
  for (int run = 0; run < 200 && ok; run++)
  {
    out_len = 0;
    Foo *foo = fooCreate();
    int order[3] = {1, 2, 3};
    for (int i = 2; i > 0; i--) { int k = rand() % (i + 1); int t = order[i]; order[i] = order[k]; order[k] = t; }
    pthread_t t[3];
    Job jobs[3];
    for (int i = 0; i < 3; i++)
    {
      jobs[i] = (Job){ .foo = foo, .which = order[i] };
      pthread_create(&t[i], NULL, run_job, &jobs[i]);
    }
    for (int i = 0; i < 3; i++) pthread_join(t[i], NULL);
    fooFree(foo);
    if (out_len != 3 || out[0] != 1 || out[1] != 2 || out[2] != 3)
    {
      printf("run %d: started in order %d %d %d, printed:", run, order[0], order[1], order[2]);
      for (int i = 0; i < out_len; i++) printf(" %d", out[i]);
      printf("\n");
      ok = false;
    }
  }
  pthread_mutex_destroy(&out_lock);
  printf(ok ? "PASS\n" : "FAIL\n");
  return 0;
}
