// Системне програмування, ч.2. ЛР5: синтаксичний аналізатор мови A01.
// Автор: Антонишин Р. А., КІ-301, 2026.
// Реалізація рекурсивного спуску. Кожна функція відповідає одному правилу граматики (див. звіт).
#include "parser.h"

namespace
{
struct ParseFailure {};     // виняток для виходу з правила після помилки

const char* Describe(const Token& t)
{
    return t.type == TokenType::EndOfFile ? "end of file" : t.lexeme.c_str();
}

bool IsCompareOp(TokenType t)
{
    return t == TokenType::Eg || t == TokenType::Ne || t == TokenType::Lt || t == TokenType::Gt;
}

// Нетермінал з одним дочірнім вузлом не додає інформації - замість нього повертається дочірній.
std::unique_ptr<Node> Collapse(std::unique_ptr<Node> n)
{
    if (n->children.size() == 1)
        return std::move(n->children[0]);
    return n;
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

std::unique_ptr<Node> Parser::Leaf()
{
    auto n = std::make_unique<Node>(Cur().lexeme);
    if (pos_ + 1 < tokens_.size())
        ++pos_;
    return n;
}

std::unique_ptr<Node> Parser::Expect(TokenType t, const char* what)
{
    if (!Check(t))
        Fail(std::string(what) + " expected, found '" + Describe(Cur()) + "'");
    return Leaf();
}

// Пропуск лексем до кінця поточного оператора: ';' (поглинається) або end / until / кінець файлу.
void Parser::Synchronize(TokenType stop)
{
    int depth = 0;      // вкладені begin..end та repeat..until пропускаються цілком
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

std::unique_ptr<Node> Parser::Parse()
{
    try
    {
        return Program();
    }
    catch (const ParseFailure&)
    {
        return std::make_unique<Node>("<program>");     // помилка в заголовку програми
    }
}

// <програма> = 'program' <ідентифікатор> ';' <оголошення змінних> <блок>
std::unique_ptr<Node> Parser::Program()
{
    auto n = std::make_unique<Node>("<program>");
    n->Add(Expect(TokenType::Program, "'program'"));
    n->Add(Expect(TokenType::Identifier, "program name"));
    n->Add(Expect(TokenType::Semicolon, "';'"));
    n->Add(Declaration());
    n->Add(Block());
    if (!Check(TokenType::EndOfFile))
    {
        errors_.push_back({Cur().line, Cur().column,
                           std::string("text after the end of the program: '") + Describe(Cur()) + "'"});
    }
    return n;
}

// <оголошення змінних> = 'var' [ 'int' <ідентифікатор> { ',' <ідентифікатор> } ] ';'
std::unique_ptr<Node> Parser::Declaration()
{
    auto n = std::make_unique<Node>("<declaration>");
    try
    {
        n->Add(Expect(TokenType::Var, "'var'"));
        if (Check(TokenType::Int))
        {
            n->Add(Leaf());
            auto list = std::make_unique<Node>("<variable-list>");
            list->Add(Expect(TokenType::Identifier, "variable name"));
            while (Check(TokenType::Comma))
            {
                list->Add(Leaf());
                list->Add(Expect(TokenType::Identifier, "variable name"));
            }
            n->Add(std::move(list));
        }
        n->Add(Expect(TokenType::Semicolon, "';' or ','"));
    }
    catch (const ParseFailure&)
    {
        while (!Check(TokenType::Begin) && !Check(TokenType::EndOfFile))
            ++pos_;                                     // до початку тіла програми
    }
    return n;
}

// <блок> = 'begin' { <оператор> ';' } 'end'
std::unique_ptr<Node> Parser::Block()
{
    auto n = std::make_unique<Node>("<block>");
    n->Add(Expect(TokenType::Begin, "'begin'"));
    StatementList(n.get(), TokenType::End);
    n->Add(Expect(TokenType::End, "'end'"));
    return n;
}

void Parser::StatementList(Node* parent, TokenType stop)
{
    while (!Check(stop) && !Check(TokenType::EndOfFile))
    {
        // У блоці begin..end не може трапитися until, а в repeat..until - end.
        if (Check(TokenType::End) || Check(TokenType::Until))
            break;
        try
        {
            parent->Add(Statement());
            parent->Add(Expect(TokenType::Semicolon, "';'"));
        }
        catch (const ParseFailure&)
        {
            Synchronize(stop);
        }
    }
}

// <оператор> = <присвоєння> | <ввід> | <вивід> | <умовний оператор> | <цикл> | <блок>
std::unique_ptr<Node> Parser::Statement()
{
    switch (Cur().type)
    {
    case TokenType::Identifier: return Assignment();
    case TokenType::Input: return InputStmt();
    case TokenType::Output: return OutputStmt();
    case TokenType::If: return IfStmt();
    case TokenType::Repeat: return RepeatStmt();
    case TokenType::Begin: return Block();
    default:
        Fail(std::string("statement expected, found '") + Describe(Cur()) + "'");
    }
}

// <присвоєння> = <ідентифікатор> '>>' <арифметичний вираз>
std::unique_ptr<Node> Parser::Assignment()
{
    auto n = std::make_unique<Node>("<assignment>");
    n->Add(Leaf());
    n->Add(Expect(TokenType::Assign, "'>>'"));
    n->Add(ArithExpr());
    return n;
}

// <ввід> = 'input' <ідентифікатор>
std::unique_ptr<Node> Parser::InputStmt()
{
    auto n = std::make_unique<Node>("<input>");
    n->Add(Leaf());
    n->Add(Expect(TokenType::Identifier, "variable name"));
    return n;
}

// <вивід> = 'output' <арифметичний вираз>
std::unique_ptr<Node> Parser::OutputStmt()
{
    auto n = std::make_unique<Node>("<output>");
    n->Add(Leaf());
    n->Add(ArithExpr());
    return n;
}

// <умовний оператор> = 'if' '(' <логічний вираз> ')' 'then' <оператор> [ 'else' <оператор> ]
std::unique_ptr<Node> Parser::IfStmt()
{
    auto n = std::make_unique<Node>("<if>");
    n->Add(Leaf());
    n->Add(Expect(TokenType::LParen, "'('"));
    n->Add(LogicExpr());
    n->Add(Expect(TokenType::RParen, "')'"));
    n->Add(Expect(TokenType::Then, "'then'"));
    n->Add(Statement());
    if (Check(TokenType::Else))
    {
        n->Add(Leaf());
        n->Add(Statement());
    }
    return n;
}

// <цикл> = 'repeat' { <оператор> ';' } 'until' '(' <логічний вираз> ')'
std::unique_ptr<Node> Parser::RepeatStmt()
{
    auto n = std::make_unique<Node>("<repeat>");
    n->Add(Leaf());
    StatementList(n.get(), TokenType::Until);
    n->Add(Expect(TokenType::Until, "'until'"));
    n->Add(Expect(TokenType::LParen, "'('"));
    n->Add(LogicExpr());
    n->Add(Expect(TokenType::RParen, "')'"));
    return n;
}

// <арифметичний вираз> = <доданок> { ( '+' | '-' ) <доданок> }
std::unique_ptr<Node> Parser::ArithExpr()
{
    auto n = std::make_unique<Node>("<arithmetic-expression>");
    n->Add(Term());
    while (Check(TokenType::Plus) || Check(TokenType::Minus))
    {
        n->Add(Leaf());
        n->Add(Term());
    }
    return Collapse(std::move(n));
}

// <доданок> = <множник> { ( '*' | '/' | '%' ) <множник> }
std::unique_ptr<Node> Parser::Term()
{
    auto n = std::make_unique<Node>("<term>");
    n->Add(Factor());
    while (Check(TokenType::Mul) || Check(TokenType::Div) || Check(TokenType::Mod))
    {
        n->Add(Leaf());
        n->Add(Factor());
    }
    return Collapse(std::move(n));
}

// <множник> = <ідентифікатор> | <число> | '(' <арифметичний вираз> ')'
std::unique_ptr<Node> Parser::Factor()
{
    if (Check(TokenType::Identifier) || Check(TokenType::Number))
        return Leaf();
    if (Check(TokenType::LParen))
    {
        auto n = std::make_unique<Node>("<factor>");
        n->Add(Leaf());
        n->Add(ArithExpr());
        n->Add(Expect(TokenType::RParen, "')'"));
        return n;
    }
    Fail(std::string("operand (variable, number or '(') expected, found '") + Describe(Cur()) + "'");
}

// <логічний вираз> = <вираз І> { '||' <вираз І> }
std::unique_ptr<Node> Parser::LogicExpr()
{
    auto n = std::make_unique<Node>("<logical-expression>");
    n->Add(AndExpr());
    while (Check(TokenType::Or))
    {
        n->Add(Leaf());
        n->Add(AndExpr());
    }
    return Collapse(std::move(n));
}

// <вираз І> = <порівняння> { '&&' <порівняння> }
std::unique_ptr<Node> Parser::AndExpr()
{
    auto n = std::make_unique<Node>("<and-expression>");
    n->Add(Comparison());
    while (Check(TokenType::And))
    {
        n->Add(Leaf());
        n->Add(Comparison());
    }
    return Collapse(std::move(n));
}

// Перегляд уперед: дужка, що відкривається на поточній позиції, містить логічний вираз,
// якщо всередині неї на верхньому рівні є порівняння або логічна операція.
bool Parser::ParenIsLogical() const
{
    int depth = 0;
    for (size_t i = pos_; i < tokens_.size(); ++i)
    {
        TokenType t = tokens_[i].type;
        if (t == TokenType::LParen) ++depth;
        else if (t == TokenType::RParen)
        {
            if (--depth == 0) return false;
        }
        else if (depth >= 1 && (IsCompareOp(t) || t == TokenType::And || t == TokenType::Or || t == TokenType::Not))
            return true;
        else if (t == TokenType::Semicolon || t == TokenType::Then || t == TokenType::EndOfFile)
            return false;
    }
    return false;
}

// <порівняння> = '!!' '(' <логічний вираз> ')' | '(' <логічний вираз> ')' | <відношення>
std::unique_ptr<Node> Parser::Comparison()
{
    if (Check(TokenType::Not))
    {
        auto n = std::make_unique<Node>("<not>");
        n->Add(Leaf());
        n->Add(Expect(TokenType::LParen, "'(' after '!!'"));
        n->Add(LogicExpr());
        n->Add(Expect(TokenType::RParen, "')'"));
        return n;
    }
    if (Check(TokenType::LParen) && ParenIsLogical())
    {
        auto n = std::make_unique<Node>("<condition>");
        n->Add(Leaf());
        n->Add(LogicExpr());
        n->Add(Expect(TokenType::RParen, "')'"));
        return n;
    }
    return Relation();
}

// <відношення> = <арифметичний вираз> ( 'eg' | 'ne' | 'lt' | 'gt' ) <арифметичний вираз>
std::unique_ptr<Node> Parser::Relation()
{
    auto n = std::make_unique<Node>("<relation>");
    n->Add(ArithExpr());
    if (!IsCompareOp(Cur().type))
        Fail(std::string("comparison operation (eg, ne, lt, gt) expected, found '") + Describe(Cur()) + "'");
    n->Add(Leaf());
    n->Add(ArithExpr());
    return n;
}

void PrintTree(const Node* node, std::string& out, const std::string& prefix, bool last, bool root)
{
    if (root)
        out += node->label + "\n";
    else
        out += prefix + (last ? "`-- " : "|-- ") + node->label + "\n";
    std::string childPrefix = root ? "" : prefix + (last ? "    " : "|   ");
    for (size_t i = 0; i < node->children.size(); ++i)
        PrintTree(node->children[i].get(), out, childPrefix, i + 1 == node->children.size(), false);
}
