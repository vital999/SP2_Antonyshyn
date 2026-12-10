; НСД чотирьох пар чисел алгоритмом Евкліда з відніманням (sbb, jma)
        lw   0 6 n
        lw   0 4 one
        add  0 0 1          сума НСД
        add  0 0 7
outer   beq  7 6 done
        lw   7 2 pa
        lw   7 3 pb
gcd     beq  2 3 found
        jma  2 3 agt
        add  0 0 5          CF = 0
        sbb  3 2 3          b = b - a
        beq  0 0 gcd
agt     add  0 0 5
        sbb  2 3 2          a = a - b
        beq  0 0 gcd
found   add  1 2 1
        add  7 4 7
        beq  0 0 outer
done    halt
one     .fill 1
n       .fill 4
pa      .fill 7337
        .fill 2604
        .fill 5670
        .fill 3665
pb      .fill 3559
        .fill 7253
        .fill 610
        .fill 5030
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
