#include <stdexcept>
#include <sstream>
#include <iomanip>
#include "expression.h"
#include "stack.h"

Expression::~Expression() {
    for (Token* t : tokens) {
        delete t;
    }
    tokens.clear();
    postfix.clear();
}

void Expression::clear_tokens() {
        for (Token* t : tokens) {
            delete t;
        }
        tokens.clear();
        postfix.clear();
    }

// Конечный автомат
bool Expression::is_correct() {
    int balance = 0;
    State st = State::BEGIN_OF_OPERAND;

    for (char c : str) {
        if (c == ' ') continue;

        switch (st) {
            case State::BEGIN_OF_OPERAND:
                if (c == '(') {
                    balance++;
                } else if (c >= '0' && c <= '9') {
                    st = State::DOUBLE_NUMBER_BEFORE_POINT;
                } else if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
                    st = State::NAME_OF_VARIABLE;
                } else {
                    return false;
                }
                break;

            case State::DOUBLE_NUMBER_BEFORE_POINT:
                if (c >= '0' && c <= '9') {
                    st = State::DOUBLE_NUMBER_BEFORE_POINT;
                } else if (c == '.') {
                    st = State::DOUBLE_NUMBER_AFTER_POINT_FIRST;
                } else if (c == '+' || c == '-' || c == '*' || c == '/') {
                    st = State::BEGIN_OF_OPERAND;
                } else if (c == ')') {
                    balance--;
                    if (balance < 0) return false;
                    st = State::OPERATION_OR_CLOSE;
                } else {
                    return false;
                }
                break;

            case State::NAME_OF_VARIABLE:
                if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) {
                    st = State::NAME_OF_VARIABLE;
                } else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '=') {
                    st = State::BEGIN_OF_OPERAND;
                } else if (c == ')') {
                    balance--;
                    if (balance < 0) return false;
                    st = State::OPERATION_OR_CLOSE;
                } else {
                    return false;
                }
                break;

            case State::DOUBLE_NUMBER_AFTER_POINT_FIRST:
                if (c >= '0' && c <= '9') {
                    st = State::DOUBLE_NUMBER_AFTER_POINT;
                } else {
                    return false;
                }
                break;

            case State::DOUBLE_NUMBER_AFTER_POINT:
                if (c >= '0' && c <= '9') {
                    st = State::DOUBLE_NUMBER_AFTER_POINT;
                } else if (c == '+' || c == '-' || c == '*' || c == '/') {
                    st = State::BEGIN_OF_OPERAND;
                } else if (c == ')') {
                    balance--;
                    if (balance < 0) return false;
                    st = State::OPERATION_OR_CLOSE;
                } else {
                    return false;
                }
                break;

            case State::OPERATION_OR_CLOSE:
                if (c == '+' || c == '-' || c == '*' || c == '/') {
                    st = State::BEGIN_OF_OPERAND;
                } else if (c == ')') {
                    balance--;
                    if (balance < 0) return false;
                    st = State::OPERATION_OR_CLOSE;
                } else {
                    return false;
                }
                break;

            default:
                return false;
        }
    }

    if (balance != 0) return false;

    switch (st) {
        case State::DOUBLE_NUMBER_BEFORE_POINT:
        case State::NAME_OF_VARIABLE:
        case State::DOUBLE_NUMBER_AFTER_POINT:
        case State::OPERATION_OR_CLOSE:
            return true;
        default:
            return false;
    }
}

// Наконец-то закончился конечный автомат

void Expression::tokenise() {
    clear_tokens();

    enum class Symbol {
        NUMBER,
        VARIABLE,
        OTHER
    };
    
    /*
    * Ещё один автомат, но попроще, так как уже известны некоторые
    * свойства выражения (оно корректно).
    * На этом этапе ещё не известно, правильно ли расставлены знаки равно,
    * т.е. получится ли выполнить присваивания
    * Можно было сделать проверку и разбор за один проход.
    */

    Symbol state = Symbol::OTHER;
    std::string buffer = "";
    size_t sz = str.size();
    size_t assign_count = 0;
    for (int i = 0; i < sz; i++) {
        char chr = str[i];
        if (chr == ' ') continue;
        switch(state) {
            case Symbol::OTHER:
                switch (chr) {
                    case '(':
                        tokens.push_back(new Token(TokenType::OPEN_BRACKET));
                        break;
                    case ')':
                        tokens.push_back(new Token(TokenType::CLOSE_BRACKET));
                        break;
                    case '+':
                        tokens.push_back(new Token(TokenType::PLUS));
                        break;
                    case '-':
                        tokens.push_back(new Token(TokenType::MINUS));
                        break;
                    case '*':
                        tokens.push_back(new Token(TokenType::MUL));
                        break;
                    case '/':
                        tokens.push_back(new Token(TokenType::DIV));
                        break;
                    case '=':
                        if (tokens.size() == 2 * assign_count + 1 && tokens.back()->type == TokenType::VARIABLE) {
                            tokens.push_back(new Token(TokenType::ASSIGN));
                            assign_count++;
                        }
                        else {
                            throw std::invalid_argument("The assignment cannot be performed.");
                        }
                        break;
                    default:
                        if (chr >= 'a' && chr <= 'z' || chr >= 'A' && chr <= 'Z') {
                            state = Symbol::VARIABLE;
                            buffer += chr;
                        }
                        else if (chr >= '0' && chr <= '9') {
                            state = Symbol::NUMBER;
                            buffer += chr;
                        }
                        else {
                            throw std::invalid_argument(std::string("Unexpected symbol ") + chr);
                        }
                        break;
            }
            break;

            case Symbol::NUMBER:
                if ((chr >= '0' && chr <= '9') || chr == '.') {
                    buffer += chr;
                }
                else {
                    tokens.push_back(new Number(std::stod(buffer)));
                    buffer.clear();
                    state = Symbol::OTHER;
                    --i;
                }
                break;
            case Symbol::VARIABLE:
                if (chr >= 'a' && chr <= 'z' || chr >= 'A' && chr <= 'Z' || (chr >= '0' && chr <= '9')) {
                    buffer += chr;
                }
                else {
                    tokens.push_back(new Variable(buffer));
                    buffer.clear();
                    state = Symbol::OTHER;
                    i--;
                }
                break;
        }
    }
    if (state == Symbol::NUMBER) {
        tokens.push_back(new Number(std::stod(buffer)));
    }
    else if (state == Symbol::VARIABLE) {
        tokens.push_back(new Variable(buffer));
    }
}

void Expression::to_postfix() {
    if (is_correct()) {
        tokenise();
        postfix.clear();
        Stack<Token*> st;
        size_t n = tokens.size();
        for (int i = 0; i < n; i++) {
            Token* t = tokens[i];
            switch((*t).type) {
                case TokenType::NUMBER:
                case TokenType::VARIABLE:
                    postfix.push_back(t);
                    break;
                case TokenType::OPEN_BRACKET:
                    st.Push(t);
                    break;
                case TokenType::CLOSE_BRACKET:
                    while (!st.IsEmpty() && st.Top()->type != TokenType::OPEN_BRACKET) {
                        postfix.push_back(st.Top());
                        st.Pop();
                    }
                    if (!st.IsEmpty()) {
                        st.Pop();
                    }
                    break;
                case TokenType::PLUS:
                case TokenType::MINUS:
                case TokenType::MUL:
                case TokenType::DIV:
                    while (!st.IsEmpty() && st.Top()->type != TokenType::OPEN_BRACKET
                    && priority[st.Top()->type] >= priority[t->type]) {
                        postfix.push_back(st.Top());
                        st.Pop();
                    }
                    st.Push(t);
                    break;
                case TokenType::ASSIGN:
                    ///
                    st.Push(t);
                    break;
            }
        }
        while (!st.IsEmpty()) {
            if (st.Top() -> type != TokenType::OPEN_BRACKET) {
                postfix.push_back(st.Top());
            }
            st.Pop();
        }
    }
    else {
        throw std::invalid_argument("The expression is not correct");
    }
}

std::string Expression::translate() {
    try {
        to_postfix();
        Stack<Token*> st;
        for (auto pst : postfix) {
            if (pst->type == TokenType::NUMBER || pst->type == TokenType::VARIABLE)
                st.Push(pst);
            else {
                Token* op1 = st.Top();
                st.Pop();
                Token* op2 = st.Top();
                st.Pop();
                switch (pst->type) {
                    case TokenType::PLUS:
                        tokens.push_back(new Number(op1->get_value() + op2->get_value()));
                        st.Push(tokens.back());
                        break;
                    case TokenType::MINUS:
                        tokens.push_back(new Number(op2->get_value() - op1->get_value()));
                        st.Push(tokens.back());
                        break;
                    case TokenType::MUL:
                        tokens.push_back(new Number(op1->get_value() * op2->get_value()));
                        st.Push(tokens.back());
                        break;
                    case TokenType::DIV:
                        if (op1->get_value() == 0.0) {
                            throw std::invalid_argument("Division by zero");
                        }
                        tokens.push_back(new Number(op2->get_value() / op1->get_value()));
                        st.Push(tokens.back());
                        break;
                    case TokenType::ASSIGN:
                        variables[op2->get_name()] = op1->get_value();
                        st.Push(op2);
                        break;
                }
            }
        }
        std::ostringstream oss;
        oss << std::setprecision(10) << st.Top()->get_value();
        return oss.str() + "\n";
        // return std::to_string(st.Top()->get_value()) + '\n';
    }
    catch (const std::invalid_argument& error) {
        // std::cerr << error.what() << '\n';
        return std::string(error.what()) + '\n';
    }
}
