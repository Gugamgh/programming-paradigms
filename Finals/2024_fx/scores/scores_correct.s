########## YOUR CODE STARTS  HERE ##########

#typedef struct { 
    #char offset; // 0 1
   # short scores[3]; // 1 6
  #  char lateHours; // 7 1
 #   char otherActivities[12]; // 8 12
#} Score; // 20

score:
    # locals: total (short) at 0(sp), i (int) at 4(sp)
    addi sp, sp, -8

    # total = 0
    sh   zero, 0(sp)

    # i = 0
    sw   zero, 4(sp)

for_loop:
    # load i
    lw   t0, 4(sp)           # t0 = i

    # load numScores (was 8(sp) before locals; now at 16(sp))
    lw   t1, 16(sp)          # t1 = numScores

    # if (i >= numScores) break;
    bge  t0, t1, done

    # load data pointer (was 4(sp) before locals; now at 12(sp))
    lw   t2, 12(sp)          # t2 = data

    # compute &data[i] = data + i * 20
    # i*20 = i*16 + i*4
    slli t3, t0, 4           # t3 = i*16
    slli t4, t0, 2           # t4 = i*4
    add  t3, t3, t4          # t3 = i*20
    add  t2, t2, t3          # t2 = &data[i]

    # ELEM(data[i]) = *(Score**)((char*)data[i].scores + 3)
    # (char*)data[i].scores is &data[i] + 1, +3 => &data[i] + 4
    lw   t5, 4(t2)           # t5 = ELEM(data[i])  (Score*)

    # argument to fn is ELEM(...)->scores
    # scores field is at offset 1
    addi t6, t5, 1           # t6 = &ELEM(...)->scores[0]

    # load fn pointer (was 12(sp) before locals; now at 20(sp))
    lw   a1, 20(sp)          # a1 = fn

    # call fn(t6) using SAME convention as wine:
    # callee expects its arg at 4(sp), so build a frame:
    # 0(sp)=saved ra, 4(sp)=arg
    addi sp, sp, -8
    sw   ra, 0(sp)
    sw   t6, 4(sp)
    jalr a1
    lw   ra, 0(sp)
    addi sp, sp, 8

    # total += (short)return_value (a0)
    lh   t7, 0(sp)           # load total (short)
    add  t7, t7, a0          # add fn(...) result
    sh   t7, 0(sp)           # store total back

    # i++
    lw   t0, 4(sp)
    addi t0, t0, 1
    sw   t0, 4(sp)

    # loop
    j for_loop

done:
    # return total as char
    # total is a short at 0(sp). To return signed char:
    lh   t0, 0(sp)           # t0 = total (short)
    slli a0, t0, 24
    srai a0, a0, 24          

    addi sp, sp, 8
    ret

########## YOUR CODE ENDS   HERE ##########
