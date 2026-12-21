.text
# CALLS MAIN FUNCTION; DO NOT REMOVE
call main


#####      SOLUTION         ######
ClassScore:
##### YOUR CODE STARTS HERE ######

#allocate for total_class_score and i
ADDI sp sp -8

#init 0 ebi
SW x0 0(sp) #i = 0
SW x0 4(sp) #total_class_score = 0

FOR_CHECK:
    #get i
    LW x11 0(sp)
    #get n
    LW x12 12(sp)
    # check i<n
    BLT x11 x12 FOR_BODY
    # else
    # return total_class_score
    LW x10 4(sp)
    ADDI sp sp 8
    RET

FOR_BODY:
    #s[i] = (*) s  + i*sizeof(Submission)
    LI x11 7
    LW x12 0(sp) #i
    MUL x12 x11 x12 # i*sizeof

    LW x13 8(sp) #s
    ADD x12 x12 x13
    #s[i].late_by_hours
    ADDI x12 x12 1
    # . < 5
    LH x13 0(x12)
    LI x14 5
    BLT x13 x14 LESS
    # else
    #(s[i].score + 1) / 2;
        #s[i]
        LI x11 7
        LW x12 0(sp) #i
        MUL x12 x11 x12 # i*sizeof

        LW x13 8(sp)
        ADD x12 x13 x12

        #s[i].score
        ADDI x12 x12 3
        LW x13 0(x12)

        # +1
        ADDI x13 x13 1

        #/2
        LI x14 2
        DIV x13 x13 x14
    
    #get total_class_score
    LW x14 4(sp)
    # += .
    ADD x14 x14 x13
    #update
    SW x14 4(sp)
    # i++ iterate
    LW x15 0(sp)
    ADDI x15 x15 1
    SW x15 0(sp)
    J FOR_CHECK

LESS:
    #s[i]
    LI x11 7
    LW x12 0(sp) #i
    MUL x12 x11 x12 # i*sizeof

    LW x13 8(sp)
    #s[i]
    ADD x12 x12 x13

    #s[i].score
    ADDI x12 x12 3
    LW x13 0(x12)

    #GET total_class_score
    LW x14 4(sp)
    #update
    ADD x14 x14 x13
    #save
    SW x14 4(sp)

    # i++ iterate
    LW x15 0(sp)
    ADDI x15 x15 1
    SW x15 0(sp)
    J FOR_CHECK

#################################################

#####################################################

#######  YOUR CODE ENDS HERE  ######





### TEST CODE BELOW ###
### TEST CODE BELOW ###
### gcc generated test code. not meant to be read: ###


call_ClassScore:
        addi    sp,sp,-32
        sw      ra,28(sp)
        sw      s0,24(sp)
        addi    s0,sp,32
        sw      a0,-20(s0)
        sw      a1,-24(s0)
        lw      a1,-24(s0)
        lw      a0,-20(s0)
        addi    sp,sp,-32
        sw      a0,0(sp)
        sw      a1,4(sp)
        call    ClassScore
        addi    sp,sp,32
        mv      a5,a0
        mv      a0,a5
        lw      ra,28(sp)
        lw      s0,24(sp)
        addi    sp,sp,32
        jr      ra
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
in0:
        .byte   1
        .byte   1,0
        .byte   57,48,0,0
in1:
        .byte   1
        .byte   100,0
        .byte   57,48,0,0
in2:
        .byte   1
        .byte   0,0
        .byte   1,0,0,0
        .byte   2
        .byte   1,0
        .byte   2,0,0,0
        .byte   3
        .byte   2,0
        .byte   3,0,0,0
        .byte   3
        .byte   4,0
        .byte   0,0,0,0
in3:
        .byte   1
        .byte   5,0
        .byte   10,0,0,0
        .byte   2
        .byte   5,0
        .byte   21,0,0,0
        .byte   3
        .byte   5,0
        .byte   30,0,0,0
        .byte   6
        .byte   5,0
        .byte   40,0,0,0
in4:
        .byte   1
        .byte   1,0
        .byte   5,0,0,0
        .byte   2
        .byte   2,0
        .byte   8,0,0,0
        .byte   3
        .byte   4,0
        .byte   12,0,0,0
        .byte   6
        .byte   5,0
        .byte   232,3,0,0
        .byte   5
        .byte   6,0
        .byte   249,1,0,0
        .byte   4
        .byte   7,0
        .byte   123,0,0,0
        .byte   4
        .byte   8,0
        .byte   0,0,0,0
in5:
        .byte   1
        .byte   1,0
        .byte   242,3,0,0
        .byte   2
        .byte   8,0
        .byte   250,1,0,0
        .byte   3
        .byte   4,0
        .byte   13,0,0,0
        .byte   6
        .byte   5,0
        .byte   232,3,0,0
        .byte   5
        .byte   2,0
        .byte   0,0,0,0
        .byte   4
        .byte   1,0
        .byte   1,0,0,0
in6:
        .byte   1
        .byte   4,0
        .byte   242,3,0,0
        .byte   2
        .byte   4,0
        .byte   250,1,0,0
        .byte   3
        .byte   4,0
        .byte   13,0,0,0
        .byte   4
        .byte   5,0
        .byte   232,3,0,0
        .byte   5
        .byte   5,0
        .byte   11,0,0,0
        .byte   6
        .byte   5,0
        .byte   21,0,0,0
        .byte   7
        .byte   16,0
        .byte   20,0,0,0
        .byte   8
        .byte   5,0
        .byte   12,0,0,0
        .byte   9
        .byte   5,0
        .byte   210,4,0,0
.LC0:
        .byte   91,84,69,83,84,32,35,49,93,32,114,101,115,117,108,116,61,0
        .byte   0
.LC1:
        .byte   91,84,69,83,84,32,35,50,93,32,114,101,115,117,108,116,61,0
        .byte   0
.LC2:
        .byte   91,84,69,83,84,32,35,51,93,32,114,101,115,117,108,116,61,0
        .byte   0
.LC3:
        .byte   91,84,69,83,84,32,35,52,93,32,114,101,115,117,108,116,61,0
        .byte   0
.LC4:
        .byte   91,84,69,83,84,32,35,53,93,32,114,101,115,117,108,116,61,0
        .byte   0
.LC5:
        .byte   91,84,69,83,84,32,35,54,93,32,114,101,115,117,108,116,61,0
        .byte   0
.LC6:
        .byte   91,84,69,83,84,32,35,55,93,32,114,101,115,117,108,116,61,0
        .byte   0
.text
main:
        addi    sp,sp,-32
        sw      ra,28(sp)
        sw      s0,24(sp)
        addi    s0,sp,32
        sw      a0,-20(s0)
        sw      a1,-24(s0)
        la      a5,.LC0
        mv      a1,a5
        li      a0,4
        call    ecall
        li      a1,1
        la      a0,in0
        call    call_ClassScore
        mv      a4,a0
        li      a5,-12288
        addi    a5,a5,-57
        add     a5,a4,a5
        seqz    a5,a5
        andi    a5,a5,0xff
        mv      a1,a5
        li      a0,1
        call    ecall
        li      a1,10
        li      a0,11
        call    ecall
        la      a5,.LC1
        mv      a1,a5
        li      a0,4
        call    ecall
        li      a1,1
        la      a0,in1
        call    call_ClassScore
        mv      a4,a0
        li      a5,-8192
        addi    a5,a5,2019
        add     a5,a4,a5
        seqz    a5,a5
        andi    a5,a5,0xff
        mv      a1,a5
        li      a0,1
        call    ecall
        li      a1,10
        li      a0,11
        call    ecall
        la      a5,.LC2
        mv      a1,a5
        li      a0,4
        call    ecall
        li      a1,4
        la      a0,in2
        call    call_ClassScore
        mv      a5,a0
        addi    a5,a5,-6
        seqz    a5,a5
        andi    a5,a5,0xff
        mv      a1,a5
        li      a0,1
        call    ecall
        li      a1,10
        li      a0,11
        call    ecall
        la      a5,.LC3
        mv      a1,a5
        li      a0,4
        call    ecall
        li      a1,4
        la      a0,in3
        call    call_ClassScore
        mv      a5,a0
        addi    a5,a5,-51
        seqz    a5,a5
        andi    a5,a5,0xff
        mv      a1,a5
        li      a0,1
        call    ecall
        li      a1,10
        li      a0,11
        call    ecall
        la      a5,.LC4
        mv      a1,a5
        li      a0,4
        call    ecall
        li      a1,7
        la      a0,in4
        call    call_ClassScore
        mv      a5,a0
        addi    a5,a5,-840
        seqz    a5,a5
        andi    a5,a5,0xff
        mv      a1,a5
        li      a0,1
        call    ecall
        li      a1,10
        li      a0,11
        call    ecall
        la      a5,.LC5
        mv      a1,a5
        li      a0,4
        call    ecall
        li      a1,6
        la      a0,in5
        call    call_ClassScore
        mv      a5,a0
        addi    a5,a5,-1777
        seqz    a5,a5
        andi    a5,a5,0xff
        mv      a1,a5
        li      a0,1
        call    ecall
        li      a1,10
        li      a0,11
        call    ecall
        la      a5,.LC6
        mv      a1,a5
        li      a0,4
        call    ecall
        li      a1,9
        la      a0,in6
        call    call_ClassScore
        mv      a4,a0
        li      a5,-4096
        addi    a5,a5,1417
        add     a5,a4,a5
        seqz    a5,a5
        andi    a5,a5,0xff
        mv      a1,a5
        li      a0,1
        call    ecall
        li      a1,10
        li      a0,11
        call    ecall
        li      a1,0
        li      a0,10
        call    ecall
        li      a5,0
        mv      a0,a5
        lw      ra,28(sp)
        lw      s0,24(sp)
        addi    sp,sp,32
        jr      ra

