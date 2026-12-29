#include "token.h"
#include "postfix.h"
#include "translator.h"
#include "stack.h"
#include <vector>
#include <string>

int priority(TokenType type) {
    switch (type) {
        case TokenType::PLUS:
        case TokenType::MINUS:
            return 1;
        case TokenType::MUL:
        case TokenType::DIV:
            return 2;
        case TokenType::UNARY_PLUS:
        case TokenType::UNARY_MINUS:
            return 3;
        default:
            return 0;
    }
}

bool is_operator(TokenType type) {
    return type == TokenType::PLUS || type == TokenType::MINUS ||
           type == TokenType::MUL || type == TokenType::DIV ||
           type == TokenType::UNARY_PLUS || type == TokenType::UNARY_MINUS;
}

std::vector<Token> tokenize(const std::string& expr) {
    std::vector<Token> tokens;
    size_t i = 0;

    while (i < expr.size()) {
        char c = expr[i];

        if (std::isspace(static_cast<unsigned char>(c))) {
            ++i;
            continue;
        }

        // Собираем целое или дробное число
        if (std::isdigit(static_cast<unsigned char>(c))) {
            size_t start = i;
            std::string num_str;
            while (i < expr.size() && (std::isdigit(static_cast<unsigned char>(expr[i])) || expr[i] == '.')) {
                num_str += expr[i++];
            }
            tokens.push_back({TokenType::NUMBER, num_str, start});
            continue;
        }

        // Остальные одиночные символы
        switch (c) {
            case '+': tokens.push_back({TokenType::PLUS, "+", i}); break;
            case '-': tokens.push_back({TokenType::MINUS, "-", i}); break;
            case '*': tokens.push_back({TokenType::MUL, "*", i}); break;
            case '/': tokens.push_back({TokenType::DIV, "/", i}); break;
            case '(': case '[': case '{':
                tokens.push_back({TokenType::LPAREN, std::string(1, c), i});
                break;
            case ')': case ']': case '}':
                tokens.push_back({TokenType::RPAREN, std::string(1, c), i});
                break;
            default:
                throw std::invalid_argument("Unsupported token in numeric mode");
        }
        ++i;
    }

    return tokens;
}

std::vector<Token> to_postfix(const std::vector<Token>& tokens) {
    Stack<Token> op_stack;
    std::vector<Token> output;

    for (size_t i = 0; i < tokens.size(); ++i) {
        Token tok = tokens[i];

        if (tok.is_number()) {
            output.push_back(tok);
        } 
        else if (tok.type == TokenType::LPAREN) {
            op_stack.Push(tok);
        } 
        else if (tok.type == TokenType::RPAREN) {
            while (!op_stack.IsEmpty() && op_stack.Top().type != TokenType::LPAREN) {
                output.push_back(op_stack.Top());
                op_stack.Pop();
            }
            if (!op_stack.IsEmpty()) {
                op_stack.Pop(); // Убираем открывающую скобку
            }
        } 
        else if (is_operator(tok.type)) {
            // Определяем, унарный ли это '+' или '-'
            bool can_be_unary = (i == 0) ||
                                (tokens[i - 1].type == TokenType::LPAREN) ||
                                is_operator(tokens[i - 1].type);

            if (can_be_unary) {
                if (tok.type == TokenType::PLUS) tok.type = TokenType::UNARY_PLUS;
                else if (tok.type == TokenType::MINUS) tok.type = TokenType::UNARY_MINUS;
            }

            bool is_right_assoc = tok.is_unary();
            int p1 = priority(tok.type);

            while (!op_stack.IsEmpty() && is_operator(op_stack.Top().type)) {
                int p2 = priority(op_stack.Top().type);
                if ((!is_right_assoc && p1 <= p2) || (is_right_assoc && p1 < p2)) {
                    output.push_back(op_stack.Top());
                    op_stack.Pop();
                } else {
                    break;
                }
            }
            op_stack.Push(tok);
        }
    }

    while (!op_stack.IsEmpty()) {
        output.push_back(op_stack.Top());
        op_stack.Pop();
    }

    return output;
}

double calculate(const std::string& expr) {
    if (translator(expr) != State::SUCCESS) {
        throw std::invalid_argument("Invalid expression");
    }

    std::vector<Token> tokens = tokenize(expr);
    std::vector<Token> postfix = to_postfix(tokens);

    Stack<double> st;
    for (const Token& tok : postfix) {
        if (tok.is_number()) {
            st.Push(tok.value());
        } else if (tok.is_unary()) {
            double a = st.Top(); st.Pop();
            st.Push(tok.apply_unary(a));
        } else {
            double b = st.Top(); st.Pop(); // правый операнд
            double a = st.Top(); st.Pop(); // левый операнд
            st.Push(tok.apply_binary(a, b));
        }
    }

    return st.Top();
}
