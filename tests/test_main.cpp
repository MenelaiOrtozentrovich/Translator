#include "gtest/gtest.h"

/*
void test_lexical_translator() {
    assert(translator("x = y = 5") == State::SUCCESS);
    assert(translator("-12.34 + (+x * [y - {3.5 / 2}])") == State::SUCCESS);
    assert(translator("((a + b))") == State::SUCCESS);
	
    assert(translator("5.") == State::ERROR);          // Нет цифр после точки (остались в состоянии 3)
    assert(translator("x = ") == State::ERROR);        // Обрыв после '=' (остались в состоянии 4)
    assert(translator("5 + -3") == State::ERROR);      // После бинарного '+' в состоянии 4 не разрешен унарный '-' без скобок
    assert(translator("(x + 1] ") == State::ERROR);    // Несовпадение типов скобок
}
*/

int main(int argc, char** argv) {
	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}