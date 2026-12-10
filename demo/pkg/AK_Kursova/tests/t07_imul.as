; Скалярний добуток двох векторів зі знаком (imul)
        lw   0 6 n
        lw   0 4 one
        add  0 0 1
        add  0 0 7
loop    beq  7 6 done
        lw   7 2 va
        lw   7 3 vb
        imul 2 3 5
        add  1 5 1
        add  7 4 7
        beq  0 0 loop
done    halt
one     .fill 1
n       .fill 30
va      .fill 12
        .fill -34
        .fill -29
        .fill 28
        .fill 9
        .fill -5
        .fill 38
        .fill -27
        .fill 24
        .fill 35
        .fill -36
        .fill -11
        .fill -3
        .fill -24
        .fill 38
        .fill 18
        .fill 13
        .fill 11
        .fill 3
        .fill -37
        .fill 5
        .fill -26
        .fill -16
        .fill -14
        .fill 0
        .fill -23
        .fill 2
        .fill 33
        .fill -23
        .fill -35
vb      .fill -1
        .fill -37
        .fill -8
        .fill -11
        .fill 0
        .fill -6
        .fill -18
        .fill -33
        .fill -13
        .fill 21
        .fill -27
        .fill 21
        .fill -34
        .fill 25
        .fill 16
        .fill 24
        .fill -19
        .fill -1
        .fill 21
        .fill -15
        .fill -16
        .fill -28
        .fill 33
        .fill -12
        .fill -4
        .fill 39
        .fill 32
        .fill -12
        .fill 11
        .fill -38
