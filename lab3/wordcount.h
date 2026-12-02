// ЛР3, варіант 1: інтерфейс DLL-бібліотеки підрахунку слів.
#pragma once

#ifdef WORDCOUNT_EXPORTS
#define WORDCOUNT_API __declspec(dllexport)   // під час збирання DLL - експорт
#else
#define WORDCOUNT_API __declspec(dllimport)   // у програмі - імпорт із DLL
#endif

// Повертає кількість слів у рядку ASCII; слова розділені одним або кількома пробілами.
extern "C" WORDCOUNT_API int __cdecl CountWords(const char* text);
