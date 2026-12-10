; Кількість непарних елементів (and з маскою 1)
        lw   0 6 n
        lw   0 4 one
        add  0 0 1          r1 = лічильник
        add  0 0 7
loop    beq  7 6 done
        lw   7 2 arr
        and  2 4 3          r3 = молодший біт
        beq  3 0 next
        add  1 4 1
next    add  7 4 7
        beq  0 0 loop
done    halt
one     .fill 1
n       .fill 40
arr     .fill 41
        .fill 304
        .fill 290
        .fill 806
        .fill 271
        .fill 966
        .fill 734
        .fill 635
        .fill 718
        .fill 288
        .fill 31
        .fill 970
        .fill 821
        .fill 610
        .fill 419
        .fill 566
        .fill 341
        .fill 413
        .fill 724
        .fill 845
        .fill 146
        .fill 330
        .fill 299
        .fill 164
        .fill 343
        .fill 366
        .fill 170
        .fill 324
        .fill 485
        .fill 168
        .fill 448
        .fill 130
        .fill 653
        .fill 713
        .fill 248
        .fill 393
        .fill 885
        .fill 843
        .fill 666
        .fill 541
