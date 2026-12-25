#include "arithmetic_expression.h"

#include <string>
#include <vector>
#include <map>

class ArithmeticExpression {
    std::string infix;
    std::string postfix;
    std::vector<char> lexems;
    std::map<char, int> priority;
    std::map<char, double> operands;

    void Parce();
    void ToPostfix();
public:
    ArithmeticExpression(std::string infix) : infix(infix) {
        priority = { {'+', 1}, {'-', 1}, {'*', 2}, {'/', 2} };
    }

    std::string GetInfix() const { return infix; }
    std::string GetPostfix() const { return postfix; }
    std::vector<char> GetOperands() const;
    double Calculate(const std::map<char, double>& values);
};
