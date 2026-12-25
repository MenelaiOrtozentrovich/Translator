// #include "arithmetic_expression.h"
#include "expression.h"
#include <iostream>
#include <string>

int main() {
    while (true) {
        std::string str;
        std::cout << ">>> ";
        std::cin >> str;
        if (str == "~")
            break;
        Expression expr(str);
        // std::cout << expr.GetInfix() << '\n';
        // std::cout << 
        // std::cout << GetPostfix(str) << '\n';
        try {

            std::cout << expr.translate() << '\n';
        }
        catch (const std::invalid_argument& error) {
            std::cerr << error.what() << '\n';
        }
    }
    return 0;
}