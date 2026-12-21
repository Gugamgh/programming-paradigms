#ifndef PARADIGMS_HASH_SET_H_
#define PARADIGMS_HASH_SET_H_

// !!! ამ ფაილის ცვლილების უფლება არ გქვთ. !!!

#include <stdbool.h>

#include "vector.h"

// აბრუნებს გადმოცემული ელემენტის ჰეშ მნიშვნელობას.
typedef int(*HashFn)(void* elem);
// ადარებს ორ გადმოცემულ ელემენტს ერთმანეთს. აბრუნებს უარყოფით რიცხვს თუ პირველი ნაკლებია მეორეზე,
// დადებით რიცხვს თუ მეორე ნაკლები პირველზე, და 0-ს ტოლობის შემთხვევაში.
typedef int(*CmpFn)(void* a, void* b);

typedef struct {
  // ამ სტრუქტურის ცვლილების უფლება არ გაქვთ.
  Vector v;
  int elem_size;
  HashFn hash_fn;
  CmpFn cmp_fn;
  FreeFn free_fn;
} HashSet;

// ინიციალიზაციას უკეთებს გადმოცემულ ჰეშსეტს. elem_size აღნიშნავს შესანახი ელემენტების ზომას ბაიტებში.
// hash_fn არის ფუნქცია რომელიც უნდა გამოიყენოთ ელემენტების ჰეშ მნიშვნელობების დასათვლელად.
// cmp_fn უნდა გამოიყენოთ ელემენტების მნიშვნელობების შესადარებლად.
// free_fn ელემენტის მეხსიერების გასათავისუფლებლად, თუ ეს საჭიროა.
void HashSetInit(HashSet* s, int elem_size, HashFn hash_fn, CmpFn cmp_fn, FreeFn free_fn);
// უნდა გაანთავისუფლოს ჰეშსეტის მიერ გამოყენებული დინამიური მეხსიერება.
void HashSetDestroy(HashSet* s);
// სიმრავლეში უნდა დაამატოს მოცემული ელემენტი. მფლობელობას იღებს მოცემული ელემენტის მეხსიერებაზე.
void HashSetInsert(HashSet* s, void* elem);
// უნდა შეამოწმოს მოცემული ელემენტი გვხვდება თუ არა სიმრავლეში. არ იღებს მფლობელობას.
bool HashSetContains(HashSet* s, void* elem);
// სიმრავლიდან უნდა ამოაგდოს მოცემული მნიშვნელობის ელემენტი, თუ ასეთი არსებობს. არ იღებს მფლობელობას.
void HashSetRemove(HashSet* s, void* elem);
// უნდა დააბრუნოს სიმრავლეში შენახული ელემენტების რაოდენობა.
int HashSetSize(HashSet* s);

#endif // PARADIGMS_VECTOR_H_
