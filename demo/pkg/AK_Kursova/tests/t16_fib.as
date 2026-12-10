; 30 чисел Фібоначчі з 32-розрядною арифметикою (add + adc), запис молодших слів
        add  0 0 1          F(k) молодше
        add  0 0 2          F(k) старше
        lw   0 3 one        F(k+1) молодше
        add  0 0 4          F(k+1) старше
        lw   0 6 n
        add  0 0 7
loop    beq  7 6 done
        sw   7 1 tab
        add  1 3 5          F(k+2) = F(k) + F(k+1)
        push 5
        adc  2 4 5
        add  3 0 1          F(k) = F(k+1)
        add  4 0 2
        add  5 0 4          старше слово F(k+2)
        pop  3              молодше слово F(k+2)
        lw   0 5 one
        add  7 5 7
        beq  0 0 loop
done    halt
one     .fill 1
n       .fill 30
tab     .fill 0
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
