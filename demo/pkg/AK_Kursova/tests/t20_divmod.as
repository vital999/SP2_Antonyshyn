; Частка і залишок для дев'яти пар (div, imul, nand)
        lw   0 4 one
        lw   0 6 n
        add  0 0 7
loop    beq  7 6 done
        lw   7 2 dvd
        lw   7 3 dvs
        div  2 3 5          q
        sw   7 5 quo
        imul 5 3 5          q * d
        nand 5 5 5
        add  5 4 5          -(q * d)
        add  2 5 5          r = a - q*d
        sw   7 5 rem
        add  7 4 7
        beq  0 0 loop
done    halt
one     .fill 1
n       .fill 17
dvd     .fill 21481
        .fill 10944
        .fill 35668
        .fill 51729
        .fill 18464
        .fill 33813
        .fill 19713
        .fill 59281
        .fill 31301
        .fill 43432
        .fill 16059
        .fill 57248
        .fill 54678
        .fill 29743
        .fill 48214
        .fill 47064
        .fill 58208
dvs     .fill 95
        .fill 74
        .fill 80
        .fill 48
        .fill 40
        .fill 55
        .fill 7
        .fill 56
        .fill 54
        .fill 60
        .fill 58
        .fill 24
        .fill 81
        .fill 61
        .fill 98
        .fill 45
        .fill 44
quo     .fill 0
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
rem     .fill 0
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
