; Контрольна сума XOR усіх елементів
        lw   0 6 n
        lw   0 4 one
        add  0 0 1
        add  0 0 7
loop    beq  7 6 done
        lw   7 2 arr
        xor  1 2 1
        add  7 4 7
        beq  0 0 loop
done    sw   0 1 res
        halt
one     .fill 1
n       .fill 40
res     .fill 0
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
