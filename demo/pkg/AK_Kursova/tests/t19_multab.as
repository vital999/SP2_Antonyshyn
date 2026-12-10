; Добутки восьми пар чисел методом зсуву і додавання (and, add, jma)
        lw   0 7 zero
outer   lw   0 6 n
        beq  7 6 done
        lw   7 3 ma
        lw   7 5 mb
        add  0 0 1
        lw   0 6 one        маска
loop    jma  6 5 store
        and  5 6 2
        beq  2 0 skip
        add  1 3 1
skip    add  3 3 3
        add  6 6 6
        beq  0 0 loop
store   sw   7 1 prod
        lw   0 2 one
        add  7 2 7
        beq  0 0 outer
done    halt
zero    .fill 0
one     .fill 1
n       .fill 8
ma      .fill 208
        .fill 152
        .fill 143
        .fill 80
        .fill 62
        .fill 91
        .fill 12
        .fill 135
mb      .fill 227
        .fill 177
        .fill 7
        .fill 11
        .fill 220
        .fill 7
        .fill 171
        .fill 112
prod    .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
        .fill 0
pad     .fill 0
        .fill 0
        .fill 0
        .fill 0
