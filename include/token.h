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

    double action(Token unary_op, Token operand) {
        if (unary_op.type == TokenType::UNARY_MINUS || )
    }

    double action(Token left_operand, Token operation, Token right_operand) {

    }
};

struct Operand : public Token {

};

struct Operator : public Token {

};

struct Bracket : public Token {

};

struct Fuction : public Token {

};

friend 
