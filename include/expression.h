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
    void tokenise();
    void clear_tokens();
    void to_postfix();
    std::map<TokenType, int> priority = {
        {TokenType::PLUS, 1}, {TokenType::MINUS, 1},
        {TokenType::MUL, 2}, {TokenType::DIV, 2},
        {TokenType::ASSIGN, 0} };
public:
    Expression(const std::string& str) : str(str) {}
    Expression(const Expression&) = delete;
    Expression& operator=(const Expression&) = delete;
    ~Expression();
    bool is_correct();
    std::string translate();
};

class Token {
public:
    TokenType type;
    Token() = delete;
    Token(TokenType type) : type(type) {}
    virtual ~Token() = default;
    virtual double get_value() const { return 0.0; }
    virtual std::string get_name() const { return ""; }
};

class Variable : public Token {
    std::string name = "";
    double value = 0.0;
public:
    Variable() = delete;
    Variable(const std::string name, double value = 0.0) : name(name), value(value), Token(TokenType::VARIABLE) {
        if (variables.find(name) == variables.end()) {
            variables[name] = value;
            type = TokenType::VARIABLE;
        }
    }
    double get_value() const override { return variables[name]; }
    std::string get_name() const override{ return name; }
};

class Number : public Token {
    double value = 0.0;
public:
    Number() = delete;
    Number(double value) : value(value), Token(TokenType::NUMBER) {
        type = TokenType::NUMBER;
    }
    double get_value() const override { return value; }
};
