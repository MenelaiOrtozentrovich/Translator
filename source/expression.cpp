#include "expression.h"
#include "stack.h"

// Конечный автомат
bool Expression::is_correct() {
    Stack<char> s;

    //рудимент, я отказался от этой идеи
    const int n = 3;
    const char open[] = {'(', '{', '['};
    const char close[] = {')', '}', ']'};

    auto find_index = [n](char c, const char arr[]) -> int {
        for (int i = 0; i < n; ++i) {
            if (arr[i] == c) return i;
        }
        return -1;
    };

    auto is_operator = [](char c) {
        return c == '+' || c == '-' || c == '*' || c == '/';
    };

    auto is_letter = [](char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
    };

    auto is_number = [](char c) {
        return c >= '0' && c <= '9';
    };

    auto try_close_bracket = [&](int close_idx) -> bool {
        if (s.IsEmpty() || s.Top() != open[close_idx]) {
            return false;
        }
        s.Pop();
        return true;
    };

    State st = State::OPEN_NUMBER_LETTER_OP;

    for (char c : str) {
        if (std::isspace(static_cast<unsigned char>(c))) {
            continue;
        }

        int open_idx = find_index(c, open);
        int close_idx = find_index(c, close);

        switch (st) {
            case State::OPEN_NUMBER_LETTER_OP: // 0
                if (open_idx != -1) {
                    s.Push(c);
                    st = State::OPEN_NUMBER_LETTER_OP;
                } else if (c == '+' || c == '-') {
                    st = State::OPEN_NUMBER_LETTER_OP;
                } else if (is_number(c)) {
                    st = State::POINT_OPERATION_EQUALLY; // 1
                } else if (is_letter(c)) {
                    st = State::OPERATION_EQUALLY_LETTER_NUMBER; // 2
                } else {
                    st = State::ERROR;
                }
                break;

            case State::POINT_OPERATION_EQUALLY: // 1
                if (is_number(c)) {
                    st = State::POINT_OPERATION_EQUALLY; // 1
                } else if (c == '.') {
                    st = State::NUMBER; // 3
                } else if (is_operator(c) || c == '=') {
                    st = State::OPERATION_OPEN_NUMBER_LETTER; // 4
                } else if (close_idx != -1 && try_close_bracket(close_idx)) {
                    st = State::OPERATION_EQUALLY; // 5
                } else {
                    st = State::ERROR;
                }
                break;

            case State::OPERATION_EQUALLY_LETTER_NUMBER: // 2: буквы И цифры
                if (is_letter(c) || is_number(c)) {
                    st = State::OPERATION_EQUALLY_LETTER_NUMBER; // 2
                } else if (is_operator(c) || c == '=') {
                    st = State::OPERATION_OPEN_NUMBER_LETTER; // 4
                } else if (close_idx != -1 && try_close_bracket(close_idx)) {
                    st = State::OPERATION_EQUALLY; // 5
                } else {
                    st = State::ERROR;
                }
                break;

            case State::NUMBER: // 3
                if (is_number(c)) {
                    st = State::NUMBER_CLOSE_OPERATION_EQUALLY; // 6
                } else {
                    st = State::ERROR;
                }
                break;

            case State::OPERATION_OPEN_NUMBER_LETTER: // 4
                if (open_idx != -1) {
                    s.Push(c);
                    st = State::OPEN_NUMBER_LETTER_OP; // 0
                } else if (is_number(c)) {
                    st = State::POINT_OPERATION_EQUALLY; // 1
                } else if (is_letter(c)) {
                    st = State::OPERATION_EQUALLY_LETTER_NUMBER; // 2
                } else {
                    st = State::ERROR;
                }
                break;

            case State::OPERATION_EQUALLY: // 5
                if (is_operator(c) || c == '=') {
                    st = State::OPERATION_OPEN_NUMBER_LETTER; // 4
                } else if (close_idx != -1 && try_close_bracket(close_idx)) {
                    st = State::OPERATION_EQUALLY; // 5
                } else {
                    st = State::ERROR;
                }
                break;

            case State::NUMBER_CLOSE_OPERATION_EQUALLY: // 6
                if (is_number(c)) {
                    st = State::NUMBER_CLOSE_OPERATION_EQUALLY; // 6
                } else if (is_operator(c) || c == '=') {
                    st = State::OPERATION_OPEN_NUMBER_LETTER; // 4
                } else if (close_idx != -1 && try_close_bracket(close_idx)) {
                    st = State::OPERATION_EQUALLY; // 5
                } else {
                    st = State::ERROR;
                }
                break;

            case State::ERROR:
            case State::SUCCESS:
                break;
        }

        if (st == State::ERROR) {
            return false;
        }
    }

    bool is_accepting_state = (st == State::POINT_OPERATION_EQUALLY ||
                            st == State::OPERATION_EQUALLY_LETTER_NUMBER ||
                            st == State::OPERATION_EQUALLY ||
                            st == State::NUMBER_CLOSE_OPERATION_EQUALLY);

    if (is_accepting_state && s.IsEmpty()) {
        return true;
    }

    return false;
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

}
