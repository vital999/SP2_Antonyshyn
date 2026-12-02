// Системне програмування, ч.2. ЛР5: синтаксичний аналізатор мови A01.
// Автор: Антонишин Р. А., КІ-301, 2026.
// Синтаксичний аналізатор методом рекурсивного спуску з побудовою дерева розбору.
#pragma once
#include <memory>
#include <string>
#include <vector>
#include "token.h"

// Вузол дерева розбору: нетермінал (<...>) або термінал (лексема).
struct Node
{
    std::string label;
    std::vector<std::unique_ptr<Node>> children;
    explicit Node(std::string l) : label(std::move(l)) {}
    Node* Add(std::unique_ptr<Node> child)
    {
        children.push_back(std::move(child));
        return children.back().get();
    }
};

struct SyntaxError
{
    int line;
    int column;
    std::string message;
};

class Parser
{
public:
    explicit Parser(const std::vector<Token>& tokens);

    // Розбір усієї програми; повертає корінь дерева розбору.
    std::unique_ptr<Node> Parse();
    const std::vector<SyntaxError>& Errors() const { return errors_; }

private:
    // Одна функція на кожне правило граматики.
    std::unique_ptr<Node> Program();
    std::unique_ptr<Node> Declaration();
    std::unique_ptr<Node> Block();
    std::unique_ptr<Node> Statement();
    std::unique_ptr<Node> Assignment();
    std::unique_ptr<Node> InputStmt();
    std::unique_ptr<Node> OutputStmt();
    std::unique_ptr<Node> IfStmt();
    std::unique_ptr<Node> RepeatStmt();
    std::unique_ptr<Node> ArithExpr();
    std::unique_ptr<Node> Term();
    std::unique_ptr<Node> Factor();
    std::unique_ptr<Node> LogicExpr();
    std::unique_ptr<Node> AndExpr();
    std::unique_ptr<Node> Comparison();
    std::unique_ptr<Node> Relation();

    // Список операторів, кожен з яких завершується ';', до заданої лексеми (end або until).
    void StatementList(Node* parent, TokenType stop);

    const Token& Cur() const { return tokens_[pos_]; }
    const Token& At(size_t i) const { return tokens_[i < tokens_.size() ? i : tokens_.size() - 1]; }
    bool Check(TokenType t) const { return Cur().type == t; }
    std::unique_ptr<Node> Expect(TokenType t, const char* what);
    std::unique_ptr<Node> Leaf();                       // поточна лексема як вузол-термінал
    [[noreturn]] void Fail(const std::string& message);
    bool ParenIsLogical() const;                        // що в дужках: логічний чи арифметичний вираз
    void Synchronize(TokenType stop);                   // відновлення після помилки

    std::vector<Token> tokens_;
    size_t pos_ = 0;
    std::vector<SyntaxError> errors_;
};

// Запис дерева у текстовому вигляді (|--, `--).
void PrintTree(const Node* node, std::string& out, const std::string& prefix = "", bool last = true, bool root = true);
