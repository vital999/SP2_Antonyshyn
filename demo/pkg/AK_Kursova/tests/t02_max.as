; Найбільший елемент масиву без знака (jma)
        lw   0 6 n
        lw   0 4 one
        add  0 0 7
        lw   7 1 arr        r1 = arr[0]
loop    add  7 4 7
        beq  7 6 done
        lw   7 2 arr
        jma  1 2 loop       r1 > r2 - залишити
        add  2 0 1          r1 = r2
        beq  0 0 loop
done    sw   0 1 res
        halt
one     .fill 1
n       .fill 50
res     .fill 0
arr     .fill 2363
        .fill 11517
        .fill 5405
        .fill 12722
        .fill 2852
        .fill 1122
        .fill 14798
        .fill 23654
        .fill 9404
        .fill 24621
        .fill 12582
        .fill 25120
        .fill 3495
        .fill 22388
        .fill 126
        .fill 27929
        .fill 23156
        .fill 26413
        .fill 3537
        .fill 9308
        .fill 14111
        .fill 24600
        .fill 2792
        .fill 18626
        .fill 10092
        .fill 18759
        .fill 6706
        .fill 9172
        .fill 17280
        .fill 29604
        .fill 13737
        .fill 10148
        .fill 21365
        .fill 4746
        .fill 29305
        .fill 18949
        .fill 5109
        .fill 28353
        .fill 12958
        .fill 25280
        .fill 12431
        .fill 7840
        .fill 2238
        .fill 15170
        .fill 25546
        .fill 3520
        .fill 3766
        .fill 19630
        .fill 23792
        .fill 7176
