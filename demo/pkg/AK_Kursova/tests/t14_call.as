; Виклик підпрограми (jalr) для кожного елемента; адреса повернення в стеку
        lw   0 6 n
        lw   0 4 one
        add  0 0 1
        add  0 0 7
loop    beq  7 6 done
        lw   7 2 arr
        lw   0 5 sqadr
        jalr 5 3            виклик sq, r3 = адреса повернення
        add  1 2 1
        add  7 4 7
        beq  0 0 loop
done    halt
sq      push 3              зберегти адресу повернення
        imul 2 2 2          r2 = r2 * r2
        pop  3
        jalr 3 5            повернення
one     .fill 1
n       .fill 32
sqadr   .fill sq
arr     .fill 84
        .fill 107
        .fill 82
        .fill 118
        .fill 49
        .fill 54
        .fill 80
        .fill 94
        .fill 65
        .fill 101
        .fill 27
        .fill 68
        .fill 31
        .fill 62
        .fill 29
        .fill 60
        .fill 40
        .fill 45
        .fill 64
        .fill 79
        .fill 77
        .fill 9
        .fill 20
        .fill 118
        .fill 38
        .fill 33
        .fill 93
        .fill 1
        .fill 75
        .fill 33
        .fill 12
        .fill 97
