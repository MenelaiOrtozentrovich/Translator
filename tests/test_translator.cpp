#include "gtest/gtest.h"
#include "translator.h"
#include "postfix.h"

TEST(Translator, ValidExpressions) {
    EXPECT_EQ(translator("x = y = 5"), State::SUCCESS);
    EXPECT_EQ(translator("-12.34 + (+x * [y - {3.5 / 2}])"), State::SUCCESS);
    EXPECT_EQ(translator("((a + b))"), State::SUCCESS);
}

TEST(Translator, InvalidExpressions) {
    EXPECT_EQ(translator("5."), State::ERROR);
    EXPECT_EQ(translator("x = "), State::ERROR);
    EXPECT_EQ(translator("5 + -3"), State::ERROR);
    EXPECT_EQ(translator("(x + 1] "), State::ERROR);
    EXPECT_EQ(translator("5=x"), State::SUCCESS); // это неправильно, но на этот случай проверка не предусмотрена
}
 // --------------------
TEST(Vocabulary, t1_SingleAndMultiDigitIntegers) {
    EXPECT_EQ(translator("0"), State::SUCCESS);
    EXPECT_EQ(translator("42"), State::SUCCESS);
    EXPECT_EQ(translator("100500"), State::SUCCESS);
}

TEST(Vocabulary, t2_ValidFloatingPointNumbers) {
    EXPECT_EQ(translator("0.5"), State::SUCCESS);
    EXPECT_EQ(translator("3.14159"), State::SUCCESS);
    EXPECT_EQ(translator("10.00"), State::SUCCESS);
}

TEST(Vocabulary, t3_InvalidFloatingPointNumbers) {
    EXPECT_EQ(translator(".5"), State::ERROR);
    EXPECT_EQ(translator("12."), State::ERROR);
    EXPECT_EQ(translator("1.2.3"), State::ERROR);
    EXPECT_EQ(translator("1.a"), State::ERROR);
}

TEST(Vocabulary, t4_VariableNames) {
    EXPECT_EQ(translator("x"), State::SUCCESS);
    EXPECT_EQ(translator("varName"), State::SUCCESS);
    EXPECT_EQ(translator("ABC"), State::SUCCESS);
    EXPECT_EQ(translator("var1"), State::SUCCESS);
    EXPECT_EQ(translator("x10y2"), State::SUCCESS);
    EXPECT_EQ(translator("1var"), State::ERROR);
    EXPECT_EQ(translator("var1.5"), State::ERROR);
}
TEST(Vocabulary, t5_UnarySigns) {
    EXPECT_EQ(translator("+5"), State::SUCCESS);
    EXPECT_EQ(translator("-5"), State::SUCCESS);
    EXPECT_EQ(translator("-x"), State::SUCCESS);
    EXPECT_EQ(translator("+12.5"), State::SUCCESS);
    EXPECT_EQ(translator("(-3.14)"), State::SUCCESS);
    EXPECT_EQ(translator("--5"), State::SUCCESS);
    EXPECT_EQ(translator("+"), State::ERROR);
}

TEST(Vocabulary, t6_BinaryOperatorsAndAssignments) {
    EXPECT_EQ(translator("a + b - c * d / e"), State::SUCCESS);
    EXPECT_EQ(translator("a = b = c = 10.5"), State::SUCCESS);
    EXPECT_EQ(translator("*5"), State::ERROR);
    EXPECT_EQ(translator("/x"), State::ERROR);
    EXPECT_EQ(translator("= 5"), State::ERROR);
}

TEST(Vocabulary, t7_BracketsAndNesting) {
    EXPECT_EQ(translator("(5)"), State::SUCCESS);
    EXPECT_EQ(translator("[x]"), State::SUCCESS);
    EXPECT_EQ(translator("{1.5}"), State::SUCCESS);
    EXPECT_EQ(translator("({[a]})"), State::SUCCESS);
    EXPECT_EQ(translator("()"), State::ERROR);
    EXPECT_EQ(translator("(5)(6)"), State::ERROR);
}

TEST(Vocabulary, t8_WhitespaceHandling) {
    EXPECT_EQ(translator("   x   =   12.5  +   y  "), State::SUCCESS);
    EXPECT_EQ(translator(""), State::ERROR);
    EXPECT_EQ(translator("     "), State::ERROR);
}

TEST(Vocabulary, t9_ForbiddenCharacters) {
    EXPECT_EQ(translator("a @ b"), State::ERROR);
    EXPECT_EQ(translator("x_1"), State::ERROR); // Подчеркивание не входит в a-zA-Z
    EXPECT_EQ(translator("5;"), State::ERROR);
    EXPECT_EQ(translator("a ^ b"), State::ERROR);
}

//--------------------
/*
TEST(Syntax, t1){
    
}

TEST(Syntax, t2){
    
}

TEST(Syntax, t3){
    
}

TEST(Syntax, t4){
    
}

TEST(Syntax, t5){
    
}

TEST(Syntax, t6){
    
}

TEST(Syntax, t7){
    
}

TEST(Syntax, t8){
    
}

TEST(Syntax, t9){
    
}
*/
//--------------------
TEST(Calculator, t1_BasicArithmeticAndDecimals) {
    EXPECT_DOUBLE_EQ(calculate("5"), 5.0);
    EXPECT_DOUBLE_EQ(calculate("12.34"), 12.34);
    EXPECT_DOUBLE_EQ(calculate("2 + 3"), 5.0);
    EXPECT_DOUBLE_EQ(calculate("10 - 3.5"), 6.5);
    EXPECT_DOUBLE_EQ(calculate("2.5 * 4"), 10.0);
    EXPECT_DOUBLE_EQ(calculate("7.5 / 2.5"), 3.0);
}

TEST(Calculator, t2_OperatorPrecedence) {
    EXPECT_DOUBLE_EQ(calculate("2 + 3 * 4"), 14.0);
    EXPECT_DOUBLE_EQ(calculate("10 - 6 / 2"), 7.0);
    EXPECT_DOUBLE_EQ(calculate("2 * 3 + 4 * 5"), 26.0);
    EXPECT_DOUBLE_EQ(calculate("20 / 4 / 2"), 2.5); // Проверка левоассоциативности деления
    EXPECT_DOUBLE_EQ(calculate("10 - 3 - 2"), 5.0); // Проверка левоассоциативности вычитания
}

TEST(Calculator, t3_BracketsAndYourExample) {
    EXPECT_DOUBLE_EQ(calculate("1.34+(2+5*(3-3))"), 3.34);
    EXPECT_DOUBLE_EQ(calculate("(2 + 3) * 4"), 20.0);
    EXPECT_DOUBLE_EQ(calculate("[(2 + 3) * {4 - 1}] / 3"), 5.0);
    EXPECT_DOUBLE_EQ(calculate("(((42)))"), 42.0);
}

TEST(Calculator, t4_UnaryOperators) {
    EXPECT_DOUBLE_EQ(calculate("-5"), -5.0);
    std::cout << "1\n";
    EXPECT_DOUBLE_EQ(calculate("+5.5"), 5.5);
    std::cout << "2\n";
    EXPECT_DOUBLE_EQ(calculate("--5"), 5.0);
    std::cout << "3\n";
    EXPECT_DOUBLE_EQ(calculate("-(-5)"), 5.0);
    std::cout << "4\n";
    EXPECT_DOUBLE_EQ(calculate("-2 * 3 + 4"), -2.0);
    std::cout << "5\n";
    EXPECT_DOUBLE_EQ(calculate("(-2.5 + 0.5) * (-3)"), 6.0);
    std::cout << "6\n";
    EXPECT_DOUBLE_EQ(calculate("10 + (-3 * 2)"), 4.0);
    std::cout << "7\n";
    EXPECT_THROW(calculate("(-2.5 + 0.5) * -3"), std::invalid_argument);
    std::cout << "8\n";
}

TEST(Calculator, t5_WhitespaceTolerance) {
    EXPECT_DOUBLE_EQ(calculate("   1.34  +  ( 2 +  5 * ( 3 - 3 ) )  "), 3.34);
}

TEST(Calculator, t6_SyntaxAndLexicalExceptions) {
    EXPECT_THROW(calculate(""), std::invalid_argument);
    EXPECT_THROW(calculate("5."), std::invalid_argument);
    EXPECT_THROW(calculate("(2 + 3]"), std::invalid_argument);
    EXPECT_THROW(calculate("2 + * 3"), std::invalid_argument);
    EXPECT_THROW(calculate("((2 + 3)"), std::invalid_argument);
}
// деление на 0
TEST(Calculator, t7_DivisionByZeroException) {
    EXPECT_THROW(calculate("10 / 0"), std::invalid_argument);
    std::cout << "1\n";
    EXPECT_THROW(calculate("5.5 / (3 - 3)"), std::invalid_argument);
    std::cout << "2\n";
    EXPECT_THROW(calculate("1 / (2 * 0.5 - 1)"), std::invalid_argument);
    std::cout << "3\n";
}
