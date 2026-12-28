#include "expression.h"
#include "stack.h"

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

std::vector<Token*> Expression::tokenise() {
    std::vector<Token*> res;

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

    for (int i = 0; i < sz; i++) {
        char chr = str[i];
        switch(state) {
            case Symbol::OTHER:
                switch (chr) {
                    case '(':
                        res.push_back(&Token(TokenType::OPEN_BRACKET));
                        break;
                    case ')':
                        res.push_back(&Token(TokenType::CLOSE_BRACKET));
                        break;
                    case '=':
                        res.push_back(&Token(TokenType::ASSIGN));
                        break;
                    case '+':
                        res.push_back(&Token(TokenType::PLUS));
                        break;
                    case '-':
                        res.push_back(&Token(TokenType::MINUS));
                        break;
                    case '*':
                        res.push_back(&Token(TokenType::MUL));
                        break;
                    case '/':
                        res.push_back(&Token(TokenType::DIV));
                        break;
                    default:
                        if (chr >= 'a' && chr <= 'z' || chr >= 'A' && chr <= 'Z') {
                            state = Symbol::VARIABLE;
                            buffer += chr;
                        }
                        else if (isdigit(chr)) {
                            state = Symbol::NUMBER;
                            buffer += chr;
                        }
                        else {
                            throw std::invalid_argument("bug: " + chr);
                        }
                        break;
            }
            break;

            case Symbol::NUMBER:
                switch (chr) {
                    case '.' || '1' || '2' || '3' || '4' || '5' || '6' || '7' || '8' || '9' || '0':
                    buffer += chr;
                    break;
                    default:
                    res.push_back(&Number(stod(buffer)));
                    buffer.clear();
                    i--;
                    break;
                }
                break;
            case Symbol::VARIABLE:
                if (chr >= 'a' && chr <= 'z' || chr <= 'A' && chr <= 'Z' || isdigit(chr)) {
                    buffer += chr;
                }
                else {
                    res.push_back(&Variable(buffer));
                    buffer.clear();
                    i--;
                }
                break;
        }
    }
    return res;
}

std::vector<Token*> Expression::to_postfix() {
    int assigned = 0;
    if (is_correct()) {
        std::vector<Token*> tokens = tokenise();
        Stack<Token*> st;
        std::vector<Token*> res;
        size_t n = tokens.size();
        for (int i = 0; i < n; i++) {
            Token* t = tokens[i];
            switch((*t).type) {
                case TokenType::NUMBER:
                case TokenType::VARIABLE:
                res.push_back(t);
                break;
                case TokenType::OPEN_BRACKET:
                st.Push(t);
                break;
                case TokenType::CLOSE_BRACKET:
                while (st.Top()->type != TokenType::CLOSE_BRACKET && !st.IsEmpty()) {
                    st.Pop();
                    res.push_back(st.Top());

                }
                st.Pop();
                break;
                case TokenType::PLUS:
                case TokenType::MINUS:
                case TokenType::MUL:
                case TokenType::DIV:
                while (!st.IsEmpty() && st.Top()->type != TokenType::OPEN_BRACKET) {
                    res.push_back(st.Top());
                    st.Pop();
                }
                st.Push(t);
                break;

                //переместить в другой метод
                case TokenType::ASSIGN:
                if (res.size() == assigned + 1 && res[assigned]->type == TokenType::VARIABLE) {
                    assigned++;
                    ///дописать
                }
                else {
                    throw std::invalid_argument("Can not be assigned");
                }
                break;
                //
            }
        }
        while(!st.IsEmpty()) {
            if (st.Top() -> type != TokenType::OPEN_BRACKET) {
                st.Pop();
                res.push_back(st.Top());
            }
            else{
                st.Pop();
            }
        }
    }
    else {
        throw std::invalid_argument("The expression is not correct");
    }
}

std::vector<Token*> Expression::calculate(const std::vector<Token*>& tokens) {
    ;
}
std::string Expression::translate() {
    return "123";
}
