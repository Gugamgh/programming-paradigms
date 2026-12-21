#include "max_2bit.h"
int max(int one, int two, int three, int four){
  if(one >= two && one >= three && one >= four)
    return 1;
  if(two >= one && two >= three && two >= four){
    return 2;
  }
   if(three >= one && three >= two && three >= four){
    return 3;
  }
   if(four >= one && four >= three && four >= two){
    return 4;
  }

}

int FindMax(void* encoding) {
  int Max = -1;
  int index = 0;
  int curr = 0;
  while(*(char*) encoding != 0){
    int first = (*(unsigned char*)encoding >> 6) & 3;
    int two = (*(unsigned char*)encoding >> 4) & 3; 
    int three = (*(unsigned char*)encoding >> 2) & 3;
    int four = *(unsigned char*)encoding & 3;

    if(first > Max && max(first, two, three, four) == 1){
       Max = first; 
        index = curr;
    }
    if(two > Max && max(first, two, three, four) == 2){
    Max = two;
        index = curr + 1;
    }
    if(three > Max && max(first, two, three, four) == 3){
    Max = three;
        index = curr + 2;
    }
    if(four > Max && max(first, two, three, four) == 4){
    Max = four;
    index = curr + 3;
    }
    encoding = (char*) encoding + 1;
    curr += 4;
  }

  return index;
}
