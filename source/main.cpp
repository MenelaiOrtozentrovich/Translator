// #include "arithmetic_expression.h"
#include "../include/expression.h"//
#include <iostream>
#include <string>

int main() {
    while (true) {
        std::string str;
        std::cout << ">>> ";
        std::cin >> str;
        if (str == "`")
            break;
        Expression expr(str);
        try {
            // std::cout << expr.is_correct() << '\n';
            std::cout << expr.translate() << '\n';
        }
        catch (const std::invalid_argument& error) {
            std::cerr << error.what() << '\n';
        }
    }
    return 0;
}