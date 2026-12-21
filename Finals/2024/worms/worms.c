#include "worms.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>



typedef struct Barrier{
  pthread_mutex_t lock;
  pthread_cond_t cond;
  int num_threads;
  int threads_reached;
  int barrier_reaches;
  int winner;
  int stage;
}Barrier;


typedef struct Args{
  int id;
  int* strengths;
  int n;
  Barrier* barrier;
}Args;


int find_right_index(int* arr, int x, int n){
  for(int i = x + 1;i < n;i++){
    if(arr[i] != - 1){
      return i;
    }
  }
  return -1;
}

int find_left_index(int* arr, int x, int n){
  for(int i = x - 1;i >= 0;i--){
    if(arr[i] != - 1){
      return i;
    }
  }
  return -1;
}

void* func(void* x){
  Args* args = (Args*) x;

  while(true){
    int left_index, right_index;

    if(args->id == 0){
      left_index = -1;
      right_index = find_right_index(args->strengths, args->id, args->n);
    }else if(args->id == args->n - 1){
      right_index = -1;
      left_index = find_left_index(args->strengths, args->id, args->n);
    }else{
      left_index = find_left_index(args->strengths, args->id, args->n);
      right_index = find_right_index(args->strengths, args->id, args->n);
    }

    bool wins_vs_left = true, wins_vs_right = true;

    if(left_index != - 1){
      wins_vs_left = args->strengths[args->id] > args->strengths[left_index];
    }
    if(right_index != -1){
      wins_vs_right = args->strengths[args->id] > args->strengths[right_index];
    }

    bool stays = wins_vs_right || wins_vs_left;

    //Wait for other threads before changing

    pthread_mutex_lock(&args->barrier->lock);
    args->barrier->threads_reached++;

    if(args->barrier->threads_reached == args->barrier->num_threads){
      args->barrier->barrier_reaches++; //Every thread has completed
      args->barrier->threads_reached = 0;
      pthread_broadcast(&args->barrier->cond);
    }else{
      int old_barrier_reaches = args->barrier->barrier_reaches;
      while(args->barrier->barrier_reaches == old_barrier_reaches){
        pthread_cond_wait(&args->barrier->cond, &args->barrier->lock);
      }
    }

    pthread_mutex_unlock(&args->barrier->lock);

    if(!stays){
      args->strengths[args->id] = -1;
    }

    //Wait for everyone to get changed
    pthread_mutex_lock(&args->barrier->lock);
    args->barrier->threads_reached++;

    if(args->barrier->threads_reached == args->barrier->num_threads){
      args->barrier->barrier_reaches++; //Every thread has completed
      args->barrier->threads_reached = 0;
      pthread_broadcast(&args->barrier->cond);

      args->barrier->stage++;

      //Check if there is only one victor left
      int cnt = 0, index_of_winner;
      for(int i = 0;i < args->n;i++){
        if(args->strengths[i] != -1){
          cnt++; 
          index_of_winner = i;
        }
      }
      if(cnt == 1){
        args->barrier->winner = index_of_winner;
        //Kill the last thread
        return NULL;
      }
    }else{
      int old_barrier_reaches = args->barrier->barrier_reaches;
      while(args->barrier->barrier_reaches == old_barrier_reaches){
        pthread_cond_wait(&args->barrier->cond, &args->barrier->lock);
      }
    }

    pthread_mutex_unlock(&args->barrier->lock);

    if(!stays){
      //Kill this thread
      args->barrier->num_threads--;
      return NULL;
    }
  }

}

int Fight(int* strengths, int n) {
  Barrier* barrier = malloc(sizeof(Barrier));
  Args* args = malloc(sizeof(Args) * n);

  pthread_mutex_init(&barrier->lock);
  pthread_cond_init(&barrier->cond);
  barrier->num_threads = n;
  barrier->threads_reached = 0;
  barrier->barrier_reaches = 0;
  barrier->stage = 0;

  pthread_t threads = malloc(sizeof(pthread_t) * n);

  for(int i = 0;i < n; i++){
    args[i].id = i;
    args[i].strengths = strengths;  
    args[i].n = n;
    args[i].barrier = barrier;
    pthread_create(&threads[i], NULL, func, &args[i]);
  }


  for(int i = 0;i < n;i++){
    pthread_join(threads[i], 0);
  }

  int winner = barrier->winner;
  
  //Clean up memory
  pthread_mutex_destroy(&barrier->lock);
  pthread_cond_destroy(&barrier->cond);
  free(barrier);
  free(threads);
  free(args);

  return barrier->stage - 1;
}
