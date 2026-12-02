; ЛР1, варіант 1: X = A2 + C1 - D2/2 + K  (32-розрядна платформа, угода cdecl)
; int calc(short a, char c, short d) - параметри передаються через стек,
; кожен займає 4 байти, значення - у молодших байтах слота.
.686
.model flat, c
printf proto c : vararg
EXTERN K : DWORD                    ; константа зі спільної пам'яті (глобальна змінна C++)

.data
msg db 'Output from asm module:   X = %d (0x%08X)', 10, 0

.code
calc PROC
    push ebp
    mov  ebp, esp                   ; пролог: [ebp+8] = A, [ebp+12] = C, [ebp+16] = D
    push ebx                        ; ebx - незмінний регістр, зберігаємо

    movsx eax, word ptr [ebp+8]     ; eax = A (2 байти, знакове розширення)
    movsx ecx, byte ptr [ebp+12]    ; ecx = C (1 байт, знакове розширення)
    add  eax, ecx                   ; eax = A + C

    movsx edx, word ptr [ebp+16]    ; edx = D
    mov  ebx, edx
    shr  ebx, 31                    ; ebx = 1, якщо D < 0
    add  edx, ebx                   ; корекція: ділення з округленням до нуля, як у C
    sar  edx, 1                     ; edx = D / 2 (зсув замість ділення)
    sub  eax, edx                   ; eax = A + C - D/2

    add  eax, K                     ; eax = A + C - D/2 + K

    push eax                        ; зберегти результат на час виклику printf
    invoke printf, offset msg, eax, eax
    pop  eax                        ; результат повертається в eax

    pop  ebx
    pop  ebp                        ; епілог
    ret                             ; стек параметрів очищає викликаюча функція (cdecl)
calc ENDP
END
