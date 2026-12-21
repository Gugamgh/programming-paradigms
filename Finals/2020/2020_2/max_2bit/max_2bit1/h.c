int getNumber(void* encoding, int i){
  int ind = i / 4;
  char c;
  c = *((char*)encoding + ind);
  int realInd = i % 4;
  int toRight = 2*(3 - realInd);

  c = (c>>toRight);
  c = c & 3;
  int k = (int)c;
  return k; 
}

int FindMax(void* encoding) {
    int ans = 0;
    int i = 0;
    int max = -1;

    while(1){
        int ind = i / 4;
        char c = *((char*)encoding + ind);
        if(c == 0 ) break;
      int cur = getNumber(encoding, i);


      printf("curr = %d", cur );
      if(cur > max){
        printf("%d %d", max, i);
        max = cur;
        ans = i;
      }
      i++;
    }
    printf("\nans - %d\n", ans);
    return ans;
}
