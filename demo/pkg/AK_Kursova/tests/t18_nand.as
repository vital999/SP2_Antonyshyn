; Операція OR, побудована з nand: a | b = nand(~a, ~b); XOR-згортка результатів
        lw   0 6 n
        lw   0 4 one
        add  0 0 1
        add  0 0 7
loop    beq  7 6 done
        lw   7 2 la
        lw   7 3 lb
        nand 2 2 2          ~a
        nand 3 3 3          ~b
        nand 2 3 5          a | b
        xor  1 5 1
        add  7 4 7
        beq  0 0 loop
done    halt
one     .fill 1
n       .fill 24
la      .fill 35382
        .fill 18851
        .fill 19655
        .fill 1441
        .fill 60727
        .fill 18021
        .fill 51399
        .fill 33384
        .fill 21005
        .fill 3823
        .fill 50393
        .fill 20045
        .fill 28749
        .fill 26832
        .fill 3698
        .fill 61580
        .fill 3181
        .fill 1998
        .fill 50757
        .fill 21229
        .fill 1392
        .fill 28110
        .fill 64897
        .fill 17078
lb      .fill 7361
        .fill 12099
        .fill 25574
        .fill 54136
        .fill 25164
        .fill 38670
        .fill 48084
        .fill 9332
        .fill 23106
        .fill 21891
        .fill 22094
        .fill 65298
        .fill 37596
        .fill 54016
        .fill 37455
        .fill 26949
        .fill 17665
        .fill 19257
        .fill 9773
        .fill 4497
        .fill 29639
        .fill 62819
        .fill 18548
        .fill 34811
