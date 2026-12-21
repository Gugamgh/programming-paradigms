#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

typedef struct {
    int n;
    sem_t first;     // foo's turn (starts at 1 -> foo goes first)
    sem_t second;    // bar's turn (starts at 0 -> bar waits)
} FooBar;

// Function declarations. Do not change or remove this line
void printFoo();
void printBar();

FooBar* fooBarCreate(int n) {
    FooBar* obj = (FooBar*) malloc(sizeof(FooBar));
    obj->n = n;
    sem_init(&obj->first, 0, 1);
    sem_init(&obj->second, 0, 0);
    return obj;
}

void foo(FooBar* obj) {
    for (int i = 0; i < obj->n; i++) {
        sem_wait(&obj->first);       // wait for my turn
        printFoo();
        sem_post(&obj->second);      // give the turn to bar
    }
}

void bar(FooBar* obj) {
    for (int i = 0; i < obj->n; i++) {
        sem_wait(&obj->second);      // wait for my turn
        printBar();
        sem_post(&obj->first);       // give the turn to foo
    }
}

void fooBarFree(FooBar* obj) {
    sem_destroy(&obj->first);
    sem_destroy(&obj->second);
    free(obj);
}

// ---------------- test driver (plays the role of LeetCode) ----------------

void printFoo() { printf("foo"); fflush(stdout); }
void printBar() { printf("bar"); fflush(stdout); }

void* runFoo(void* arg) { foo((FooBar*)arg); return NULL; }
void* runBar(void* arg) { bar((FooBar*)arg); return NULL; }

int main() {
    int n = 5;
    FooBar* fb = fooBarCreate(n);
    pthread_t a, b;

    pthread_create(&b, NULL, runBar, fb);    // bar starts first on purpose
    pthread_create(&a, NULL, runFoo, fb);

    pthread_join(a, NULL);
    pthread_join(b, NULL);
    printf("\n");                            // expected: foobarfoobarfoobarfoobarfoobar

    fooBarFree(fb);
    return 0;
}