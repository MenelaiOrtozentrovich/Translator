#pragma once
#include <string>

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

State translator(const std::string& str);
