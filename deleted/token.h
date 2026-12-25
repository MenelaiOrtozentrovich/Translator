#pragma once
#include <string>
#include <stdexcept>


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
    UNARY_PLUS,
    UNARY_MINUS,
    EXPONENTIAL,
    FACTORIAL
};

struct Token {
    TokenType type = TokenType::NUMBER;
    std::string str = "";
    // Token(TokenType type, std::string str = "") : str(str) , type(type) {}
    double action(Token unary_op, Token operand) {
        if (unary_op.type == TokenType::UNARY_MINUS || )
    }

    double action(Token left_operand, Token operation, Token right_operand) {

    }
};

// class Number : public Token {
// public:
//     Number()
// };

// class Operand : public Token {

// }

// class Operator : public Token {

// };

// class Bracket : public Token {

// };

// class Fuction : public Token {

// };


