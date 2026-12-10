; Сортування 14 чисел методом бульбашки (jma, lw/sw з індексом)
        lw   0 4 one
        lw   0 6 n
        dec  6              r6 = n - 1
outer   beq  6 0 done
        add  0 0 7          i = 0
inner   beq  7 6 endin
        lw   7 2 arr
        lw   7 3 arr1       arr1 = arr + 1
        jma  3 2 noswap     arr[i+1] > arr[i]
        beq  2 3 noswap
        sw   7 3 arr
        sw   7 2 arr1
noswap  add  7 4 7
        beq  0 0 inner
endin   dec  6
        beq  0 0 outer
done    lw   0 1 arr
        halt
one     .fill 1
n       .fill 14
arr     .fill 1677
arr1    .fill 21252
        .fill 8984
        .fill 11022
        .fill 18741
        .fill 1499
        .fill 26723
        .fill 29398
        .fill 2969
        .fill 22354
        .fill 771
        .fill 7711
        .fill 12216
        .fill 2719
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
