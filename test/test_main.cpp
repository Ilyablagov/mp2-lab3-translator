#include "gtest.h"
#include "translator.h"
#include <map>
#include <vector>

int main(int argc, char** argv) {
	using namespace std;
	string exprStr;
	cout << "Input expression :";
	cin >> exprStr;
	TArithmeticExpression expr(exprStr);
	cout << expr.GetInfix() << endl;
	cout << expr.GetPostfix() << endl;
	vector<char> operands = expr.GetOperands();
	map<char, double> values;
	double val;
	for (const auto& op : operands) {
		cout << "Input value of " << op << ": ";
		cin >> val;
		values[op] = val;
	}
	cout << expr.Calculate(values) << endl;
	cout << expr.GetInfix() << endl;
	cout << expr.GetPostfix() << endl;
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}