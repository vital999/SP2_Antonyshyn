// Системне програмування, ч.2. ЛР5: синтаксичний аналізатор мови A01.
// Автор: Антонишин Р. А., КІ-301, 2026.
// Запуск: lab5 <файл.a01>. Створює <файл>.err (помилки) і <файл>.tree (дерево розбору).
// Лексичний аналіз виконує модуль з ЛР4 (lab4/lexer.cpp).
#include <cstdio>
#include <fstream>
#include <sstream>
#include "lexer.h"
#include "parser.h"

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
        std::printf("Usage: lab5 <file.a01>\n");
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
    std::string base = BaseName(path);
    FILE* err = std::fopen((base + ".err").c_str(), "w");
    if (!err)
        return 1;

    std::printf("Syntax analysis of %s\n", path.c_str());

    Lexer lexer(ss.str());
    lexer.Run();
    if (!lexer.Errors().empty())
    {
        for (const LexError& e : lexer.Errors())
        {
            std::fprintf(err, "Lexical error (line %d, col %d): %s\n", e.line, e.column, e.message.c_str());
            std::printf("  Lexical error (line %d, col %d): %s\n", e.line, e.column, e.message.c_str());
        }
        std::fprintf(err, "Syntax analysis was not performed.\n");
        std::printf("%zu lexical error(s), syntax analysis was not performed.\n", lexer.Errors().size());
        std::fclose(err);
        return 2;
    }
    std::fprintf(err, "No lexical errors found.\n");

    Parser parser(lexer.Tokens());
    std::unique_ptr<Node> tree = parser.Parse();

    if (parser.Errors().empty())
    {
        std::fprintf(err, "No syntax errors found. The program is syntactically correct.\n");
        std::printf("No syntax errors found. The program is syntactically correct.\n");
        std::string text;
        PrintTree(tree.get(), text);
        if (FILE* tf = std::fopen((base + ".tree").c_str(), "w"))
        {
            std::fputs(text.c_str(), tf);
            std::fclose(tf);
        }
        std::printf("Parse tree: %s.tree\n", base.c_str());
    }
    else
    {
        for (const SyntaxError& e : parser.Errors())
        {
            std::fprintf(err, "Syntax error (line %d, col %d): %s\n", e.line, e.column, e.message.c_str());
            std::printf("  Syntax error (line %d, col %d): %s\n", e.line, e.column, e.message.c_str());
        }
        std::fprintf(err, "Syntax errors: %zu\n", parser.Errors().size());
        std::printf("Syntax errors: %zu\n", parser.Errors().size());
    }
    std::fclose(err);
    return parser.Errors().empty() ? 0 : 3;
}
