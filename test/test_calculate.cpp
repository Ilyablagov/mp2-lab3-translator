#include "gtest.h"
#include "translator.h"
#include <map>
#include <vector>
#include <string>
using namespace std;

TEST(translator, can_calculate_simple_expression) {
	TArithmeticExpression exp("a+b");
	map<string, double> val { {"a", 2.0}, {"b", 3.0} };
	EXPECT_DOUBLE_EQ(5.0, exp.Calculate(val));
}
TEST(translator, substraction_does_not_reverse_operand_order)
{
	TArithmeticExpression exp("a-b");
	map<string, double> val { {"a", 2.0}, {"b", 5.0}};
	EXPECT_DOUBLE_EQ(-3.0, exp.Calculate(val));
}
TEST(translator, division_does_not_reverse_operand_order)
{
	TArithmeticExpression exp("a/b");
	map<string, double> val { {"a", 10.0}, {"b", 5.0}};
	EXPECT_EQ(2.0, exp.Calculate(val));
}
TEST(translator, calculate_respects_arithmetical_operations_order)
{
	TArithmeticExpression exp("a+b*c");
	map<string, double> val{ {"a", 3.0}, {"b", 2.0}, {"c", 5.0}};
	EXPECT_EQ(13.0, exp.Calculate(val));
}
TEST(translator, calculate_can_alter_operations_order_via_brackets)
{
	TArithmeticExpression exp("(a+b)*c");
	map<string, double> val{ {"a", 3.0}, {"b", 2.0}, {"c", 5.0}};
	EXPECT_EQ(25.0, exp.Calculate(val));
}
TEST(translator, can_calculate_complex_expression) {
	TArithmeticExpression expr("(a+b)*c-d/e+f");
	map<string, double> values = { {"a", 6.0}, {"b", 3.0}, {"c", 7.0}, {"d", 12.0}, {"e", 2.0}, {"f", 1.0} };
	EXPECT_DOUBLE_EQ(58.0, expr.Calculate(values));
}
TEST(translator, can_calculate_fractional_result) {
	TArithmeticExpression expr("a/b");
	map<string, double> values = { {"a", 6.0}, {"b", 8.0} };
	EXPECT_DOUBLE_EQ(0.75, expr.Calculate(values));
}
TEST(translator, cant_divide_by_zero) {
	TArithmeticExpression expr("a/b");
	map<string, double> values = { {"a", 1.0}, {"b", 0.0} };
	EXPECT_ANY_THROW(expr.Calculate(values));
}
TEST(translator, can_calculate_expression_of_constants_only) {
	TArithmeticExpression expr("2.5*4+1");
	EXPECT_DOUBLE_EQ(11.0, expr.Calculate({}));
}
TEST(translator, can_calculate_with_integer_constants) {
	TArithmeticExpression expr("a*2+5");
	map<string, double> values = { {"a", 3.0} };
	EXPECT_DOUBLE_EQ(11.0, expr.Calculate(values));
}

TEST(translator, can_calculate_with_fractional_constants) {
	TArithmeticExpression expr("a+2.5*b-1.5");
	std::map<std::string, double> values = { {"a", 1.0}, {"b", 2.0} };
	// 1 + 2.5*2 - 1.5 = 4.5
	EXPECT_DOUBLE_EQ(4.5, expr.Calculate(values));
}
