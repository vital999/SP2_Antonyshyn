// Курсовий проєкт "Системне програмування": транслятор з мови A01 у мову C.
// Автор: Антонишин Р. А., КІ-301, 2026.
// Синтаксичний аналізатор методом рекурсивного спуску з побудовою АСД.
#pragma once
#include <string>
#include <vector>
#include "ast.h"
#include "token.h"

struct Diagnostic
{
    int line;
    int column;
    std::string message;
};

class Parser
{
public:
    explicit Parser(const std::vector<Token>& tokens);

    // Розбирає програму; при помилках повертає частково побудоване дерево.
    std::unique_ptr<Ast> Parse();
    const std::vector<Diagnostic>& Errors() const { return errors_; }

private:
    // Одна функція на кожне правило граматики (див. розділ 2.1 записки).
    std::unique_ptr<Ast> Program();
    std::unique_ptr<Ast> Declaration();
    std::unique_ptr<Ast> Block();
    std::unique_ptr<Ast> Statement();
    std::unique_ptr<Ast> Assignment();
    std::unique_ptr<Ast> InputStmt();
    std::unique_ptr<Ast> OutputStmt();
    std::unique_ptr<Ast> IfStmt();
    std::unique_ptr<Ast> RepeatStmt();
    std::unique_ptr<Ast> ArithExpr();
    std::unique_ptr<Ast> Term();
    std::unique_ptr<Ast> Factor();
    std::unique_ptr<Ast> LogicExpr();
    std::unique_ptr<Ast> AndExpr();
    std::unique_ptr<Ast> Comparison();
    std::unique_ptr<Ast> Relation();
    void StatementList(Ast* parent, TokenType stop);

    const Token& Cur() const { return tokens_[pos_]; }
    bool Check(TokenType t) const { return Cur().type == t; }
    const Token& Expect(TokenType t, const char* what);
    const Token& Advance();
    [[noreturn]] void Fail(const std::string& message);
    bool ParenIsLogical() const;
    void Synchronize(TokenType stop);
    std::unique_ptr<Ast> MakeBinary(const Token& op, std::unique_ptr<Ast> l, std::unique_ptr<Ast> r);

    std::vector<Token> tokens_;
    size_t pos_ = 0;
    std::vector<Diagnostic> errors_;
};
