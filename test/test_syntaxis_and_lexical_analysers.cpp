#include "gtest.h"
#include "translator.h"
#include <map>
#include <vector>
#include <string>
using namespace std;

TEST(translator, can_check_correct_expression) {
	EXPECT_NO_THROW(TArithmeticExpression expr("a+b"));
}
TEST(translator, can_check_incorrect_empty_expression) {
	EXPECT_ANY_THROW(TArithmeticExpression expr(""));
}
TEST(translator, can_check_incorrect_expression_with_empty_brackets) {
	EXPECT_ANY_THROW(TArithmeticExpression expr("()"));
}
TEST(translator, can_check_incorrect_expression_without_left_operand) {
	EXPECT_ANY_THROW(TArithmeticExpression expr("+a+b"));
}
TEST(translator, can_check_incorrect_expression_with_operator_without_right_operand) {
	EXPECT_ANY_THROW(TArithmeticExpression expr("a+b+"));
}
TEST(translator, can_check_incorrect_expression_with_operator_between_operands) {
	EXPECT_ANY_THROW(TArithmeticExpression expr("a++b"));
}
TEST(translator, can_check_incorrect_expression_with_overlapping_operands) {
	EXPECT_ANY_THROW(TArithmeticExpression expr("c + ad"));
}
TEST(translator, can_check_incorrect_expression_with_operator_with_overlapping_const_and_operand) {
	EXPECT_ANY_THROW(TArithmeticExpression expr("1a"));
}
