// Спільне для двох програм ЛР3: читання рядків з клавіатури.
#pragma once
#include <stdio.h>
#include <string.h>
#include <io.h>

// Читає рядок без символу кінця рядка; повертає false на кінці введення.
static bool ReadLine(char* buffer, int size)
{
    printf("\nEnter a line of text (empty line - exit): ");
    if (fgets(buffer, size, stdin) == nullptr)
        return false;
    buffer[strcspn(buffer, "\r\n")] = '\0';
    if (!_isatty(_fileno(stdin)))     // дані з файлу: повторити введене у виводі
        printf("%s\n", buffer);
    return buffer[0] != '\0';
}
