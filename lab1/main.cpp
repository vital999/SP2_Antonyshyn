// ЛР1, варіант 1: X = A2 + C1 - D2/2 + K, K = 0x1254021.
// Основний модуль: введення даних, обчислення виразу засобами C++,
// виклик асемблерної процедури calc і виведення результатів.
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <io.h>

extern "C" int calc(short a, char c, short d);  // модуль на асемблері
extern "C" int K = 0x1254021;                   // константа у спільній пам'яті

// Читає ціле в заданих межах; некоректне значення запитується повторно.
static int read_value(const char* name, int bytes, int lo, int hi)
{
    int value = 0;
    for (;;)
    {
        printf("%s (%d byte%s, %d..%d) = ", name, bytes, bytes > 1 ? "s" : "", lo, hi);
        int read = scanf_s("%d", &value);
        if (read == EOF)
            exit(1);
        if (read == 1 && value >= lo && value <= hi)
            break;
        if (read == 1 && !_isatty(_fileno(stdin)))
            printf("%d\n", value);
        printf("Value is out of range, try again.\n");
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
    }
    if (!_isatty(_fileno(stdin)))   // дані з файлу: повторити введене у виводі
        printf("%d\n", value);
    return value;
}

int main()
{
    printf("Platform: %s\n", sizeof(void*) == 8 ? "x64 (64-bit)" : "x86 (32-bit)");
    printf("X = A2 + C1 - D2/2 + K,  K = 0x%X (%d)\n\n", K, K);

    short a = (short)read_value("A", 2, SHRT_MIN, SHRT_MAX);
    char c = (char)read_value("C", 1, SCHAR_MIN, SCHAR_MAX);
    short d = (short)read_value("D", 2, SHRT_MIN, SHRT_MAX);

    int x = a + c - d / 2 + K;
    printf("\nResult of C++ expression: X = %d (0x%08X)\n", x, x);

    int res = calc(a, c, d);
    printf("Result of procedure calc: X = %d (0x%08X)\n", res, res);
    printf("%s\n", res == x ? "Results match." : "Results DIFFER!");
    return res == x ? 0 : 2;
}
