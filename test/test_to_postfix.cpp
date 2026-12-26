#include "gtest.h"
#include "translator.h"
#include <map>
#include <vector>
#include <string>

TEST(translator, can_form_expression) {
	EXPECT_NO_THROW(TArithmeticExpression expr("a+b"));
}
TEST(translator, can_form_expression_with_brackets) {
	EXPECT_NO_THROW(TArithmeticExpression expr("(a+b)"));
}
TEST(translator, cant_form_expression_with_unclosed_brackets) {
	EXPECT_ANY_THROW(TArithmeticExpression expr("(a+b"));
}
TEST(translator, cant_form_expression_with_unopened_brackets) {
	EXPECT_ANY_THROW(TArithmeticExpression expr("a+b)"));
}
TEST(translator, cant_form_expression_with_service_symbol_as_variable) {
	EXPECT_ANY_THROW(TArithmeticExpression expr(".+a"));
}
TEST(translator, cant_form_expression_of_service_symbols) {
	EXPECT_ANY_THROW(TArithmeticExpression expr("!+="));
}
/*TEST(translator, cant_form_expression_with_digit_variable) {
	EXPECT_ANY_THROW(TArithmeticExpression expr("1a+b"));
}*/
TEST(translator, cant_form_expression_with_equality_sign) {
	EXPECT_ANY_THROW(TArithmeticExpression expr("a=b"));
}
TEST(translator, can_get_infix) {
	TArithmeticExpression exp("a+b");
	EXPECT_EQ("a+b", exp.GetInfix());
}
TEST(translator, can_translate_simple_expression_to_postfix) {
	TArithmeticExpression expr("a+b");
	EXPECT_EQ("a b +", expr.GetPostfix());
}
TEST(translator, accounts_for_arithmetical_operations_order)
{
	TArithmeticExpression exp("a+b*c");
	EXPECT_EQ("a b c * +", exp.GetPostfix());
}
TEST(translator, same_priority_remains_associative)
{
	TArithmeticExpression exp("a-b+c");
	EXPECT_EQ("a b - c +", exp.GetPostfix());
}
TEST(translator, brackets_can_alter_order)
{
	TArithmeticExpression exp("(a+b)*c");
	EXPECT_EQ("a b + c *", exp.GetPostfix());
}
TEST(translator, can_translate_complex_expression_to_postfix) {
	TArithmeticExpression expr("(a+b)*c-d/e+f");
	EXPECT_EQ("a b + c * d e / - f +", expr.GetPostfix());
}
TEST(translator, can_work_with_constants) {
	TArithmeticExpression expr("12+5");
	EXPECT_EQ("12 5 +", expr.GetPostfix());
}
TEST(translator, can_work_with_constants_and_operands) {
	TArithmeticExpression expr("5*a");
	EXPECT_EQ("5 a *", expr.GetPostfix());
}
TEST(translator, can_work_with_float_constants_and_operands) {
	TArithmeticExpression expr("2.5*a");
	EXPECT_EQ("2.5 a *", expr.GetPostfix());
}