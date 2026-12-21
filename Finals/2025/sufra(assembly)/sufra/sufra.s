.text
# CALLS MAIN FUNCTION; DO NOT REMOVE
call main

########## YOUR CODE STARTS HERE ##########



# arg 
# ra

count_wine:
########## implement count_wine here ##########

# table pointer 
lw t0, 4(sp)

# table->wine[0]
lh t1, 0(t0)

# table->friends 
lw t2, 26(t0)

# *(table->friends + 1) 
lw t2, 4(t2)

# ->wine[2] 
lh t2, 4(t2) 
# sum 
add a0, t1, t2 
ret 





feast:

########## implement feast here ##########
# int result = 0; 
addi sp, sp -4 
sw zero, 0(sp)


#while 

while: 
#friends 
lh t0, 12(sp)
ble t0, zero, continue 

#result 
lw t0, 0(sp)

#grandmas
lw t1, 8(sp)

#gradmas->satsivi 
lw t2, 6(t1)

#grandmas->piglet[2] 
lw t3, 18(t1)

#*grandmas->piglet[2]
lb t3, 0(t3) 

# result += *(grandmas->piglet[2]) + grandmas->satsivi;
add t2, t2, t3 
add t0, t0, t2 
sw t0, 0(sp)

# friends--
lh t0, 12(sp)

# decrease by 1 
addi t0, t0, -1 
sh t0, 12(sp)

j while 
# if while loop ends 

continue: 
# count ptr 
lw a1, 14(sp)

# grandmas 
lw t0, 8(sp) 

# count(grandmas); 
addi sp, sp -8 
sw ra, 0(sp) 
sw t0, 4(sp) 
jalr a1 
lw ra, 0(sp)
addi sp, sp 8 


# result += count(grandmas) (a0)
lw t0, 0(sp)
add t0, t0, a0 
sw t0, 0(sp)
mv a0, t0 
addi sp, sp 4
ret 
########## YOUR CODE ENDS   HERE ##########


call_count_wine:
        addi    sp,sp,-32
        sw      ra,28(sp)
        sw      s0,24(sp)
        addi    s0,sp,32
        sw      a0,-20(s0)
        lw      a0,-20(s0)

        addi    sp,sp,-8
        sw      ra,0(sp)
        sw      a0,4(sp) 
        call    count_wine
        lw      ra,0(sp)
        addi    sp,sp,8

        mv      a5,a0
        mv      a0,a5
        lw      ra,28(sp)
        lw      s0,24(sp)
        addi    sp,sp,32
        jr      ra
call_feast_wine:
        addi    sp,sp,-32
        sw      ra,28(sp)
        sw      s0,24(sp)
        addi    s0,sp,32
        sw      a0,-20(s0)
        sw      a1,-24(s0)
        sw      a2,-28(s0)
        lw      a5,-24(s0)

        addi    sp,sp,-14
        sw      ra,0(sp)
        sw      a0,4(sp)
        sh      a1,8(sp)
        sw      a2,10(sp)
        call    feast
        lw      ra,0(sp)
        addi    sp,sp,14
        
        mv      a5,a0
        mv      a0,a5
        lw      ra,28(sp)
        lw      s0,24(sp)
        addi    sp,sp,32
        jr      ra
count: 
        lw t0, 4(sp)    
        lh t1, 4(t0)    
        lw t2, 10(t0)   
        lb t2, 0(t2)    
        lw t3, 26(t0)   
        lw t3, 0(t3)
        lw t3, 6(t3)
        li t4, 88
        li t5, 88
        li t6, 88
        li a1, 88
        li a2, 88
        li a3, 88
        li a4, 88
        li a5, 88
        li a6, 88
        li a7, 88
        add a0, t1, t2
        add a0, a0, t3
        ret
ecall:
        addi    sp,sp,-32
        sw      ra,28(sp)
        sw      s0,24(sp)
        addi    s0,sp,32
        sw      a0,-20(s0)
        sw      a1,-24(s0)
        lw      a5,-20(s0)
        mv      a0,a5
        lw      a5,-24(s0)
        mv      a1,a5
        ecall
        nop
        lw      ra,28(sp)
        lw      s0,24(sp)
        addi    sp,sp,32
        jr      ra
.data
friend_0:
        .half   0
        .half   0
        .half   232
        .word   0
        .word   0
        .word   0
        .word   0
        .word   0
        .word   0
table_arr_0:
        .word   0
        .word   friend_0
table_0:
        .half   743
        .half   0
        .half   0
        .word   0
        .word   0
        .word   0
        .word   0
        .word   0
        .word   table_arr_0
friend_1:
        .half   0
        .half   0
        .half   6134
        .word   0
        .word   0
        .word   0
        .word   0
        .word   0
        .word   0
table_arr_1:
        .word   0
        .word   friend_1
table_1:
        .half   -4312
        .half   0
        .half   0
        .word   0
        .word   0
        .word   0
        .word   0
        .word   0
        .word   table_arr_1
friend_2:
        .half   0
        .half   0
        .half   -24
        .word   12618
        .word   0
        .word   0
        .word   0
        .word   0
        .word   0
friend_3:
        .half   0
        .half   0
        .half   0
        .word   0
        .word   0
        .word   0
        .word   0
        .word   0
        .word   0
friend_arr_0:
        .word   friend_3
        .word   friend_1
        .word   friend_0
.LC_ZERO:
        .byte   0
        .byte   0
grandmas_0:
        .half   0
        .half   0
        .half   0
        .word   0
        .word   .LC_ZERO
        .word   .LC_ZERO
        .word   .LC_ZERO
        .word   .LC_ZERO
        .word   friend_arr_0
friend_arr_1:
        .word   friend_1
        .word   friend_2
        .word   friend_0
        .word   friend_3
        .word   friend_0
.LC0:
        .string "good"
.LC1:
        .string "luck"
.LC2:
        .string "on"
.LC3:
        .string "finals"
grandmas_1:
        .half   -15204
        .half   0
        .half   0
        .word   29797
        .word   .LC0
        .word   .LC1
        .word   .LC2
        .word   .LC3
        .word   friend_arr_1
friend_arr_2:
        .word   friend_2
        .word   friend_1
        .word   friend_2
.LC4:
        .string "merry"
.LC5:
        .string "christmas"
.LC6:
        .string "happy"
.LC7:
        .string "new year"
grandmas_2:
        .half   -6971
        .half   232
        .half   1257
        .word   12115
        .word   .LC4
        .word   .LC5
        .word   .LC6
        .word   .LC7
        .word   friend_arr_2
.LC8:
        .string "[COUNT_WINE TEST #1] result="
        .string ""
.LC9:
        .string "[COUNT_WINE TEST #2] result="
        .string ""
.LC10:
        .string "[FEAST TEST #1] result="
        .string ""
.LC11:
        .string "[FEAST TEST #2] result="
        .string ""
.LC12:
        .string "[FEAST TEST #3] result="
        .string ""
.text
main:
        addi    sp,sp,-16
        sw      ra,12(sp)
        sw      s0,8(sp)
        addi    s0,sp,16
        #################### COUNT_WINE TEST 1
        la      a1,.LC8
        li      a0,4
        call    ecall
        la      a0,table_0
        call    call_count_wine
        mv      a5,a0
        addi    a5,a5,-975
        seqz    a5,a5
        andi    a5,a5,0xff
        mv      a1,a5
        li      a0,1
        call    ecall
        li      a1,10
        li      a0,11
        call    ecall
        #################### COUNT_WINE TEST 2
        la      a1,.LC9
        li      a0,4
        call    ecall
        la      a0,table_1
        call    call_count_wine
        mv      a5,a0
        addi    a5,a5,-1822
        seqz    a5,a5
        andi    a5,a5,0xff
        mv      a1,a5
        li      a0,1
        call    ecall
        li      a1,10
        li      a0,11
        call    ecall

        ##################### FEAST TEST 1
        la      a1,.LC10
        li      a0,4
        call    ecall
        la      a2,count
        li      a1,3
        la      a0,grandmas_0
        call    call_feast_wine
        mv      a5,a0
        seqz    a5,a5
        andi    a5,a5,0xff
        mv      a1,a5
        li      a0,1
        call    ecall
        li      a1,10
        li      a0,11
        call    ecall
        ##################### FEAST TEST 2
        la      a1,.LC11
        li      a0,4
        call    ecall
        la      a2,count
        li      a1,5
        la      a0,grandmas_1
        call    call_feast_wine
        mv      a4,a0
        li      a5,-151552
        addi    a5,a5,1909
        add     a5,a4,a5
        seqz    a5,a5
        andi    a5,a5,0xff
        mv      a1,a5
        li      a0,1
        call    ecall
        li      a1,10
        li      a0,11
        call    ecall
        ##################### FEAST TEST 3
        la      a1,.LC12
        li      a0,4
        call    ecall
        la      a2,count
        li      a1,132
        la      a0,grandmas_2
        call    call_feast_wine
        mv      a4,a0
        li      a5,-1626112
        addi    a5,a5,-780
        add     a5,a4,a5
        seqz    a5,a5
        andi    a5,a5,0xff
        mv      a1,a5
        li      a0,1
        call    ecall
        li      a1,10
        li      a0,11
        call    ecall

        li      a5,0
        mv      a0,a5
        lw      ra,12(sp)
        lw      s0,8(sp)
        addi    sp,sp,16        
        li      a0,10
        call    ecall