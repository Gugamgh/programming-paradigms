########## YOUR CODE STARTS HERE ##########

#typedef struct {
#	char c[8]; // 0 8
#	char* s; // 8 4
#	int k; // 12 4
#} Work; // 16

#short DoWork(Work* w) {
#	return (((Work*)&((Work*)&w->c[5])->s)->k + w)->k;
#}

dowork:
# w
lw t0, 4(sp) 
# (work*)&w->c[5] == (work*)(w+5)
addi t1, t0, 5
# ->s == p+8
addi t2, t1, 8
# ->k
lw t3, 12(t2)
# ->k + w == w + ->k*16
slli t3, t3, 4
add t4, t0, t3
# ->k 
lw t5, 12(t4)
#return
slli a0, t5, 16
srai a0, a0, 16
ret

#typedef short(*DoWorkFn)(Work* w);

#int ProcessAll(Work* w, int n, DoWorkFn work_fn) {
#	if (n == 0) {
#		return 1;
#	}
#	return work_fn(&w[n - 1]) + ProcessAll(w, n - 1, work_fn);
#}

processAll:
# n
lw t0, 8(sp)
beq t0, zero, if_cond
# arg1
lw t1, 4(sp) #w 
#w[n-1] == w + (n-1)*sizeOf(work)
addi t2, t0, -1
slli t2, t2, 4
add t3, t1, t2 #t3 is arg1
# work_fn
lw a1, 12(sp)
#call function
addi sp, sp, -8
sw ra, 0(sp)
sw t3, 4(sp)
jalr a1
lw ra, 0(sp)
addi sp, sp, 8
mv t5, a0 
# arg2 = t1, arg3 = this new t2, arg4 = a1
addi t2, t0, -1
#call processAll 
addi sp, sp, -16
sw ra, 0(sp)
sw t1, 4(sp)
sw t2, 8(sp)
lw a1, 12(sp)
sw a1, 12(sp)
jal processAll
lw ra, 0(sp)
addi sp, sp, 16
# add those up
add a0, a0, t5
ret
if_cond:
addi a0, zero, 1
ret
########## YOUR CODE ENDS   HERE ##########

