; 32-розрядна сума беззнакових 16-розрядних чисел (add + adc)
        lw   0 6 n
        lw   0 4 one
        add  0 0 1          молодше слово
        add  0 0 2          старше слово
        add  0 0 7
loop    beq  7 6 done
        lw   7 3 arr
        add  1 3 1          CF = перенос
        adc  2 0 2          r2 += CF
        add  7 4 7
        beq  0 0 loop
done    halt
one     .fill 1
n       .fill 45
arr     .fill 62885
        .fill 59546
        .fill 52933
        .fill 29496
        .fill 21734
        .fill 27303
        .fill 53830
        .fill 51748
        .fill 60148
        .fill 38992
        .fill 21596
        .fill 40118
        .fill 52449
        .fill 39927
        .fill 57398
        .fill 41370
        .fill 36936
        .fill 57487
        .fill 26005
        .fill 59533
        .fill 31765
        .fill 62907
        .fill 31389
        .fill 41229
        .fill 40794
        .fill 47740
        .fill 40889
        .fill 56329
        .fill 58590
        .fill 52084
        .fill 21014
        .fill 59087
        .fill 51820
        .fill 58217
        .fill 23340
        .fill 23377
        .fill 63016
        .fill 31449
        .fill 54911
        .fill 47793
        .fill 52625
        .fill 31240
        .fill 33641
        .fill 33662
        .fill 60531
