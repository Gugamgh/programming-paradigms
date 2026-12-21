#ifndef PARADIGMS_VECTOR_H_
#define PARADIGMS_VECTOR_H_

typedef void(*FreeFn)(void* elem);
typedef void(*MapFn)(void* elem, void* aux);

typedef struct {
  void* base;
  int elem_size;
  int log_len;
  int alloc_len;
  FreeFn free_fn;
} Vector;

// ინიციალიზაციას უკეთებს გადმოცემულ ვექტორს. elem_size აღნიშნავს ელემენტების ზომას ბაიტებში,
// ხოლო free_fn ათავისუფლებს ელემენტების მიერ გამოყენებულ მეხსიერებას თუ ეს საჭიროა.
void VectorInit(Vector* v, int elem_size, FreeFn free_fn);
// ათავისუფლებს ვექტორის მიერ გამოყენებულ დინამიურ მეხსიერებას.
void VectorDestroy(Vector* v);
// ვექტორს ბოლოდან ამატებს მოცემულ ელემენტს. მფლობელობას იღებს გადმოცემულ ელემენტზე.
void VectorAppend(Vector* v, void* elem);
// ვექტორიდან აგდებს მოცემული ინდექსის მქონე ელემენტს. მის მარჯვნივ მდგომ ყველა ელემენტს
// აჩოჩებს ერთი პოზიციით მარცხნივ.
void VectorRemove(Vector* v, int index);
// ვეცტორის ყოველი ელემენტისთვის, დაწყებული 0 ინდექსით, იძახებს გადმოცემულ map_fn ფუნქციას
// და მას არგუმენტებად გადასცემს მიმდინარე ელემენტის მისამართს და გადმოცემულ aux.
void VectorMap(Vector* v, MapFn map_fn, void* aux);
// აბრუნებს ვექტორში შენახული ელემენტების რაოდენობას.
int VectorSize(Vector* v);

// უკან აბრუნებს მოცემული ინდექსის მქონი ელემენტს.
// მისი გამოყენების შემთხვევაში თქვენი ნამუშევარი ნაწილობრივ შეფასდება. იხილეთ საკითხის პირობა.
void* VectorGet(Vector* v, int index);

#endif // PARADIGMS_VECTOR_H_
