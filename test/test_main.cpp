#include "gtest.h"
#include "translator.h"
#include <map>
#include <vector>
#include <string>

int main(int argc, char** argv) {
	using namespace std;
	while (true) {
		try {
			string exprStr;
			cout << "Input expression :";
			cin >> exprStr;
			TArithmeticExpression expr(exprStr);
			cout << expr.GetPostfix() << endl;
			vector<string> operands = expr.GetOperands();
			map<string, double> values;
			double val;
			for (const auto& op : operands) {
				cout << "Input value of " << op << ": ";
				cin >> val;
				values[op] = val;
			}
			cout << expr.Calculate(values) << endl;
		}
		catch (...) { std::cout << "something went wrong" << endl; }

		break;
	}
	//cout << expr.GetInfix() << endl;
	//cout << expr.GetPostfix() << endl;
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}