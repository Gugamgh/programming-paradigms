#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

typedef struct {
    int stage;                  // 0 = nobody printed, 1 = first done, 2 = second done
    pthread_mutex_t mutex;      // protects stage
    pthread_cond_t cond;        // "stage changed, check again"
} Foo;

void printFirst()  { printf("first");  fflush(stdout); }
void printSecond() { printf("second"); fflush(stdout); }
void printThird()  { printf("third");  fflush(stdout); }

Foo* fooCreate() {
    Foo* obj = malloc(sizeof(Foo));
    obj->stage = 0;
    pthread_mutex_init(&obj->mutex, NULL);
    pthread_cond_init(&obj->cond, NULL);
    return obj;
}

void first(Foo* obj) {
    pthread_mutex_lock(&obj->mutex);
    printFirst();
    obj->stage = 1;
    pthread_cond_broadcast(&obj->cond);     // "second, your turn"
    pthread_mutex_unlock(&obj->mutex);
}

void second(Foo* obj) {
    pthread_mutex_lock(&obj->mutex);
    while (obj->stage != 1)
        pthread_cond_wait(&obj->cond, &obj->mutex);
    printSecond();
    obj->stage = 2;
    pthread_cond_broadcast(&obj->cond);     // "third, your turn"
    pthread_mutex_unlock(&obj->mutex);
}

void third(Foo* obj) {
    pthread_mutex_lock(&obj->mutex);
    while (obj->stage != 2)
        pthread_cond_wait(&obj->cond, &obj->mutex);
    printThird();
    pthread_mutex_unlock(&obj->mutex);
}

void fooFree(Foo* obj) {
    pthread_mutex_destroy(&obj->mutex);
    pthread_cond_destroy(&obj->cond);
    free(obj);
}

// ---------------- test driver (plays the role of LeetCode) ----------------

void* runFirst(void* arg)  { first((Foo*)arg);  return NULL; }
void* runSecond(void* arg) { second((Foo*)arg); return NULL; }
void* runThird(void* arg)  { third((Foo*)arg);  return NULL; }

int main() {
    Foo* foo = fooCreate();
    pthread_t t1, t2, t3;

    // start the threads in the WRONG order on purpose
    pthread_create(&t3, NULL, runThird, foo);
    pthread_create(&t2, NULL, runSecond, foo);
    usleep(100000);
    pthread_create(&t1, NULL, runFirst, foo);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    printf("\n");

    fooFree(foo);
    return 0;
}