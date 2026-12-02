// Системне програмування, ч.2. ЛР4: лексичний аналізатор мови A01.
// Автор: Антонишин Р. А., КІ-301, 2026.
// Запуск: lab4 <файл.a01>. Створює <файл>.lex (таблиця лексем) і <файл>.err (помилки).
#include <cstdio>
#include <fstream>
#include <sstream>
#include <iostream>
#include "lexer.h"

static std::string BaseName(const std::string& path)
{
    size_t dot = path.find_last_of('.');
    size_t slash = path.find_last_of("/\\");
    if (dot != std::string::npos && (slash == std::string::npos || dot > slash))
        return path.substr(0, dot);
    return path;
}

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::printf("Usage: lab4 <file.a01>\n");
        return 1;
    }
    std::string path = argv[1];
    std::ifstream in(path, std::ios::binary);
    if (!in)
    {
        std::printf("Cannot open file %s\n", path.c_str());
        return 1;
    }
    std::stringstream ss;
    ss << in.rdbuf();

    Lexer lexer(ss.str());
    lexer.Run();

    std::string base = BaseName(path);
    FILE* lex = std::fopen((base + ".lex").c_str(), "w");
    FILE* err = std::fopen((base + ".err").c_str(), "w");
    if (!lex || !err)
    {
        std::printf("Cannot create output files\n");
        return 1;
    }

    // Таблиця лексем
    std::fprintf(lex, "TOKEN TABLE (%s)\n", path.c_str());
    std::fprintf(lex, "%4s %5s %4s  %-12s %4s  %-11s %s\n", "N", "Line", "Col", "Lexeme", "Code", "Class", "Value");
    int n = 0;
    for (const Token& t : lexer.Tokens())
    {
        std::string value;
        if (t.type == TokenType::Number) value = std::to_string(t.value);
        else if (t.type == TokenType::Identifier) value = "id#" + std::to_string(t.value);
        std::fprintf(lex, "%4d %5d %4d  %-12s %4d  %-11s %s\n", ++n, t.line, t.column,
                     t.type == TokenType::EndOfFile ? "<EOF>" : t.lexeme.c_str(),
                     static_cast<int>(t.type), TokenName(t.type), value.c_str());
    }
    std::fprintf(lex, "\nIDENTIFIER TABLE\n");
    for (size_t i = 0; i < lexer.Identifiers().size(); ++i)
        std::fprintf(lex, "%4zu  %s\n", i, lexer.Identifiers()[i].c_str());
    std::fprintf(lex, "\nCONSTANT TABLE\n");
    for (size_t i = 0; i < lexer.Constants().size(); ++i)
        std::fprintf(lex, "%4zu  %lld\n", i, lexer.Constants()[i]);

    // Помилки
    if (lexer.Errors().empty())
        std::fprintf(err, "No lexical errors found.\n");
    for (const LexError& e : lexer.Errors())
        std::fprintf(err, "Lexical error (line %d, col %d): %s\n", e.line, e.column, e.message.c_str());
    std::fclose(lex);
    std::fclose(err);

    std::printf("Lexical analysis of %s\n", path.c_str());
    std::printf("Tokens: %zu, identifiers: %zu, constants: %zu, errors: %zu\n",
                lexer.Tokens().size() - 1, lexer.Identifiers().size(),
                lexer.Constants().size(), lexer.Errors().size());
    for (const LexError& e : lexer.Errors())
        std::printf("  line %d, col %d: %s\n", e.line, e.column, e.message.c_str());
    std::printf("Output: %s.lex, %s.err\n", base.c_str(), base.c_str());
    return lexer.Errors().empty() ? 0 : 2;
}
