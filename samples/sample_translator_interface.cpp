#include <stack>
#include <queue>
#include <string>
#include <vector>
#include <cmath>
#include <iostream>
#include <map>
#include "translator.h"
using namespace std;
int main()
{
	setlocale(LC_ALL, "Russian");
	string exprStr;
	cout << "Enter_expression :";
	cin >> exprStr;
	TArithmeticExpression expr(exprStr);
	cout << expr.GetInfix() << endl;
	cout << expr.GetPostfix() << endl;
	vector<char> operands = expr.GetOperands();
	map<char, double> values;
	double val;
	for (const auto& op : operands) {
		cout << "Ënter value of " << op << ": ";
		cin >> val;
		values[op] = val;
	}
	cout << expr.Calculate(values) << endl;
}