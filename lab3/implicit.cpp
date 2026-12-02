// ЛР3: неявне зв'язування - DLL підключається через бібліотеку імпорту wordcount.lib
// і завантажується системою під час запуску програми.
#include "wordcount.h"
#include "common.h"

int main()
{
    printf("Implicit linking: CountWords is imported from wordcount.dll via wordcount.lib\n");
    char line[1024];
    while (ReadLine(line, sizeof(line)))
    {
        int words = CountWords(line);       // звичайний виклик імпортованої функції
        printf("Number of words: %d\n", words);
    }
    return 0;
}
