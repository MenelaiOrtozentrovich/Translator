#pragma once
#include <string>
#include <cctype>
#include <cassert>
#include <iostream>
#include "stack.h"
#include "translator.h"

State translator(const std::string& str) {
    Stack<char> s;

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

    // Вспомогательная проверка и снятие закрывающей скобки со стека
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
                    st = State::OPEN_NUMBER_LETTER_OP; // унарный + или -
                } else if (is_number(c)) {
                    st = State::POINT_OPERATION_EQUALLY; // 1
                } else if (is_letter(c)) {
                    st = State::OPERATION_EQUALLY_LETTER; // 2
                } else {
                    st = State::ERROR;
                }
                break;

            case State::POINT_OPERATION_EQUALLY: // 1 (целое число)
                if (is_number(c)) {
                    st = State::POINT_OPERATION_EQUALLY; // 1 (продолжение целого числа)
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

            case State::OPERATION_EQUALLY_LETTER: // 2 (идентификатор / переменная)
                if (is_letter(c)) {
                    st = State::OPERATION_EQUALLY_LETTER; // 2
                } else if (is_operator(c) || c == '=') {
                    st = State::OPERATION_OPEN_NUMBER_LETTER; // 4
                } else if (close_idx != -1 && try_close_bracket(close_idx)) {
                    st = State::OPERATION_EQUALLY; // 5
                } else {
                    st = State::ERROR;
                }
                break;

            case State::NUMBER: // 3 (после точки должна идти хотя бы одна цифра)
                if (is_number(c)) {
                    st = State::NUMBER_CLOSE_OPERATION_EQUALLY; // 6
                } else {
                    st = State::ERROR;
                }
                break;

            case State::OPERATION_OPEN_NUMBER_LETTER: // 4 (после бинарной операции или '=')
                if (open_idx != -1) {
                    s.Push(c);
                    st = State::OPEN_NUMBER_LETTER_OP; // 0 (внутри скобок снова допустим унарный +- или операнд)
                } else if (is_number(c)) {
                    st = State::POINT_OPERATION_EQUALLY; // 1
                } else if (is_letter(c)) {
                    st = State::OPERATION_EQUALLY_LETTER; // 2
                } else {
                    st = State::ERROR;
                }
                break;

            case State::OPERATION_EQUALLY: // 5 (сразу после закрывающей скобки)
                if (is_operator(c) || c == '=') {
                    st = State::OPERATION_OPEN_NUMBER_LETTER; // 4
                } else if (close_idx != -1 && try_close_bracket(close_idx)) {
                    st = State::OPERATION_EQUALLY; // 5 (несколько закрывающих скобок подряд, например "))")
                } else {
                    st = State::ERROR;
                }
                break;

            case State::NUMBER_CLOSE_OPERATION_EQUALLY: // 6 (дробная часть числа)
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
            return State::ERROR;
        }
    }

    // Финальная проверка: выражение может закончиться только в принимающих состояниях (1, 2, 5, 6)
    // и все скобки должны быть закрыты
    bool is_accepting_state = (st == State::POINT_OPERATION_EQUALLY ||
                               st == State::OPERATION_EQUALLY_LETTER ||
                               st == State::OPERATION_EQUALLY ||
                               st == State::NUMBER_CLOSE_OPERATION_EQUALLY);

    if (is_accepting_state && s.IsEmpty()) {
        return State::SUCCESS;
    }

    return State::ERROR;
}
