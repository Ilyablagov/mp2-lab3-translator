#include "gtest.h"
#include "translator.h"
#include <map>
#include <vector>
#include <string>
using namespace std;

TEST(translator, can_get_operands) {
    TArithmeticExpression expr("a+b*c");
    std::vector<string> expected = { "a", "b", "c"};
    EXPECT_EQ(expected, expr.GetOperands());
}

TEST(translator, sorts_operands_by_alphabetical_order) {
    TArithmeticExpression expr("a+c*b");
    std::vector<string> expected = { "a", "b", "c" };
    EXPECT_EQ(expected, expr.GetOperands());
}

TEST(translator, does_not_duplicate_operands) {
    TArithmeticExpression expr("a+a*a-b");
    std::vector<string> expected = { "a", "b" };
    EXPECT_EQ(expected, expr.GetOperands());
}

TEST(translator, constants_are_not_registered_as_operands) {
    TArithmeticExpression expr("a+7*4");
    std::vector<std::string> expected = { "a" };
    EXPECT_EQ(expected, expr.GetOperands());
}
