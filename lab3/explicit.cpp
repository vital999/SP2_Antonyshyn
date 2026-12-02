// ЛР3: явне зв'язування - програма сама завантажує DLL (LoadLibrary),
// отримує адресу функції (GetProcAddress) і вивантажує бібліотеку (FreeLibrary).
#include <windows.h>
#include "common.h"

typedef int(__cdecl* CountWordsFunc)(const char* text);

int main()
{
    printf("Explicit linking: wordcount.dll is loaded with LoadLibrary at run time\n");

    HMODULE library = LoadLibraryA("wordcount.dll");
    if (library == nullptr)
    {
        printf("LoadLibrary failed, error %lu\n", GetLastError());
        return 1;
    }

    CountWordsFunc countWords = (CountWordsFunc)GetProcAddress(library, "CountWords");
    if (countWords == nullptr)
    {
        printf("GetProcAddress failed, error %lu\n", GetLastError());
        FreeLibrary(library);
        return 1;
    }
    printf("wordcount.dll loaded at %p, CountWords at %p\n", (void*)library, (void*)countWords);

    char line[1024];
    while (ReadLine(line, sizeof(line)))
    {
        int words = countWords(line);       // виклик через вказівник на функцію
        printf("Number of words: %d\n", words);
    }

    FreeLibrary(library);
    printf("\nwordcount.dll unloaded\n");
    return 0;
}
