typedef struct {
  char student_id;
  short late_by_hours;
  int score;
} Submission;

int ClassScore(Submission *s, int n) {
  int total_class_score = 0;
  for (int i = 0; i < n; i++) {
    if (s[i].late_by_hours < 5) {
      total_class_score += s[i].score;
    } else {
      // 50% penalty on very late HW
      total_class_score += (s[i].score + 1) / 2;
    }
  }
  return total_class_score;
}

/////////////////// TESTS C CODE BELOW ///////////////////

int call_ClassScore(Submission *s, int n) { return ClassScore(s, n); }

#define ECALL(which, arg0)                                                     \
  ({                                                                           \
    register unsigned int a0 asm("a0") = (unsigned int)(which);                \
    register unsigned int a1 asm("a1") = (unsigned int)(arg0);                 \
    asm volatile("ecall" : "+r"(a0) : "r"(a1) : "memory");                     \
    a0;                                                                        \
  })

void ecall(int sys_no, int arg) { ECALL(sys_no, arg); }

#define run_test(test_name, in, n, out)                                        \
  {                                                                            \
    ecall(4, (long)test_name);                                                 \
    ecall(1, call_ClassScore(in, n) == out);                                   \
    ecall(11, '\n');                                                           \
  }

Submission in0[] = {
    {1, 1, 12345},
};

Submission in1[] = {
    {1, 100, 12345},
};

Submission in2[] = {
    {1, 0, 1},
    {2, 1, 2},
    {3, 2, 3},
    {3, 4, 0},
};

Submission in3[] = {
    {1, 5, 10},
    {2, 5, 21},
    {3, 5, 30},
    {6, 5, 40},
};

Submission in4[] = {
    {1, 1, 5},
    {2, 2, 8},
    {3, 4, 12},
    {6, 5, 1000},
    {5, 6, 505},
    {4, 7, 123},
    {4, 8, 0},
};

Submission in5[] = {
    {1, 1, 1010},
    {2, 8, 506},
    {3, 4, 13},
    {6, 5, 1000},
    {5, 2, 0},
    {4, 1, 1},
};

Submission in6[] = {
    {1, 4, 1010},
    {2, 4, 506},
    {3, 4, 13},
    {4, 5, 1000},
    {5, 5, 11},
    {6, 5, 21},
    {7, 16, 20},
    {8, 5, 12},
    {9, 5, 1234},
};


int main(int argc, char **argv) {

  run_test("[TEST #1] result=\0", in0, sizeof(in0)/sizeof(*in0), 12345);
  run_test("[TEST #2] result=\0", in1, sizeof(in1)/sizeof(*in1), 6173);
  run_test("[TEST #3] result=\0", in2, sizeof(in2)/sizeof(*in2), 6);
  run_test("[TEST #4] result=\0", in3, sizeof(in3)/sizeof(*in3), 51);
  run_test("[TEST #5] result=\0", in4, sizeof(in4)/sizeof(*in4), 840);
  run_test("[TEST #6] result=\0", in5, sizeof(in5)/sizeof(*in5), 1777);
  run_test("[TEST #7] result=\0", in6, sizeof(in6)/sizeof(*in6), 2679);

  ecall(10, 0);
}

/////////////////// TESTS END          ///////////////////
