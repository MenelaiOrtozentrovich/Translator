#include "gtest/gtest.h"
#include "translator.h"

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
    EXPECT_EQ(translator(".5"), State::ERROR);      // Точка без целой части (состояние 0 -> ERROR)
    EXPECT_EQ(translator("12."), State::ERROR);     // Точка без дробной части (остается в состоянии 3)
    EXPECT_EQ(translator("1.2.3"), State::ERROR);   // Две точки в одном числе (состояние 6 -> ERROR)
    EXPECT_EQ(translator("1.a"), State::ERROR);     // Буква сразу после точки (состояние 3 -> ERROR)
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

TEST(Vocabulary, t6_BinaryOperatorsAndAssignments) {
    EXPECT_EQ(translator("a + b - c * d / e"), State::SUCCESS);
    EXPECT_EQ(translator("a = b = c = 10.5"), State::SUCCESS);
    EXPECT_EQ(translator("*5"), State::ERROR);      // '*' и '/' не могут быть унарными в состоянии 0
    EXPECT_EQ(translator("/x"), State::ERROR);
    EXPECT_EQ(translator("= 5"), State::ERROR);     // '=' в начале выражения
}

TEST(Vocabulary, t7_BracketsAndNesting) {
    EXPECT_EQ(translator("(5)"), State::SUCCESS);
    EXPECT_EQ(translator("[x]"), State::SUCCESS);
    EXPECT_EQ(translator("{1.5}"), State::SUCCESS);
    EXPECT_EQ(translator("({[a]})"), State::SUCCESS);
    EXPECT_EQ(translator("()"), State::ERROR);      // Пустые скобки
    EXPECT_EQ(translator("(5)(6)"), State::ERROR);  // Две скобки подряд без оператора
}

TEST(Vocabulary, t8_WhitespaceHandling) {
    EXPECT_EQ(translator("   x   =   12.5  +   y  "), State::SUCCESS);
    EXPECT_EQ(translator(""), State::ERROR);        // Пустая строка
    EXPECT_EQ(translator("     "), State::ERROR);   // Только пробелы
}

TEST(Vocabulary, t9_ForbiddenCharacters) {
    EXPECT_EQ(translator("a @ b"), State::ERROR);
    EXPECT_EQ(translator("x_1"), State::ERROR);     // Подчеркивание не входит в a-zA-Z
    EXPECT_EQ(translator("5;"), State::ERROR);
    EXPECT_EQ(translator("a ^ b"), State::ERROR);
}
/*
//--------------------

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