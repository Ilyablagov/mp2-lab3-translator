#include "gtest.h"
#include "translator.h"
#include <map>
#include <vector>

TEST(translator, can_calculate_simple_expression)
{
	TArithmeticExpression exp ("a+b");
	std::map<char, double> val{{'a', 2.0}, {'b', 3.0}};
	EXPECT_EQ(5.0, exp.Calculate(val));
}
TEST(translator, substraction_does_not_reverse_operand_order)
{
	TArithmeticExpression exp("a-b");
	std::map<char, double> val{ {'a', 2.0}, {'b', 5.0} };
	EXPECT_EQ(-3.0, exp.Calculate(val));
}
TEST(translator, division_does_not_reverse_operand_order)
{
	TArithmeticExpression exp("a/b");
	std::map<char, double> val{ {'a', 10.0}, {'b', 5.0} };
	EXPECT_EQ(2.0, exp.Calculate(val));
}
TEST(translator, calculate_respects_arithmetical_operations_order)
{
	TArithmeticExpression exp("a+b*c");
	std::map<char, double> val{ {'a', 3.0}, {'b', 2.0}, {'c', 5.0} };
	EXPECT_EQ(13.0, exp.Calculate(val));
}
TEST(translator, calculate_can_alter_operations_order_via_brackets)
{
	TArithmeticExpression exp("(a+b)*c");
	std::map<char, double> val{ {'a', 3.0}, {'b', 2.0}, {'c', 5.0} };
	EXPECT_EQ(25.0, exp.Calculate(val));
}
TEST(translator, can_calculate_complex_expression) {
	TArithmeticExpression expr("(a+b)*c-d/e+f");
	std::map<char, double> values = { {'a', 6.0}, {'b', 3.0}, {'c', 7.0}, {'d', 12.0}, {'e', 2.0}, {'f', 1.0} };
	EXPECT_DOUBLE_EQ(58.0, expr.Calculate(values));
}
TEST(translator, can_calculate_fractional_result) {
	TArithmeticExpression expr("a/b");
	std::map<char, double> values = { {'a', 6.0}, {'b', 8.0} };
	EXPECT_DOUBLE_EQ(0.75, expr.Calculate(values));
}
TEST(translator, cant_divide_by_zero) {
	TArithmeticExpression expr("a/b");
	std::map<char, double> values = { {'a', 1.0}, {'b', 0.0} };
	EXPECT_ANY_THROW(expr.Calculate(values));
}
