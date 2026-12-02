; ЛР1, варіант 1: X = A2 + C1 - D2/2 + K  (64-розрядна платформа, угода x64)
; int calc(short a, char c, short d): A -> CX, C -> DL, D -> R8W, результат -> EAX
printf proto c : vararg
EXTERN K : DWORD                    ; константа зі спільної пам'яті (глобальна змінна C++)

.data
msg db 'Output from asm module:   X = %d (0x%08X)', 10, 0

.code
calc PROC
    push rbx                        ; rbx - незмінний регістр; після push стек вирівняно на 16
    sub  rsp, 20h                   ; 32 байти тіньової області для параметрів printf

    movsx eax, cx                   ; eax = A (знакове розширення 16 -> 32)
    movsx r10d, dl                  ; r10d = C (8 -> 32)
    add  eax, r10d                  ; eax = A + C

    movsx r11d, r8w                 ; r11d = D
    mov  r9d, r11d
    shr  r9d, 31                    ; r9d = 1, якщо D < 0
    add  r11d, r9d                  ; корекція для округлення до нуля
    sar  r11d, 1                    ; r11d = D / 2 (зсув замість ділення)
    sub  eax, r11d                  ; eax = A + C - D/2

    add  eax, K                     ; eax = A + C - D/2 + K (адресація відносно RIP)

    mov  ebx, eax                   ; зберегти результат у незмінному регістрі
    lea  rcx, msg                   ; 1-й параметр printf - рядок формату
    mov  edx, eax                   ; 2-й параметр - X (десятково)
    mov  r8d, eax                   ; 3-й параметр - X (шістнадцятково)
    call printf

    mov  eax, ebx                   ; результат повертається в eax
    add  rsp, 20h                   ; викликаюча функція звільняє тіньову область
    pop  rbx
    ret
calc ENDP
END
