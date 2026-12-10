; Сума десяткових цифр шести чисел (div, imul - залишок)
        lw   0 6 n
        lw   0 4 one
        lw   0 5 ten
        add  0 0 1          сума цифр
        add  0 0 7
outer   beq  7 6 done
        lw   7 2 nums
inner   beq  2 0 next
        div  2 5 3          r3 = r2 / 10
        push 3
        imul 3 5 3          r3 = (r2/10)*10
        nand 3 3 3          r3 = ~r3
        add  3 4 3          r3 = -r3
        add  2 3 3          r3 = r2 mod 10
        add  1 3 1
        pop  2              r2 = r2 / 10
        beq  0 0 inner
next    add  7 4 7
        beq  0 0 outer
done    halt
one     .fill 1
ten     .fill 10
n       .fill 6
nums    .fill 58928
        .fill 25427
        .fill 53764
        .fill 45095
        .fill 55227
        .fill 36290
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
