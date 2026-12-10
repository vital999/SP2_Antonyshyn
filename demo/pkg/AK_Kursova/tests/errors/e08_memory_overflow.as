; Помилка (program does not fit). Сума 30 елементів масиву (lw з індексним регістром, add, beq)
        lw   0 6 n          r6 = кількість елементів
        add  0 0 1          r1 = сума
        add  0 0 7          r7 = індекс
loop    beq  7 6 done
        lw   7 2 arr        r2 = arr[r7]
        add  1 2 1
        lw   0 3 one
        add  7 3 7          r7++
        beq  0 0 loop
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
extra   .fill 0
        .fill 1
        .fill 2
        .fill 3
        .fill 4
        .fill 5
        .fill 6
        .fill 7
        .fill 8
        .fill 9
        .fill 10
        .fill 11
        .fill 12
        .fill 13
        .fill 14
        .fill 15
        .fill 16
        .fill 17
        .fill 18
        .fill 19
        .fill 20
        .fill 21
        .fill 22
        .fill 23
        .fill 24
        .fill 25
        .fill 26
        .fill 27
        .fill 28
        .fill 29
        .fill 30
        .fill 31
        .fill 32
        .fill 33
        .fill 34
        .fill 35
        .fill 36
        .fill 37
        .fill 38
        .fill 39
        .fill 40
        .fill 41
        .fill 42
        .fill 43
        .fill 44
        .fill 45
        .fill 46
        .fill 47
        .fill 48
        .fill 49
        .fill 50
        .fill 51
        .fill 52
        .fill 53
        .fill 54
        .fill 55
        .fill 56
        .fill 57
        .fill 58
        .fill 59
