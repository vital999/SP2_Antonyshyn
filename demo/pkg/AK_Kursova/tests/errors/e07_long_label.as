; Помилка (invalid label). Сума 30 елементів масиву (lw з індексним регістром, add, beq)
        lw   0 6 n          r6 = кількість елементів
        add  0 0 1          r1 = сума
        add  0 0 7          r7 = індекс
mainloop    beq  7 6 done
        lw   7 2 arr        r2 = arr[r7]
        add  1 2 1
        lw   0 3 one
        add  7 3 7          r7++
        beq  0 0 mainloop
done    sw   0 1 res
        halt
one     .fill 1
n       .fill 45
res     .fill 0
arr     .fill 316
        .fill 782
        .fill 510
        .fill 609
        .fill 440
        .fill 834
        .fill -17
        .fill 868
        .fill 772
        .fill 21
        .fill -257
        .fill -2
        .fill 567
        .fill -232
        .fill -305
        .fill 413
        .fill 632
        .fill 794
        .fill 134
        .fill -430
        .fill 797
        .fill 863
        .fill -142
        .fill 91
        .fill 639
        .fill 154
        .fill 464
        .fill -51
        .fill 766
        .fill 437
        .fill -468
        .fill -465
        .fill -355
        .fill 418
        .fill 81
        .fill -102
        .fill 200
        .fill -167
        .fill 653
        .fill 720
        .fill 745
        .fill -452
        .fill 769
        .fill 148
        .fill -424
