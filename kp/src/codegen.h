// Курсовий проєкт "Системне програмування": транслятор з мови A01 у мову C.
// Автор: Антонишин Р. А., КІ-301, 2026.
// Генератор коду мовою C з абстрактного синтаксичного дерева.
#pragma once
#include <string>
#include "ast.h"

class CodeGen
{
public:
    // Повертає повний текст програми мовою C.
    std::string Generate(const Ast* program, const std::string& sourceName);

private:
    void Statement(const Ast* n, int indent);
    std::string Expr(const Ast* n);

    std::string out_;
};
