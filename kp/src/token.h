// Курсовий проєкт "Системне програмування": транслятор з мови A01 у мову C.
// Автор: Антонишин Р. А., КІ-301, 2026.
// Лексичні класи мови A01 і структура лексеми.
#pragma once
#include <string>

// Код лексеми - порядковий номер класу в цьому переліку.
enum class TokenType
{
    // ключові слова
    Program, Var, Begin, End, Int, Input, Output,
    If, Then, Else, Repeat, Until,
    // операції порівняння (записуються словами)
    Eg, Ne, Lt, Gt,
    // присвоєння і арифметичні операції
    Assign,             // >>
    Plus, Minus, Mul, Div, Mod,
    // логічні операції
    Not,                // !!
    And,                // &&
    Or,                 // ||
    // роздільники
    LParen, RParen, Semicolon, Comma,
    // нескінченні класи
    Identifier, Number,
    // службові
    Unknown,            // помилкова лексема
    EndOfFile
};

struct Token
{
    TokenType type = TokenType::Unknown;
    std::string lexeme;     // текст лексеми
    int line = 0;           // рядок у вхідному файлі (з 1)
    int column = 0;         // позиція в рядку (з 1)
    long long value = 0;    // для числа - значення, для ідентифікатора - індекс у таблиці
};

const char* TokenName(TokenType type);      // назва класу, наприклад "Identifier"
const char* TokenGroup(TokenType type);     // група класу, наприклад "ключові слова"
