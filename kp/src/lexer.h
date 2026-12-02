// Курсовий проєкт "Системне програмування": транслятор з мови A01 у мову C.
// Автор: Антонишин Р. А., КІ-301, 2026.
// Лексичний аналізатор на основі детермінованого скінченного автомата.
#pragma once
#include <string>
#include <vector>
#include <map>
#include "token.h"

struct LexError
{
    int line;
    int column;
    std::string message;
};

// Стани скінченного автомата (діаграма переходів - у звіті).
enum class LexState
{
    Start,          // S0: початок нової лексеми
    Word,           // S1: слово з малих літер (ключове слово)
    Ident,          // S2: ідентифікатор (перша велика літера)
    Number,         // S3: ціла константа
    Greater,        // S4: прочитано '>' (очікується друге '>')
    Excl,           // S5: прочитано '!' (очікується друге '!')
    Amp,            // S6: прочитано '&' (очікується друге '&')
    Bar,            // S7: прочитано '|' (очікується друге '|')
    Comment,        // S8: усередині коментаря { ... }
    Single,         // S9: однолітерна лексема + - * / % ( ) ; ,
    Error,          // S10: помилка
    Done            // S11: лексему розпізнано
};

class Lexer
{
public:
    explicit Lexer(const std::string& text);

    // Розбиває весь текст на лексеми; останньою додається EndOfFile.
    void Run();

    const std::vector<Token>& Tokens() const { return tokens_; }
    const std::vector<LexError>& Errors() const { return errors_; }
    const std::vector<std::string>& Identifiers() const { return identifiers_; }
    const std::vector<long long>& Constants() const { return constants_; }

private:
    Token NextToken();                  // моделювання автомата для однієї лексеми
    char Peek(int offset = 0) const;
    char Get();
    void Error(int line, int column, const std::string& message);
    int AddIdentifier(const std::string& name);
    void AddConstant(long long value);

    std::string text_;
    size_t pos_ = 0;
    int line_ = 1;
    int column_ = 1;

    std::vector<Token> tokens_;
    std::vector<LexError> errors_;
    std::vector<std::string> identifiers_;      // таблиця ідентифікаторів
    std::map<std::string, int> identIndex_;     // ім'я -> номер у таблиці
    std::vector<long long> constants_;          // таблиця констант
};

// Таблиця ключових слів: слово -> клас лексеми.
bool FindKeyword(const std::string& word, TokenType& type);
