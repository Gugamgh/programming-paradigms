#include <assert.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_CUSTOMERS 10

typedef struct {
    bool satisfactory;
    pthread_mutex_t manager_lock;
} Manager;

Manager man;
sem_t customer_semaphore;
bool done;
pthread_mutex_t done_lock;


void* manager(void* aux){
    while(true){
        sleep(1 + rand() % 2);
        bool new_value = (rand() % 2 == 1);

        pthread_mutex_lock(&man.manager_lock);
        man.satisfactory = new_value;
        pthread_mutex_unlock(&man.manager_lock);
            
        pthread_mutex_lock(&done_lock);
        if(done){
            pthread_mutex_unlock(&done_lock);
            break;
        }
        pthread_mutex_unlock(&done_lock);
    }
}

void* cashier(){
    for (int i = 0; i < NUM_CUSTOMERS; i++){
        sem_wait(&customer_semaphore);
        printf("finished with customer %d\n", i);
    }
    pthread_mutex_lock(&done_lock);
    done = true;
    pthread_mutex_unlock(&done_lock);
    printf("cashier done\n");
}

void* clerk(){
    while (true){
        sleep(1 + rand() % 2);
        pthread_mutex_lock(&man.manager_lock);
        bool good = man.satisfactory;
        pthread_mutex_unlock(&man.manager_lock);
        if(good) break;
    }
    printf("clerk done\n");
}

void* customer(){
    int scoop_count = 1 + rand() % 4;
    printf("customer wants %d scoops\n", scoop_count);
    pthread_t cleak_thread[scoop_count];
    // start clreak threads
    for (int i = 0; i < scoop_count; i++){
        printf("clerk created\n");
        pthread_create(&cleak_thread[i], NULL, clerk, NULL); //clerk struct, da yvela clerk structs wvdoma egneboda manager klassze customer stuct
    }
    // wait for all of them
    for (int i = 0; i < scoop_count; i++){
        pthread_join(cleak_thread[i], NULL);
    }
    sem_post(&customer_semaphore);
}

int main(int argc, char** argv) {
    pthread_mutex_init(&man.manager_lock, NULL);
    man.satisfactory = false;
    sem_init(&customer_semaphore, 0, 0);
    pthread_mutex_init(&done_lock, NULL);
    done = false;

    pthread_t customer_threads[NUM_CUSTOMERS];
    pthread_t manager_thread;
    pthread_t cashier_thread;
    pthread_create(&manager_thread, NULL, manager, NULL);
    pthread_create(&cashier_thread, NULL, cashier, NULL);
    for (int i = 0; i < NUM_CUSTOMERS; i++){
        printf("cutomer number %d started\n", i);
        pthread_create(&customer_threads[i], NULL, customer, NULL);
    }
    for (int i = 0; i < NUM_CUSTOMERS; i++){
        pthread_join(customer_threads[i], NULL);
    }
    pthread_join(manager_thread, NULL);
    pthread_join(cashier_thread, NULL);
    
}