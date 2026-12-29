#include "gtest/gtest.h"
#include "expression.h"
#include <iostream>

class TranslatorTest : public ::testing::Test {
protected:
    void SetUp() override {
        variables.clear();
    }
};

//Корректные выражения

TEST_F(TranslatorTest, BasicCheck) {
    Expression expr("x=5");
    EXPECT_TRUE(expr.is_correct());
    EXPECT_EQ(expr.translate(), "5\n");
    EXPECT_DOUBLE_EQ(variables["x"], 5.0);
}

TEST_F(TranslatorTest, ComplexArithmetic) {
    Expression expr("1.23 + ((0-2/5)*2.66)+(9-6)");
    EXPECT_EQ(expr.translate(), "3.166\n");
}

TEST_F(TranslatorTest, NestedBrackets) {
    Expression expr("(((9)))");
    EXPECT_EQ(expr.translate(), "9\n");
}

TEST_F(TranslatorTest, NegativeResult) {
    Expression expr("((0-9*8/7)+6)");
    EXPECT_NEAR(std::stod(expr.translate()), -4.2857142857, 1e-6);
}

TEST_F(TranslatorTest, ChainedAssignmentAndReuse) {
    Expression expr1("a = b = 4.5+6/7+6-7");
    EXPECT_NEAR(std::stod(expr1.translate()), 4.3571428571, 1e-6);
    EXPECT_NEAR(variables["a"], 4.3571428571, 1e-6);
    EXPECT_NEAR(variables["b"], 4.3571428571, 1e-6);

    Expression expr2("x = a + b");
    EXPECT_NEAR(std::stod(expr2.translate()), 8.7142857142, 1e-6);
    EXPECT_NEAR(variables["x"], 8.7142857142, 1e-6);
}

TEST_F(TranslatorTest, SimpleAssignment) {
    Expression expr("b = 8.8");
    EXPECT_EQ(expr.translate(), "8.8\n");
    EXPECT_DOUBLE_EQ(variables["b"], 8.8);
}

TEST_F(TranslatorTest, UninitializedVariableDefaultsToZero) {
    Expression expr1("(v+6)*8");
    EXPECT_EQ(expr1.translate(), "48\n");
    EXPECT_DOUBLE_EQ(variables["v"], 0.0);

    Expression expr2("aSdFr");
    EXPECT_EQ(expr2.translate(), "0\n");
    EXPECT_DOUBLE_EQ(variables["aSdFr"], 0.0);
}

TEST_F(TranslatorTest, SpacesAreIgnored) {
    Expression expr1("6 7");
    EXPECT_EQ(expr1.translate(), "67\n");

    Expression expr2("a b c = 1");
    EXPECT_EQ(expr2.translate(), "1\n");
    EXPECT_DOUBLE_EQ(variables["abc"], 1.0);
}

TEST_F(TranslatorTest, DeepBracketsAndDecimal) {
    Expression expr1("0 + (1+2+(3+(4+5)))");
    EXPECT_EQ(expr1.translate(), "15\n");

    Expression expr2("(1+2+3)+4");
    EXPECT_EQ(expr2.translate(), "10\n");

    Expression expr3("9.9");
    EXPECT_EQ(expr3.translate(), "9.9\n");
}

//Некорректные выражения

TEST_F(TranslatorTest, UnaryMinusForbidden) {
    Expression expr1("-1.23+5");
    EXPECT_FALSE(expr1.is_correct());
    EXPECT_EQ(expr1.translate(), "The expression is not correct\n");

    Expression expr2("8*-9");
    EXPECT_FALSE(expr2.is_correct());
    EXPECT_EQ(expr2.translate(), "The expression is not correct\n");
}

TEST_F(TranslatorTest, InvalidNumbers) {
    Expression expr1("0.0.0");
    EXPECT_FALSE(expr1.is_correct());
    EXPECT_EQ(expr1.translate(), "The expression is not correct\n");

    Expression expr2("8.+6");
    EXPECT_FALSE(expr2.is_correct());
    EXPECT_EQ(expr2.translate(), "The expression is not correct\n");

    Expression expr3("9/.6");
    EXPECT_FALSE(expr3.is_correct());
    EXPECT_EQ(expr3.translate(), "The expression is not correct\n");
}

TEST_F(TranslatorTest, InvalidBracketsAndEmpty) {
    Expression expr1("(5.0-7");
    EXPECT_FALSE(expr1.is_correct());
    EXPECT_EQ(expr1.translate(), "The expression is not correct\n");

    Expression expr2("()");
    EXPECT_FALSE(expr2.is_correct());
    EXPECT_EQ(expr2.translate(), "The expression is not correct\n");

    Expression expr3("1+2)");
    EXPECT_FALSE(expr3.is_correct());
    EXPECT_EQ(expr3.translate(), "The expression is not correct\n");

    Expression expr4(")1+2(");
    EXPECT_FALSE(expr4.is_correct());
    EXPECT_EQ(expr4.translate(), "The expression is not correct\n");

    Expression expr5("");
    EXPECT_FALSE(expr5.is_correct());
    EXPECT_EQ(expr5.translate(), "The expression is not correct\n");

    Expression expr6("    ");
    EXPECT_FALSE(expr6.is_correct());
    EXPECT_EQ(expr6.translate(), "The expression is not correct\n");
}

TEST_F(TranslatorTest, InvalidOperators) {
    Expression expr1("8*");
    EXPECT_FALSE(expr1.is_correct());
    EXPECT_EQ(expr1.translate(), "The expression is not correct\n");

    Expression expr2("9+*9");
    EXPECT_FALSE(expr2.is_correct());
    EXPECT_EQ(expr2.translate(), "The expression is not correct\n");
}

TEST_F(TranslatorTest, InvalidVariableNames) {
    Expression expr1("1a = 0");
    EXPECT_FALSE(expr1.is_correct());
    EXPECT_EQ(expr1.translate(), "The expression is not correct\n");

    Expression expr2("a_b = 9");
    EXPECT_FALSE(expr2.is_correct());
    EXPECT_EQ(expr2.translate(), "The expression is not correct\n");
}

TEST_F(TranslatorTest, InvalidAssignments) {
    Expression expr1("(a) = 9");
    EXPECT_EQ(expr1.translate(), "The expression is not correct\n");
    std::cout << 1;
    // КА пропускает это выражения, но tokenise() отклоняет присваивание
    Expression expr2("a = a+x = 9");
    EXPECT_EQ(expr2.translate(), "The assignment cannot be performed.\n");
    std::cout << 2;
    Expression expr3("9 = 8");
    EXPECT_EQ(expr3.translate(), "The expression is not correct\n");
    std::cout << 3;
    Expression expr4("9 = x");
    EXPECT_EQ(expr4.translate(), "The expression is not correct\n");
    std::cout << 4;
    Expression expr5("9.8+76 = 67");
    EXPECT_EQ(expr5.translate(), "The expression is not correct\n");
    std::cout << 5;
    Expression expr6("5 = 5");
    EXPECT_EQ(expr6.translate(), "The expression is not correct\n");
    std::cout << 6;
}

TEST_F(TranslatorTest, DivisionByZero) {
    Expression expr("4/0");
    EXPECT_TRUE(expr.is_correct());
    EXPECT_EQ(expr.translate(), "Division by zero\n");
}
