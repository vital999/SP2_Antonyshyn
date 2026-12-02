// Курсовий проєкт "Системне програмування": транслятор з мови A01 у мову C.
// Автор: Антонишин Р. А., КІ-301, 2026.
// Реалізація скінченного автомата лексичного аналізатора.
#include "lexer.h"
#include <cctype>

namespace
{
struct KeywordEntry
{
    const char* word;
    TokenType type;
};

// Постійна таблиця ключових слів (16 записів, пошук - послідовний перегляд).
const KeywordEntry kKeywords[] = {
    {"begin", TokenType::Begin},   {"else", TokenType::Else},     {"end", TokenType::End},
    {"eg", TokenType::Eg},         {"gt", TokenType::Gt},         {"if", TokenType::If},
    {"input", TokenType::Input},   {"int", TokenType::Int},       {"lt", TokenType::Lt},
    {"ne", TokenType::Ne},         {"output", TokenType::Output}, {"program", TokenType::Program},
    {"repeat", TokenType::Repeat}, {"then", TokenType::Then},     {"until", TokenType::Until},
    {"var", TokenType::Var},
};

bool IsUpper(char c) { return c >= 'A' && c <= 'Z'; }
bool IsLower(char c) { return c >= 'a' && c <= 'z'; }
bool IsDigit(char c) { return c >= '0' && c <= '9'; }
bool IsLetter(char c) { return IsUpper(c) || IsLower(c); }
bool IsSpace(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }
}

bool FindKeyword(const std::string& word, TokenType& type)
{
    for (const auto& k : kKeywords)
    {
        if (word == k.word)
        {
            type = k.type;
            return true;
        }
    }
    return false;
}

const char* TokenName(TokenType t)
{
    static const char* names[] = {
        "Program", "Var", "Begin", "End", "Int", "Input", "Output",
        "If", "Then", "Else", "Repeat", "Until",
        "Eg", "Ne", "Lt", "Gt",
        "Assign", "Plus", "Minus", "Mul", "Div", "Mod",
        "Not", "And", "Or",
        "LParen", "RParen", "Semicolon", "Comma",
        "Identifier", "Number", "Unknown", "EndOfFile"};
    return names[static_cast<int>(t)];
}

const char* TokenGroup(TokenType t)
{
    int c = static_cast<int>(t);
    if (c <= static_cast<int>(TokenType::Until)) return "ключове слово";
    if (c <= static_cast<int>(TokenType::Gt)) return "порівняння";
    if (t == TokenType::Assign) return "присвоєння";
    if (c <= static_cast<int>(TokenType::Mod)) return "арифметична";
    if (c <= static_cast<int>(TokenType::Or)) return "логічна";
    if (c <= static_cast<int>(TokenType::Comma)) return "роздільник";
    if (t == TokenType::Identifier) return "ідентифікатор";
    if (t == TokenType::Number) return "константа";
    if (t == TokenType::Unknown) return "помилка";
    return "кінець файлу";
}

Lexer::Lexer(const std::string& text) : text_(text) {}

char Lexer::Peek(int offset) const
{
    size_t p = pos_ + offset;
    return p < text_.size() ? text_[p] : '\0';
}

char Lexer::Get()
{
    char c = Peek();
    if (c == '\0')
        return c;
    ++pos_;
    if (c == '\n')
    {
        ++line_;
        column_ = 1;
    }
    else if ((static_cast<unsigned char>(c) & 0xC0) != 0x80)
    {
        ++column_;                  // байти-продовження UTF-8 не збільшують позицію
    }
    return c;
}

void Lexer::Error(int line, int column, const std::string& message)
{
    errors_.push_back({line, column, message});
}

int Lexer::AddIdentifier(const std::string& name)
{
    auto it = identIndex_.find(name);
    if (it != identIndex_.end())
        return it->second;                  // ідентифікатор уже є в таблиці
    int index = static_cast<int>(identifiers_.size());
    identifiers_.push_back(name);
    identIndex_[name] = index;
    return index;
}

void Lexer::AddConstant(long long value)
{
    for (long long c : constants_)
        if (c == value)
            return;
    constants_.push_back(value);
}

void Lexer::Run()
{
    for (;;)
    {
        Token t = NextToken();
        tokens_.push_back(t);
        if (t.type == TokenType::EndOfFile)
            break;
    }
}

// Моделювання детермінованого скінченного автомата: з поточного стану за вхідним
// символом визначається наступний стан, доки не буде досягнуто стану Done або Error.
Token Lexer::NextToken()
{
    LexState state = LexState::Start;
    Token tok;
    std::string buf;

    while (state != LexState::Done)
    {
        char c = Peek();
        switch (state)
        {
        case LexState::Start:
            if (IsSpace(c)) { Get(); break; }                       // пропуск роздільників
            tok.line = line_;
            tok.column = column_;
            if (c == '\0') { tok.type = TokenType::EndOfFile; state = LexState::Done; }
            else if (c == '{') { Get(); state = LexState::Comment; }
            else if (IsLower(c)) state = LexState::Word;
            else if (IsUpper(c)) state = LexState::Ident;
            else if (IsDigit(c)) state = LexState::Number;
            else if (c == '>') { buf += Get(); state = LexState::Greater; }
            else if (c == '!') { buf += Get(); state = LexState::Excl; }
            else if (c == '&') { buf += Get(); state = LexState::Amp; }
            else if (c == '|') { buf += Get(); state = LexState::Bar; }
            else state = LexState::Single;
            break;

        case LexState::Comment:                                     // { ... }
            if (c == '\0')
            {
                Error(tok.line, tok.column, "unterminated comment: '}' expected");
                tok.type = TokenType::EndOfFile;
                state = LexState::Done;
            }
            else
            {
                Get();
                if (c == '}')
                    state = LexState::Start;                        // коментар відкидається
            }
            break;

        case LexState::Word:                                        // ключове слово
            while (IsLetter(Peek()) || IsDigit(Peek()) || Peek() == '_')
                buf += Get();
            tok.lexeme = buf;
            if (FindKeyword(buf, tok.type))
                state = LexState::Done;
            else
            {
                Error(tok.line, tok.column, "unknown word '" + buf +
                      "' (identifiers must start with an uppercase letter)");
                state = LexState::Error;
            }
            break;

        case LexState::Ident:                                       // Up-Low, до 2 символів
            while (IsLetter(Peek()) || IsDigit(Peek()) || Peek() == '_')
                buf += Get();
            tok.lexeme = buf;
            if (buf.size() > 2)
            {
                Error(tok.line, tok.column, "identifier '" + buf + "' is longer than 2 characters");
                state = LexState::Error;
            }
            else if (buf.size() == 2 && !IsLower(buf[1]))
            {
                Error(tok.line, tok.column, "identifier '" + buf +
                      "': the second character must be a lowercase letter");
                state = LexState::Error;
            }
            else
            {
                tok.type = TokenType::Identifier;
                tok.value = AddIdentifier(buf);
                state = LexState::Done;
            }
            break;

        case LexState::Number:                                      // ціла константа
            while (IsDigit(Peek()))
                buf += Get();
            tok.lexeme = buf;
            if (IsLetter(Peek()) || Peek() == '_')
            {
                while (IsLetter(Peek()) || IsDigit(Peek()) || Peek() == '_')
                    buf += Get();
                tok.lexeme = buf;
                Error(tok.line, tok.column, "invalid number '" + buf + "'");
                state = LexState::Error;
            }
            else if (buf.size() > 10 || std::stoll(buf) > 2147483647LL)
            {
                Error(tok.line, tok.column, "constant " + buf + " is out of range of int (32 bits)");
                state = LexState::Error;
            }
            else
            {
                tok.type = TokenType::Number;
                tok.value = std::stoll(buf);
                AddConstant(tok.value);
                state = LexState::Done;
            }
            break;

        case LexState::Greater:                                     // >>
        case LexState::Excl:                                        // !!
        case LexState::Amp:                                         // &&
        case LexState::Bar:                                         // ||
        {
            char first = buf[0];
            if (c == first)
            {
                buf += Get();
                tok.lexeme = buf;
                tok.type = first == '>' ? TokenType::Assign
                         : first == '!' ? TokenType::Not
                         : first == '&' ? TokenType::And : TokenType::Or;
                state = LexState::Done;
            }
            else
            {
                tok.lexeme = buf;
                Error(tok.line, tok.column, std::string("'") + first + "' must be followed by '" +
                      first + "' (operation " + first + first + ")");
                state = LexState::Error;
            }
            break;
        }

        case LexState::Single:                                      // однолітерні лексеми
            buf += Get();
            tok.lexeme = buf;
            switch (c)
            {
            case '+': tok.type = TokenType::Plus; break;
            case '-': tok.type = TokenType::Minus; break;
            case '*': tok.type = TokenType::Mul; break;
            case '/': tok.type = TokenType::Div; break;
            case '%': tok.type = TokenType::Mod; break;
            case '(': tok.type = TokenType::LParen; break;
            case ')': tok.type = TokenType::RParen; break;
            case ';': tok.type = TokenType::Semicolon; break;
            case ',': tok.type = TokenType::Comma; break;
            default:
                Error(tok.line, tok.column, c == '}' ? "'}' without '{'"
                      : std::string("illegal character '") + c + "'");
                state = LexState::Error;
                break;
            }
            if (state != LexState::Error)
                state = LexState::Done;
            break;

        case LexState::Error:                                       // помилкова лексема
            tok.type = TokenType::Unknown;
            state = LexState::Done;
            break;

        case LexState::Done:
            break;
        }
    }
    return tok;
}
