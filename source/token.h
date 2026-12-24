#pragma once
#include <string>
#include <stdexcept>


enum class TokenType {
    NUMBER,     // 1.34, 10
    VARIABLE,   // x, var1
    PLUS,       // +
    MINUS,      // -
    MUL,        // *
    DIV,        // /
    ASSIGN,     // =
    LPAREN,     // (, [, {
    RPAREN,     // ), ], }
    UNARY_PLUS,
    UNARY_MINUS
};

struct Token {
    TokenType type = TokenType::NUMBER;
    std::string text = "";
    size_t pos = 0;

    bool is_number() const {
        return type == TokenType::NUMBER;
    }

    bool is_unary() const {
        return type == TokenType::UNARY_PLUS || type == TokenType::UNARY_MINUS;
    }

    double value() const {
        return std::stod(text);
    }

    double apply_unary(double a) const {
        return (type == TokenType::UNARY_MINUS) ? -a : a;
    }

    double apply_binary(double a, double b) const {
        switch (type) {
            case TokenType::PLUS: return a + b;
            case TokenType::MINUS: return a - b;
            case TokenType::MUL: return a * b;
            case TokenType::DIV:
                if (std::abs(b) < 1e-16) {
                    throw std::invalid_argument("Division by zero");
                }
                return a / b;
            default:
                throw std::invalid_argument("Not a binary operator");
        }
    }
};
