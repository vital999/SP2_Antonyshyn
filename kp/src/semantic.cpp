// Курсовий проєкт "Системне програмування": транслятор з мови A01 у мову C.
// Автор: Антонишин Р. А., КІ-301, 2026.
// Семантичний аналізатор: обхід АСД з перевіркою оголошень і використання змінних.
#include "semantic.h"

void Semantic::Check(const Ast* program)
{
    programName_ = program->name;
    const Ast* decl = program->children[0].get();

    // 1. Заповнення таблиці змінних з розділу var.
    for (const auto& v : decl->children)
    {
        if (v->name == programName_)
            errors_.push_back({v->line, v->column, "variable '" + v->name + "' has the same name as the program"});
        else if (vars_.count(v->name))
            errors_.push_back({v->line, v->column, "variable '" + v->name + "' is already declared in line " +
                               std::to_string(vars_[v->name].line)});
        else
            vars_[v->name].line = v->line;
    }

    // 2. Обхід тіла програми.
    Visit(program->children[1].get());

    // 3. Попередження про змінні, які оголошено, але не використано або не ініціалізовано.
    for (const auto& [name, info] : vars_)
    {
        if (!info.assigned && !info.used)
            warnings_.push_back({info.line, 0, "variable '" + name + "' is declared but never used"});
        else if (!info.assigned)
            warnings_.push_back({info.line, 0, "variable '" + name + "' is used but never assigned (its value is 0)"});
    }
}

void Semantic::UseVar(const Ast* var, bool assign)
{
    if (var->name == programName_)
    {
        errors_.push_back({var->line, var->column, "'" + var->name + "' is the program name, not a variable"});
        return;
    }
    auto it = vars_.find(var->name);
    if (it == vars_.end())
    {
        errors_.push_back({var->line, var->column, "undeclared variable '" + var->name + "'"});
        vars_[var->name].line = var->line;      // щоб не повторювати повідомлення
        vars_[var->name].assigned = vars_[var->name].used = true;
        return;
    }
    (assign ? it->second.assigned : it->second.used) = true;
}

void Semantic::Visit(const Ast* n)
{
    switch (n->kind)
    {
    case NodeKind::Assign:
        Visit(n->children[1].get());            // спершу вираз, потім змінна-приймач
        UseVar(n->children[0].get(), true);
        return;
    case NodeKind::Input:
        UseVar(n->children[0].get(), true);
        return;
    case NodeKind::Var:
        UseVar(n, false);
        return;
    case NodeKind::Binary:
        if ((n->op == "/" || n->op == "%") && n->children[1]->kind == NodeKind::Number &&
            n->children[1]->value == 0)
            errors_.push_back({n->line, n->column, "division by constant zero"});
        break;
    default:
        break;
    }
    for (const auto& c : n->children)
        Visit(c.get());
}
