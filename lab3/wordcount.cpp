// ЛР3, варіант 1: DLL-бібліотека з функцією підрахунку слів у рядку.
#define WORDCOUNT_EXPORTS
#include <windows.h>
#include "wordcount.h"

// Точка входу DLL: викликається під час завантаження і вивантаження бібліотеки.
BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID reserved)
{
    (void)module;
    (void)reason;
    (void)reserved;
    return TRUE;
}

static bool IsSeparator(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

extern "C" WORDCOUNT_API int __cdecl CountWords(const char* text)
{
    if (text == nullptr)
        return 0;

    int count = 0;
    bool insideWord = false;
    for (const char* p = text; *p != '\0'; ++p)
    {
        if (IsSeparator(*p))
        {
            insideWord = false;       // пробіл завершує слово
        }
        else if (!insideWord)
        {
            insideWord = true;        // перший символ нового слова
            ++count;
        }
    }
    return count;
}
