#ifndef PARADIGMS_PROBLEMS_SORTED_MAP_SORTED_MAP_H_
#define PARADIGMS_PROBLEMS_SORTED_MAP_SORTED_MAP_H_

#include <stdbool.h>

// ფუნქციის ტიპი რომელიც ადარებს გადმოცემულ მისამართებზე მყოფ მნიშვნელობებს.
// აბრუნებს უარყოფით რიცხვს თუ პირველი ნაკლებია მეორეზე, დადებით რიცხვს თუ პირველი
// მეტია მეორეზე და ნულს თუ მნიშვნელობები ტოლია.
typedef int(*CmpFn)(void*, void*);

// ფუნქციის ტიპი რომელიც ათავისფულეს გადმოცემულ მისამართზე გამოყოფილ მეხსიერებას.
typedef void(*FreeFn)(void*);

typedef struct {
  int key_size;
  int value_size;
  CmpFn key_cmp_fn;
	FreeFn key_free_fn;
  FreeFn value_free_fn;

  int elem_count;
  int capacity;
  void* elems;
} SortedMap;

// ინიციალიზაცია უნდა გაუკეთოს გადმოცემულ SortedMap ობიექტს. არგუმენტებად იღებს:
// * გასაღებების და მნიშვნელობების ზომას ბაიტებში
// * გასაღებების შედარების ფუნცქიაზე მიმთითებელს
// * გასაღებების და მნიშვნელობების მეხსიერების გამათავისუფლებელ ფუნქციებზე მიმთითებლებს (თუ ასეთი საჭიროა)
void SortedMapInit(SortedMap* m, int key_size, int value_size, CmpFn key_cmp_fn,
		   FreeFn key_free_fn, FreeFn value_free_fn);

// უნდა გაათავისუფლოს გადმოცემული მეპის მიერ გამოყენებული მეხსიერება.
void SortedMapDestroy(SortedMap* m);

// მეპში უნდა დაამატოს გადმოცემული (key, value) წყვილი. თუ იგივე გასაღებთან უკვე
// სხვა მნიშვნელობა არის ასოცირებული, ძველი უნდა დაივიწყოს და ახალი დაიმახსოვროს.
// გადმოცემული წყვილები უნდა ინახებოდეს გასაღებების ზრდადობის მიმდევრობით.
// გადმოცემულ (key, value) მისამართებზე **უნდა აიღოს მფლობელობა**.
void SortedMapInsert(SortedMap* m, void* key, void* value);

// უნდა დააბურნოს მოცემულ ინდექსზე არსებული (key, value) წყვილის გასაღებზე მიმთითებელი.
// უკან **არ უნდა** დააბრუნოს მოცემულ ინდექსზე არსებული ელემენტის მფლობელობა.
void* SortedMapGet(SortedMap* m, int index);

// უნდა მოძებნოს მოცემული გასაღები და out_value-ში დააკოპიროს მასთან ასოცირებული მნიშვნელობა.
// უნდა დააბრუნოს true თუ მოცემული გასაღები მოიძებნა და false წინააღმდეგ შემთხვევაში.
// დაბრუნებულ მნიშვნელობაზე მფლობელობა **უნდა გადასცეს** კლიენტს.
bool SortedMapPop(SortedMap* m, void* key, void* out_value);

// უნდა დააბრუნოს მეპში შენახული წყვილების რაოდენობა.
int SortedMapSize(SortedMap* m);

#endif // PARADIGMS_PROBLEMS_SORTED_MAP_SORTED_MAP_H_
