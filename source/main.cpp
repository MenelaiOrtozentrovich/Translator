#include "arithmetic_expression.h"
#include <iostream>
#include <string>

int main() {
    std::string str;
    std::cout << ">>> ";
    std::cin >> str;
    ArithmeticExpression expr(str);
    std::cout << expr.GetInfix() << '\n';
    std::cout << expr.GetPostfix() << '\n';
    
    std::cout << calculate(str);
}