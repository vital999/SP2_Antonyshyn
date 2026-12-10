; 32-розрядне віднімання елементів масиву від числа 0x01000000 (sbb)
        lw   0 1 lo
        lw   0 2 hi
        lw   0 6 n
        lw   0 4 one
        add  0 0 7
loop    beq  7 6 done
        lw   7 3 arr
        add  0 0 5          CF = 0
        sbb  1 3 1          r1 -= r3, CF = позика
        sbb  2 0 2          r2 -= CF
        add  7 4 7
        beq  0 0 loop
done    halt
one     .fill 1
n       .fill 33
lo      .fill 0
hi      .fill 256
arr     .fill 1589
        .fill 2292
        .fill 2346
        .fill 2199
        .fill 2863
        .fill 825
        .fill 606
        .fill 522
        .fill 1684
        .fill 1962
        .fill 1424
        .fill 731
        .fill 1341
        .fill 510
        .fill 1602
        .fill 2202
        .fill 1591
        .fill 1403
        .fill 2952
        .fill 903
        .fill 1567
        .fill 1296
        .fill 2769
        .fill 388
        .fill 1242
        .fill 748
        .fill 259
        .fill 2294
        .fill 2886
        .fill 2831
        .fill 2142
        .fill 1286
        .fill 1142
