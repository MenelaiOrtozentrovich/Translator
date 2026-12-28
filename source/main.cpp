// #include "arithmetic_expression.h"
#include "../include/expression.h"//
#include <iostream>
#include <string>

int main() {
    while (true) {
        std::string str;
        std::cout << ">>> ";
        std::getline(std::cin, str);
        if (str == "`")
            break;
        Expression expr(str);
        std::cout << expr.translate();
    }
    return 0;
}