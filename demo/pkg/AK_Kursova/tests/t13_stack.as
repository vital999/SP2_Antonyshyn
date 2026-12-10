; Обернення масиву за допомогою стеку (push, pop)
        lw   0 6 n
        lw   0 4 one
        add  0 0 7
push1   beq  7 6 popst
        lw   7 2 arr
        push 2
        add  7 4 7
        beq  0 0 push1
popst   add  0 0 7
pop1    beq  7 6 done
        pop  2
        sw   7 2 arr
        add  7 4 7
        beq  0 0 pop1
done    lw   0 1 arr
        halt
one     .fill 1
n       .fill 32
arr     .fill 728
        .fill 837
        .fill 405
        .fill 815
        .fill 768
        .fill 759
        .fill 336
        .fill 413
        .fill 301
        .fill 548
        .fill 638
        .fill 187
        .fill 692
        .fill 59
        .fill 754
        .fill 17
        .fill 175
        .fill 568
        .fill 770
        .fill 521
        .fill 923
        .fill 749
        .fill 52
        .fill 632
        .fill 310
        .fill 589
        .fill 131
        .fill 771
        .fill 189
        .fill 186
        .fill 969
        .fill 633
