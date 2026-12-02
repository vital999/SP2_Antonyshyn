// Курсовий проєкт "Системне програмування": транслятор з мови A01 у мову C.
// Автор: Антонишин Р. А., КІ-301, 2026.
// Синтаксичний аналізатор: рекурсивний спуск, побудова АСД, відновлення після помилок.
#include "parser.h"

namespace
{
struct ParseFailure {};     // виняток для виходу з правила після помилки

std::string Describe(const Token& t)
{
    return t.type == TokenType::EndOfFile ? "end of file" : t.lexeme;
}

bool IsCompareOp(TokenType t)
{
    return t == TokenType::Eg || t == TokenType::Ne || t == TokenType::Lt || t == TokenType::Gt;
}
}

Parser::Parser(const std::vector<Token>& tokens) : tokens_(tokens)
{
    if (tokens_.empty() || tokens_.back().type != TokenType::EndOfFile)
    {
        Token eof;
        eof.type = TokenType::EndOfFile;
        tokens_.push_back(eof);
    }
}

void Parser::Fail(const std::string& message)
{
    errors_.push_back({Cur().line, Cur().column, message});
    throw ParseFailure{};
}

const Token& Parser::Advance()
{
    const Token& t = tokens_[pos_];
    if (pos_ + 1 < tokens_.size())
        ++pos_;
    return t;
}

const Token& Parser::Expect(TokenType t, const char* what)
{
    if (!Check(t))
        Fail(std::string(what) + " expected, found '" + Describe(Cur()) + "'");
    return Advance();
}

// Пропуск лексем до кінця поточного оператора (';' поглинається) або до end / until.
void Parser::Synchronize(TokenType stop)
{
    int depth = 0;
    while (!Check(TokenType::EndOfFile))
    {
        TokenType t = Cur().type;
        if (depth == 0 && t == TokenType::Semicolon) { ++pos_; return; }
        if (depth == 0 && (t == stop || t == TokenType::End || t == TokenType::Until)) return;
        if (t == TokenType::Begin || t == TokenType::Repeat) ++depth;
        if ((t == TokenType::End || t == TokenType::Until) && depth > 0) --depth;
        ++pos_;
    }
}

std::unique_ptr<Ast> Parser::Parse()
{
    try
    {
        return Program();
    }
    catch (const ParseFailure&)
    {
        return nullptr;     // помилка в заголовку програми
    }
}

// <програма> = 'program' <ідентифікатор> ';' <оголошення змінних> <блок>
std::unique_ptr<Ast> Parser::Program()
{
    const Token& kw = Expect(TokenType::Program, "'program'");
    auto n = std::make_unique<Ast>(NodeKind::Program, kw.line, kw.column);
    n->name = Expect(TokenType::Identifier, "program name").lexeme;
    Expect(TokenType::Semicolon, "';'");
    n->Add(Declaration());
    n->Add(Block());
    if (!Check(TokenType::EndOfFile))
        errors_.push_back({Cur().line, Cur().column, "text after the end of the program: '" + Describe(Cur()) + "'"});
    return n;
}

// <оголошення змінних> = 'var' [ 'int' <ідентифікатор> { ',' <ідентифікатор> } ] ';'
std::unique_ptr<Ast> Parser::Declaration()
{
    auto n = std::make_unique<Ast>(NodeKind::Decl, Cur().line, Cur().column);
    try
    {
        Expect(TokenType::Var, "'var'");
        if (Check(TokenType::Int))
        {
            Advance();
            do
            {
                const Token& id = Expect(TokenType::Identifier, "variable name");
                auto v = std::make_unique<Ast>(NodeKind::Var, id.line, id.column);
                v->name = id.lexeme;
                n->Add(std::move(v));
            } while (Check(TokenType::Comma) && (Advance(), true));
        }
        Expect(TokenType::Semicolon, "';' or ','");
    }
    catch (const ParseFailure&)
    {
        while (!Check(TokenType::Begin) && !Check(TokenType::EndOfFile))
            ++pos_;
    }
    return n;
}

// <блок> = 'begin' { <оператор> ';' } 'end'
std::unique_ptr<Ast> Parser::Block()
{
    const Token& kw = Expect(TokenType::Begin, "'begin'");
    auto n = std::make_unique<Ast>(NodeKind::Block, kw.line, kw.column);
    StatementList(n.get(), TokenType::End);
    Expect(TokenType::End, "'end'");
    return n;
}

void Parser::StatementList(Ast* parent, TokenType stop)
{
    while (!Check(stop) && !Check(TokenType::EndOfFile) && !Check(TokenType::End) && !Check(TokenType::Until))
    {
        try
        {
            auto s = Statement();
            Expect(TokenType::Semicolon, "';'");
            parent->Add(std::move(s));
        }
        catch (const ParseFailure&)
        {
            Synchronize(stop);
        }
    }
}

// <оператор> = <присвоєння> | <ввід> | <вивід> | <умовний оператор> | <цикл> | <блок>
std::unique_ptr<Ast> Parser::Statement()
{
    switch (Cur().type)
    {
    case TokenType::Identifier: return Assignment();
    case TokenType::Input: return InputStmt();
    case TokenType::Output: return OutputStmt();
    case TokenType::If: return IfStmt();
    case TokenType::Repeat: return RepeatStmt();
    case TokenType::Begin: return Block();
    default: Fail("statement expected, found '" + Describe(Cur()) + "'");
    }
}

// <присвоєння> = <ідентифікатор> '>>' <арифметичний вираз>
std::unique_ptr<Ast> Parser::Assignment()
{
    const Token& id = Advance();
    auto n = std::make_unique<Ast>(NodeKind::Assign, id.line, id.column);
    auto v = std::make_unique<Ast>(NodeKind::Var, id.line, id.column);
    v->name = id.lexeme;
    n->Add(std::move(v));
    Expect(TokenType::Assign, "'>>'");
    n->Add(ArithExpr());
    return n;
}

// <ввід> = 'input' <ідентифікатор>
std::unique_ptr<Ast> Parser::InputStmt()
{
    const Token& kw = Advance();
    auto n = std::make_unique<Ast>(NodeKind::Input, kw.line, kw.column);
    const Token& id = Expect(TokenType::Identifier, "variable name");
    auto v = std::make_unique<Ast>(NodeKind::Var, id.line, id.column);
    v->name = id.lexeme;
    n->Add(std::move(v));
    return n;
}

// <вивід> = 'output' <арифметичний вираз>
std::unique_ptr<Ast> Parser::OutputStmt()
{
    const Token& kw = Advance();
    auto n = std::make_unique<Ast>(NodeKind::Output, kw.line, kw.column);
    n->Add(ArithExpr());
    return n;
}

// <умовний оператор> = 'if' '(' <логічний вираз> ')' 'then' <оператор> [ 'else' <оператор> ]
std::unique_ptr<Ast> Parser::IfStmt()
{
    const Token& kw = Advance();
    auto n = std::make_unique<Ast>(NodeKind::If, kw.line, kw.column);
    Expect(TokenType::LParen, "'('");
    n->Add(LogicExpr());
    Expect(TokenType::RParen, "')'");
    Expect(TokenType::Then, "'then'");
    n->Add(Statement());
    if (Check(TokenType::Else))
    {
        Advance();
        n->Add(Statement());
    }
    return n;
}

// <цикл> = 'repeat' { <оператор> ';' } 'until' '(' <логічний вираз> ')'
std::unique_ptr<Ast> Parser::RepeatStmt()
{
    const Token& kw = Advance();
    auto n = std::make_unique<Ast>(NodeKind::Repeat, kw.line, kw.column);
    StatementList(n.get(), TokenType::Until);
    Expect(TokenType::Until, "'until'");
    Expect(TokenType::LParen, "'('");
    n->Add(LogicExpr());
    Expect(TokenType::RParen, "')'");
    return n;
}

std::unique_ptr<Ast> Parser::MakeBinary(const Token& op, std::unique_ptr<Ast> l, std::unique_ptr<Ast> r)
{
    auto n = std::make_unique<Ast>(NodeKind::Binary, op.line, op.column);
    n->op = op.lexeme;
    n->Add(std::move(l));
    n->Add(std::move(r));
    return n;
}

// <арифметичний вираз> = <доданок> { ( '+' | '-' ) <доданок> }  (ліва асоціативність)
std::unique_ptr<Ast> Parser::ArithExpr()
{
    auto left = Term();
    while (Check(TokenType::Plus) || Check(TokenType::Minus))
    {
        const Token& op = Advance();
        left = MakeBinary(op, std::move(left), Term());
    }
    return left;
}

// <доданок> = <множник> { ( '*' | '/' | '%' ) <множник> }
std::unique_ptr<Ast> Parser::Term()
{
    auto left = Factor();
    while (Check(TokenType::Mul) || Check(TokenType::Div) || Check(TokenType::Mod))
    {
        const Token& op = Advance();
        left = MakeBinary(op, std::move(left), Factor());
    }
    return left;
}

// <множник> = <ідентифікатор> | <число> | '(' <арифметичний вираз> ')'
std::unique_ptr<Ast> Parser::Factor()
{
    if (Check(TokenType::Identifier))
    {
        const Token& id = Advance();
        auto v = std::make_unique<Ast>(NodeKind::Var, id.line, id.column);
        v->name = id.lexeme;
        return v;
    }
    if (Check(TokenType::Number))
    {
        const Token& num = Advance();
        auto v = std::make_unique<Ast>(NodeKind::Number, num.line, num.column);
        v->value = num.value;
        return v;
    }
    if (Check(TokenType::LParen))
    {
        Advance();
        auto e = ArithExpr();
        Expect(TokenType::RParen, "')'");
        return e;
    }
    Fail("operand (variable, number or '(') expected, found '" + Describe(Cur()) + "'");
}

// <логічний вираз> = <вираз І> { '||' <вираз І> }
std::unique_ptr<Ast> Parser::LogicExpr()
{
    auto left = AndExpr();
    while (Check(TokenType::Or))
    {
        const Token& op = Advance();
        left = MakeBinary(op, std::move(left), AndExpr());
    }
    return left;
}

// <вираз І> = <порівняння> { '&&' <порівняння> }
std::unique_ptr<Ast> Parser::AndExpr()
{
    auto left = Comparison();
    while (Check(TokenType::And))
    {
        const Token& op = Advance();
        left = MakeBinary(op, std::move(left), Comparison());
    }
    return left;
}

// Перегляд уперед: дужки на поточній позиції містять логічний вираз, якщо всередині
// на верхньому рівні є операція порівняння або логічна операція.
bool Parser::ParenIsLogical() const
{
    int depth = 0;
    for (size_t i = pos_; i < tokens_.size(); ++i)
    {
        TokenType t = tokens_[i].type;
        if (t == TokenType::LParen) ++depth;
        else if (t == TokenType::RParen) { if (--depth == 0) return false; }
        else if (IsCompareOp(t) || t == TokenType::And || t == TokenType::Or || t == TokenType::Not) return true;
        else if (t == TokenType::Semicolon || t == TokenType::Then || t == TokenType::EndOfFile) return false;
    }
    return false;
}

// <порівняння> = '!!' '(' <логічний вираз> ')' | '(' <логічний вираз> ')' | <відношення>
std::unique_ptr<Ast> Parser::Comparison()
{
    if (Check(TokenType::Not))
    {
        const Token& op = Advance();
        auto n = std::make_unique<Ast>(NodeKind::Not, op.line, op.column);
        Expect(TokenType::LParen, "'(' after '!!'");
        n->Add(LogicExpr());
        Expect(TokenType::RParen, "')'");
        return n;
    }
    if (Check(TokenType::LParen) && ParenIsLogical())
    {
        Advance();
        auto e = LogicExpr();
        Expect(TokenType::RParen, "')'");
        return e;
    }
    return Relation();
}

// <відношення> = <арифметичний вираз> ( 'eg' | 'ne' | 'lt' | 'gt' ) <арифметичний вираз>
std::unique_ptr<Ast> Parser::Relation()
{
    auto left = ArithExpr();
    if (!IsCompareOp(Cur().type))
        Fail("comparison operation (eg, ne, lt, gt) expected, found '" + Describe(Cur()) + "'");
    const Token& op = Advance();
    return MakeBinary(op, std::move(left), ArithExpr());
}

void DumpAst(const Ast* n, std::string& out, int depth)
{
    std::string pad(depth * 2, ' ');
    switch (n->kind)
    {
    case NodeKind::Program: out += pad + "Program " + n->name + "\n"; break;
    case NodeKind::Decl: out += pad + "Declarations (int)\n"; break;
    case NodeKind::Block: out += pad + "Block\n"; break;
    case NodeKind::Assign: out += pad + "Assign >>\n"; break;
    case NodeKind::Input: out += pad + "Input\n"; break;
    case NodeKind::Output: out += pad + "Output\n"; break;
    case NodeKind::If: out += pad + (n->children.size() == 3 ? "If-Then-Else\n" : "If-Then\n"); break;
    case NodeKind::Repeat: out += pad + "Repeat-Until\n"; break;
    case NodeKind::Binary: out += pad + "Binary " + n->op + "\n"; break;
    case NodeKind::Not: out += pad + "Not !!\n"; break;
    case NodeKind::Var: out += pad + "Var " + n->name + "\n"; break;
    case NodeKind::Number: out += pad + "Number " + std::to_string(n->value) + "\n"; break;
    }
    for (const auto& c : n->children)
        DumpAst(c.get(), out, depth + 1);
}
