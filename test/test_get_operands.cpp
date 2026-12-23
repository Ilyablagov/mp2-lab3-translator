#include "gtest.h"
#include "translator.h"
#include <map>
#include <vector>
TEST(translator, can_get_operands) {
    TArithmeticExpression expr("a+b*c");
    std::vector<char> expected = { 'a', 'b', 'c' };
    EXPECT_EQ(expected, expr.GetOperands());
}

TEST(translator, sorts_operands) {
    TArithmeticExpression expr("a+c*b");
    std::vector<char> expected = { 'a', 'b', 'c' };
    EXPECT_EQ(expected, expr.GetOperands());
}

TEST(translator, does_not_duplicate_operands) {
    TArithmeticExpression expr("a+a*a-b");
    std::vector<char> expected = { 'a', 'b' };
    EXPECT_EQ(expected, expr.GetOperands());
}