#pragma once
#include <string>
#include <vector>
#include <map>

enum class State {
    BEGIN_OF_OPERAND = 0,
    DOUBLE_NUMBER_BEFORE_POINT = 1,
    NAME_OF_VARIABLE = 2,
    DOUBLE_NUMBER_AFTER_POINT_FIRST = 3,
    DOUBLE_NUMBER_AFTER_POINT = 4,
    OPERATION_OR_CLOSE = 5,
    ERROR = 6,
    SUCCESS = 7
};

enum class TokenType {
    NUMBER,
    VARIABLE,
    PLUS,
    MINUS,
    MUL,
    DIV,
    ASSIGN,
    OPEN_BRACKET,
    CLOSE_BRACKET,
    // UNARY_PLUS,
    // UNARY_MINUS,
    // EXPONENTIAL,
    // FACTORIAL
};

class Token;
class Number;
class Variable;

inline std::map<std::string, double> variables;

class Expression {
    std::string str;
    std::vector<Token*> tokens;
    std::vector<Token*> postfix = std::vector<Token*>();
    std::vector<Token*> tokenise();
    void clear_tokens() {
        for (Token* t : tokens) {
            delete t;
        }
        tokens.clear();
        postfix.clear();
    }
    std::map<TokenType, int> priority = {
        {TokenType::PLUS, 1}, {TokenType::MINUS, 1},
        {TokenType::MUL, 2}, {TokenType::DIV, 2} };
public:
    Expression(const std::string& str) : str(str) {}
    Expression(const Expression&) = delete;
    Expression& operator=(const Expression&) = delete;
    ~Expression();
    bool is_correct();
    std::vector<Token*> to_postfix();
    std::vector<Token*> calculate();
    std::string translate();
};

class Token {
public:
    TokenType type;
    Token() = delete;
    Token(TokenType type) : type(type) {}
    virtual ~Token() = default;
};

class Variable : public Token {
    std::string name = "";
    double value = 0.0;
public:
    Variable() = delete;
    Variable(const std::string name, double value = 0.0) : name(name), value(value), Token(TokenType::VARIABLE) {
        variables[name] = value;
        type = TokenType::VARIABLE;
    }
};

class Number : public Token {
    double value = 0.0;
public:
    Number() = delete;
    Number(double value) : value(value), Token(TokenType::NUMBER) {
        type = TokenType::NUMBER;
    }
};
