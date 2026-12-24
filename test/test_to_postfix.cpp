#include "gtest.h"
#include "translator.h"
#include <map>
#include <vector>

TEST(translator, can_form_expression) {
	EXPECT_NO_THROW(TArithmeticExpression expr("a+b"));
}
TEST(translator, can_form_expression_with_brackets) {
	EXPECT_NO_THROW(TArithmeticExpression expr("(a+b)"));
}
TEST(translator, can_get_infix) {
	TArithmeticExpression exp("a+b");
	EXPECT_EQ("a+b", exp.GetInfix());
}
TEST(translator, can_translate_simple_expression_to_postfix)
{
	TArithmeticExpression exp ("a+b");
	EXPECT_EQ("ab+", exp.GetPostfix());
}
TEST(translator, accounts_for_arithmetical_operations_order)
{
	TArithmeticExpression exp("a+b*c");
	EXPECT_EQ("abc*+", exp.GetPostfix());
}
TEST(translator, same_priority_remains_associative)
{
	TArithmeticExpression exp("a-b+c");
	EXPECT_EQ("ab-c+", exp.GetPostfix());
}
TEST(translator, brackets_can_alter_order)
{
	TArithmeticExpression exp("(a+b)*c");
	EXPECT_EQ("ab+c*", exp.GetPostfix());
}
TEST(translator, can_translate_complex_expression_to_postfix) {
	TArithmeticExpression expr("(a+b)*c-d/e+f");
	EXPECT_EQ("ab+c*de/-f+", expr.GetPostfix());
}
//Реализовать потом:
/*TEST(translator, cant_form_expression_with_unclosed_brackets) {
	EXPECT_ANY_THROW(TArithmeticExpression expr("(a+b"));
}
TEST(translator, cant_form_expression_with_unopened_brackets) {
	EXPECT_ANY_THROW(TArithmeticExpression expr("a+b)"));
}*/