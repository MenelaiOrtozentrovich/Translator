#include "gtest/gtest.h"
#include "expression.h"

TEST(Translator, CanBe) {
    Expression expr("x=5");
    bool flag = expr.is_correct();
    EXPECT_EQ(flag, 1);
}
