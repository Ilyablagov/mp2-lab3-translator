#pragma once
#include <string>
#include <vector>
class TArithmeticExpression {
	string infix;
	string postfix;
	vector<char> lexems;
	map<char, int> priority;
	map<char, double> operands;

	void Pasrse();
	void ToPostfix();
public:
	TArithmeticExpression(string infix);
	string GetInfix() const {
		return infix;
	}
	string GetPostfix() const {
		return postfix;
	}
	vector<char> GetOperands() const;
	double Calculate(const map<char, double>& values);
};