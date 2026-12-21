/*******************************************************************************
* Exercise 5: At most 3 in the room  (semaphore as a LIMIT)
*
* 12 visitors (threads) want to enter a small room.  At most 3 may be inside at
* the same time.  Write the Room struct, room_init/room_destroy, and the
* enter_room / leave_room functions.  No busy waiting, no global variables.
*
* Compile: gcc -pthread ex5_room_limit.c -o ex5 && ./ex5
*******************************************************************************/
#include <pthread.h>
#include <semaphore.h>
#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>

#define NUM_VISITORS 12
#define ROOM_SIZE 3

// ============================== YOUR CODE ====================================
typedef struct {
  // TODO
  int unused;
} Room;

void room_init(Room *r)    { /* TODO */ }
void room_destroy(Room *r) { /* TODO */ }
void enter_room(Room *r)   { /* TODO: wait here if the room is full */ }
void leave_room(Room *r)   { /* TODO */ }

// ======================= DO NOT CHANGE BELOW THIS LINE =======================
typedef struct {
  Room *room;
  pthread_mutex_t lock;
  int inside;
  int max_inside;
} Test;

void* visitor(void *arg)
{
  Test *t = (Test *) arg;
  enter_room(t->room);

  pthread_mutex_lock(&t->lock);
  t->inside++;
  if (t->inside > t->max_inside) t->max_inside = t->inside;
  pthread_mutex_unlock(&t->lock);

  usleep(20000);   // looking around

  pthread_mutex_lock(&t->lock);
  t->inside--;
  pthread_mutex_unlock(&t->lock);

  leave_room(t->room);
  return NULL;
}

int main()
{
  Room room;
  room_init(&room);
  Test t = { .room = &room, .inside = 0, .max_inside = 0 };
  pthread_mutex_init(&t.lock, NULL);

  pthread_t threads[NUM_VISITORS];
  for (int i = 0; i < NUM_VISITORS; i++) pthread_create(&threads[i], NULL, visitor, &t);
  for (int i = 0; i < NUM_VISITORS; i++) pthread_join(threads[i], NULL);

  pthread_mutex_destroy(&t.lock);
  room_destroy(&room);

  printf("max inside at once: %d (allowed: %d)\n", t.max_inside, ROOM_SIZE);
  printf(t.max_inside <= ROOM_SIZE && t.max_inside > 0 ? "PASS\n" : "FAIL\n");
  return 0;
}
