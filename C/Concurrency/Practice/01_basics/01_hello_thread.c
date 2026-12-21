// Lecture 15 - Part 1: creating one thread and waiting for it.
// Compile: gcc -pthread 01_hello_thread.c -o hello && ./hello
#include <pthread.h>
#include <stdio.h>

// Every thread function has EXACTLY this signature: void* f(void* arg)
void* Hello(void* arg) {
    printf("Hello from a new thread!\n");
    return NULL;
}

int main() {
    pthread_t t;                              // handle for the thread
    pthread_create(&t, NULL, Hello, NULL);    // start running Hello(NULL) in parallel
    pthread_join(t, NULL);                    // main sleeps until t finishes
    printf("main: the thread is done\n");     // without join, main could exit first and kill the thread
    return 0;
}
