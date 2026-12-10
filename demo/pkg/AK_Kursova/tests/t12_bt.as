; Кількість одиничних бітів у шести словах (bt, adc для читання CF)
        lw   0 6 n
        lw   0 4 one
        lw   0 5 sixt
        add  0 0 1
        add  0 0 7
outer   beq  7 6 done
        lw   7 2 arr
        add  0 0 3          номер біта
inner   beq  3 5 next
        bt   2 3            CF = біт
        adc  1 0 1          r1 += CF
        add  3 4 3
        beq  0 0 inner
next    add  7 4 7
        beq  0 0 outer
done    halt
one     .fill 1
sixt    .fill 16
n       .fill 6
arr     .fill 26706
        .fill 49457
        .fill 58882
        .fill 8106
        .fill 16592
        .fill 16136
pad     .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
