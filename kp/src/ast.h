// Курсовий проєкт "Системне програмування": транслятор з мови A01 у мову C.
// Автор: Антонишин Р. А., КІ-301, 2026.
// Абстрактне синтаксичне дерево (АСД) програми мовою A01.
#pragma once
#include <memory>
#include <string>
#include <vector>

// Вид вузла АСД.
enum class NodeKind
{
    Program,    // name = ім'я програми; children[0] = Decl, children[1] = Block
    Decl,       // children = Var (оголошені змінні)
    Block,      // children = оператори
    Assign,     // children[0] = Var, children[1] = вираз
    Input,      // children[0] = Var
    Output,     // children[0] = вираз
    If,         // children[0] = умова, [1] = then-оператор, [2] = else-оператор (необов'язково)
    Repeat,     // children[0..n-2] = оператори тіла, children[n-1] = умова
    Binary,     // op = '+', '-', '*', '/', '%', "eg", "ne", "lt", "gt", "&&", "||"
    Not,        // children[0] = операнд (логічне НЕ !!)
    Var,        // name = ім'я змінної
    Number      // value = значення константи
};

struct Ast
{
    NodeKind kind;
    std::string name;       // для Program і Var
    std::string op;         // для Binary
    long long value = 0;    // для Number
    int line = 0;           // рядок у вхідному файлі
    int column = 0;
    std::vector<std::unique_ptr<Ast>> children;

    Ast(NodeKind k, int l, int c) : kind(k), line(l), column(c) {}
    Ast* Add(std::unique_ptr<Ast> child)
    {
        children.push_back(std::move(child));
        return children.back().get();
    }
};

// Текстове зображення АСД (для файлу .ast).
void DumpAst(const Ast* node, std::string& out, int depth = 0);
