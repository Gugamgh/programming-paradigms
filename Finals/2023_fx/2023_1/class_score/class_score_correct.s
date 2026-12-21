########## YOUR CODE STARTS HERE ##########

#typedef struct {
 #   char student_id; // 0 1 
  #  short late_by_hours; // 1 2
   # int score; // 3 4
#} Submission; // 7

#int ClassScore(Submission* s, int n) {
 #   int total_class_score = 0;
  #  for (int i = 0; i < n; i++) {
   #     if (s[i].late_by_hours < 5) {
    #        total_class_score += s[i].score;
     #   }
      #  else {
       #     // 50% penalty on very late HW
        #    total_class_score += (s[i].score + 1) / 2;
        #}
    #}
 #   return total_class_score;
#}
classscore:

addi sp, sp, -8
sw zero, 0(sp) # total
sw zero, 4(sp) # i 

for_loop:
lw t0, 4(sp) # i
lw t1, 16(sp) # n
bge t0, t1, after_for
#s[i]
lw t2, 12(sp)
slli t3, t0, 2
slli t4, t0, 1
slli t5, t0, 0
add t3, t3, t4
add t3, t3, t5
add t2, t2, t3 #s[i]
#s[i].late_by_hours
lh t3, 1(t2)
addi t4, zero, 5
bge t3, t4, else_statement
lw t4, 0(sp)
lw t5, 3(t2)
add t4, t4, t5
sw t4, 0(sp)
j increase_i

else_statement:
lw t4, 0(sp) 
lw t5, 3(t2) 
addi t5, t5, 1
srai t5, t5, 1
add t4, t4, t5
sw t4, 0(sp)

increase_i:
lw t0, 4(sp)
addi t0, t0, 1
sw t0, 4(sp)
j for_loop

after_for:
lw a0, 0(sp)
addi sp, sp, 8
ret

########## YOUR CODE ENDS   HERE ##########
