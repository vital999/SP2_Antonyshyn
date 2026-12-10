; Множення елементів масиву на 8 зсувом (shl 3) з записом на місце і сума
        lw   0 6 n
        lw   0 4 one
        lw   0 5 three      величина зсуву
        add  0 0 7
        add  0 0 1          сума
loop    beq  7 6 done
        lw   7 2 arr
        shl  2 5 2          r2 = arr[i] << 3
        sw   7 2 arr
        add  1 2 1
        add  7 4 7
        beq  0 0 loop
done    halt
one     .fill 1
three   .fill 3
n       .fill 40
arr     .fill 3441
        .fill 431
        .fill 2741
        .fill 2472
        .fill 241
        .fill 550
        .fill 3301
        .fill 3758
        .fill 113
        .fill 2308
        .fill 1697
        .fill 2199
        .fill 3432
        .fill 993
        .fill 2251
        .fill 1149
        .fill 3722
        .fill 1773
        .fill 2090
        .fill 3067
        .fill 3166
        .fill 1474
        .fill 1625
        .fill 909
        .fill 1399
        .fill 2158
        .fill 2611
        .fill 590
        .fill 1966
        .fill 3809
        .fill 1445
        .fill 2056
        .fill 3236
        .fill 3480
        .fill 1613
        .fill 3146
        .fill 3857
        .fill 389
        .fill 2106
        .fill 1894
