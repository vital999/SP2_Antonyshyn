// Курсовий проєкт "Системне програмування": транслятор з мови A01 у мову C.
// Автор: Антонишин Р. А., КІ-301, 2026.
// Інтерфейс командного рядка і керування етапами трансляції.
//
// Запуск: a01c <файл.a01> [--cc cl|gcc|none]
// Результати (поруч із вхідним файлом):
//   <ім'я>.lex - таблиця лексем;     <ім'я>.err - помилки або повідомлення про їх відсутність;
//   <ім'я>.ast - абстрактне синтаксичне дерево;   <ім'я>.c - програма мовою C;
//   <ім'я>.obj - об'єктний файл;    <ім'я>.exe - виконуваний файл.
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>
#include "codegen.h"
#include "lexer.h"
#include "parser.h"
#include "semantic.h"

namespace
{
std::string BaseName(const std::string& path)
{
    size_t dot = path.find_last_of('.');
    size_t slash = path.find_last_of("/\\");
    if (dot != std::string::npos && (slash == std::string::npos || dot > slash))
        return path.substr(0, dot);
    return path;
}

bool WriteFile(const std::string& path, const std::string& text)
{
    FILE* f = std::fopen(path.c_str(), "wb");
    if (!f)
        return false;
    std::fwrite(text.data(), 1, text.size(), f);
    std::fclose(f);
    return true;
}

// Таблиця лексем, ідентифікаторів і констант (формат файлу .lex).
std::string TokenTable(const Lexer& lexer, const std::string& path)
{
    std::string s = "TOKEN TABLE (" + path + ")\n";
    char buf[256];
    std::snprintf(buf, sizeof buf, "%4s %5s %4s  %-12s %4s  %-11s %s\n", "N", "Line", "Col", "Lexeme", "Code", "Class", "Value");
    s += buf;
    int n = 0;
    for (const Token& t : lexer.Tokens())
    {
        std::string value;
        if (t.type == TokenType::Number) value = std::to_string(t.value);
        else if (t.type == TokenType::Identifier) value = "id#" + std::to_string(t.value);
        std::snprintf(buf, sizeof buf, "%4d %5d %4d  %-12s %4d  %-11s %s\n", ++n, t.line, t.column,
                      t.type == TokenType::EndOfFile ? "<EOF>" : t.lexeme.c_str(),
                      static_cast<int>(t.type), TokenName(t.type), value.c_str());
        s += buf;
    }
    s += "\nIDENTIFIER TABLE\n";
    for (size_t i = 0; i < lexer.Identifiers().size(); ++i)
        s += "   " + std::to_string(i) + "  " + lexer.Identifiers()[i] + "\n";
    s += "\nCONSTANT TABLE\n";
    for (size_t i = 0; i < lexer.Constants().size(); ++i)
        s += "   " + std::to_string(i) + "  " + std::to_string(lexer.Constants()[i]) + "\n";
    return s;
}

std::string Format(const char* kind, const Diagnostic& d)
{
    std::string s = std::string(kind) + " (line " + std::to_string(d.line);
    if (d.column > 0)
        s += ", col " + std::to_string(d.column);
    return s + "): " + d.message;
}

int Fail(const std::string& errPath, const std::string& report, const char* stage, size_t count)
{
    WriteFile(errPath, report);
    std::fputs(report.c_str(), stdout);
    std::printf("Translation stopped at the %s stage: %zu error(s). See %s\n", stage, count, errPath.c_str());
    return 2;
}
}

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::printf("A01 translator (A01 -> C). Usage: a01c <file.a01> [--cc cl|gcc|none]\n");
        return 1;
    }
    std::string path = argv[1];
#ifdef _WIN32
    std::string cc = "cl";
#else
    std::string cc = "gcc";
#endif
    for (int i = 2; i + 1 < argc; ++i)
        if (std::string(argv[i]) == "--cc")
            cc = argv[i + 1];

    std::ifstream in(path, std::ios::binary);
    if (!in)
    {
        std::printf("Cannot open file %s\n", path.c_str());
        return 1;
    }
    std::stringstream ss;
    ss << in.rdbuf();
    std::string base = BaseName(path);
    std::string errPath = base + ".err";
    if (path.size() < 4 || path.substr(path.size() - 4) != ".a01")
        std::printf("Warning: the source file should have the extension .a01\n");

    std::printf("A01 translator: %s\n", path.c_str());

    // 1. Лексичний аналіз
    Lexer lexer(ss.str());
    lexer.Run();
    WriteFile(base + ".lex", TokenTable(lexer, path));
    std::printf("[1] Lexical analysis:  %zu tokens, %zu errors -> %s.lex\n",
                lexer.Tokens().size() - 1, lexer.Errors().size(), base.c_str());
    if (!lexer.Errors().empty())
    {
        std::string r;
        for (const LexError& e : lexer.Errors())
            r += Format("Lexical error", {e.line, e.column, e.message}) + "\n";
        return Fail(errPath, r, "lexical", lexer.Errors().size());
    }

    // 2. Синтаксичний аналіз
    Parser parser(lexer.Tokens());
    std::unique_ptr<Ast> ast = parser.Parse();
    std::printf("[2] Syntax analysis:   %zu errors\n", parser.Errors().size());
    if (!parser.Errors().empty() || !ast)
    {
        std::string r;
        for (const Diagnostic& d : parser.Errors())
            r += Format("Syntax error", d) + "\n";
        return Fail(errPath, r, "syntax", parser.Errors().size());
    }

    // 3. Семантичний аналіз
    Semantic sem;
    sem.Check(ast.get());
    std::printf("[3] Semantic analysis: %zu errors, %zu warnings\n", sem.Errors().size(), sem.Warnings().size());
    std::string warnings;
    for (const Diagnostic& d : sem.Warnings())
        warnings += Format("Warning", d) + "\n";
    if (!sem.Errors().empty())
    {
        std::string r;
        for (const Diagnostic& d : sem.Errors())
            r += Format("Semantic error", d) + "\n";
        return Fail(errPath, r + warnings, "semantic", sem.Errors().size());
    }
    WriteFile(errPath, "No lexical, syntax or semantic errors found.\n" + warnings);
    std::fputs(warnings.c_str(), stdout);

    std::string tree;
    DumpAst(ast.get(), tree);
    WriteFile(base + ".ast", tree);

    // 4. Генерація коду мовою C
    CodeGen gen;
    std::string slash = path.substr(path.find_last_of("/\\") + 1);
    WriteFile(base + ".c", gen.Generate(ast.get(), slash));
    std::printf("[4] Code generation:   %s.c, %s.ast\n", base.c_str(), base.c_str());

    // 5. Компіляція і компонування зовнішнім компілятором C
    if (cc == "none")
    {
        std::printf("[5] Compilation skipped (--cc none)\n");
        return 0;
    }
    std::string q = "\"";
    std::string compile, link;
    if (cc == "cl")
    {
        compile = "cl /nologo /W3 /c " + q + base + ".c" + q + " /Fo" + q + base + ".obj" + q + " > " + q + base + ".cc.log" + q;
        link = "link /nologo " + q + base + ".obj" + q + " /OUT:" + q + base + ".exe" + q + " >> " + q + base + ".cc.log" + q;
    }
    else
    {
        compile = cc + " -Wall -c " + q + base + ".c" + q + " -o " + q + base + ".obj" + q + " 2> " + q + base + ".cc.log" + q;
        link = cc + " " + q + base + ".obj" + q + " -o " + q + base + ".exe" + q + " 2>> " + q + base + ".cc.log" + q;
    }
    if (std::system(compile.c_str()) != 0)
    {
        std::printf("[5] Compilation failed, see %s.cc.log\n", base.c_str());
        return 3;
    }
    std::printf("[5] Compilation (%s):  %s.obj\n", cc.c_str(), base.c_str());
    if (std::system(link.c_str()) != 0)
    {
        std::printf("[6] Linking failed, see %s.cc.log\n", base.c_str());
        return 3;
    }
    std::printf("[6] Linking:           %s.exe\n", base.c_str());
    std::printf("Translation completed successfully.\n");
    return 0;
}
