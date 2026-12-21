#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

typedef struct {
    sem_t first;     // 0: second() must wait until first() is done
    sem_t second;    // 0: third() must wait until second() is done
} Foo;

void printFirst()  { printf("first");  fflush(stdout); }
void printSecond() { printf("second"); fflush(stdout); }
void printThird()  { printf("third");  fflush(stdout); }

Foo* fooCreate() {
    Foo* obj = malloc(sizeof(Foo));
    sem_init(&obj->first, 0, 0);
    sem_init(&obj->second, 0, 0);
    return obj;
}

void first(Foo* obj) {
    printFirst();
    sem_post(&obj->first);        // "second, your turn"
}

void second(Foo* obj) {
    sem_wait(&obj->first);        // wait for first
    printSecond();
    sem_post(&obj->second);       // "third, your turn"
}

void third(Foo* obj) {
    sem_wait(&obj->second);       // wait for second
    printThird();
}

void fooFree(Foo* obj) {
    sem_destroy(&obj->first);
    sem_destroy(&obj->second);
    free(obj);
}

// ---------------- test driver (plays the role of LeetCode) ----------------

// pthread_create needs void* f(void*), so wrap each function
void* runFirst(void* arg)  { first((Foo*)arg);  return NULL; }
void* runSecond(void* arg) { second((Foo*)arg); return NULL; }
void* runThird(void* arg)  { third((Foo*)arg);  return NULL; }

int main() {
    Foo* foo = fooCreate();
    pthread_t t1, t2, t3;

    // start the threads in the WRONG order on purpose
    pthread_create(&t3, NULL, runThird, foo);
    pthread_create(&t2, NULL, runSecond, foo);
    usleep(100000);                         // make sure third and second are waiting
    pthread_create(&t1, NULL, runFirst, foo);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    printf("\n");

    fooFree(foo);
    return 0;
}