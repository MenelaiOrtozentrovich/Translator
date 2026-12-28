#pragma once
#include <string>
#include <vector>
#include <map>

enum class State {
    OPEN_NUMBER_LETTER_OP,          // 0: ожидается (, цифра, буква или унарный +-
    POINT_OPERATION_EQUALLY,        // 1: после целой части числа (ожидается точка, цифра, операция, = или ))
    OPERATION_EQUALLY_LETTER_NUMBER,// 2: после имени переменной (ожидается буква, операция, =, ) или цифра)
    NUMBER,                         // 3: сразу после точки (обязательно ожидается цифра)
    OPERATION_OPEN_NUMBER_LETTER,   // 4: после бинарной операции или '=' (ожидается (, цифра или буква)
    OPERATION_EQUALLY,              // 5: сразу после закрывающей скобки (ожидается операция, = или ))
    NUMBER_CLOSE_OPERATION_EQUALLY, // 6: дробная часть числа (ожидается цифра, операция, = или ))
    ERROR,                          // 7: ошибка
    SUCCESS                         // 8: успешный разбор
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
    std::vector<Token*>& postix;
    std::map<TokenType, int> priority = {
        {TokenType::PLUS, 1}, {TokenType::MINUS, 1},
        {TokenType::MUL, 2}, {TokenType::DIV, 2} };
public:
    Expression(std::string str) : str(str) {
        
    }

    bool is_correct();
    std::vector<Token*> tokenise();
    std::vector<Token*> to_postfix();
    std::vector<Token*> calculate(const std::vector<Token*>& tokens) {

    }
    std::string translate();
};

class Token {
public:
    TokenType type;
    Token() = delete;
    Token(TokenType type) : type(type) {}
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
