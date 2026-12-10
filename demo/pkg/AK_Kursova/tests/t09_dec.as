; Вкладені цикли зворотного відліку (dec), підрахунок ітерацій
        lw   0 5 outer
        add  0 0 1
l1      beq  5 0 done
        lw   0 6 inner
l2      beq  6 0 n1
        lw   0 4 one
        add  1 4 1
        dec  6
        beq  0 0 l2
n1      dec  5
        beq  0 0 l1
done    halt
one     .fill 1
outer   .fill 7
inner   .fill 9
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
