// Курсовий проєкт "Системне програмування": транслятор з мови A01 у мову C.
// Автор: Антонишин Р. А., КІ-301, 2026.
// Семантичний аналізатор: таблиця змінних і перевірка правил використання ідентифікаторів.
#pragma once
#include <map>
#include <string>
#include <vector>
#include "ast.h"
#include "parser.h"

struct VarInfo
{
    int line = 0;           // рядок оголошення
    bool assigned = false;  // змінній присвоюється значення (>> або input)
    bool used = false;      // значення змінної використовується у виразах
};

class Semantic
{
public:
    void Check(const Ast* program);
    const std::vector<Diagnostic>& Errors() const { return errors_; }
    const std::vector<Diagnostic>& Warnings() const { return warnings_; }
    const std::map<std::string, VarInfo>& Variables() const { return vars_; }

private:
    void Visit(const Ast* node);
    void UseVar(const Ast* var, bool assign);

    std::string programName_;
    std::map<std::string, VarInfo> vars_;      // таблиця змінних
    std::vector<Diagnostic> errors_;
    std::vector<Diagnostic> warnings_;
};
