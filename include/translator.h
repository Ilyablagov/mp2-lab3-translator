#pragma once

#ifndef TRANSLATOR_H
#define TRANSLATOR_H

#include <stack>
#include <queue>
#include <string>
#include <vector>
#include <cmath>
#include <iostream>
#include <map>
#include <stdexcept>
#include <cctype>
using namespace std;
class TArithmeticExpression {
	string infix;
	string postfix;
	vector<char> lexems;
	map<char, int> priority;
	map<char, double> operands;
public:
	void Parse() {
		for (char c : infix)
			lexems.push_back(c);
	}
	void ToPostfix() {
		Parse();
		stack<char> st;		//TDynamickStack<char> st;
		char StackElem;
		for (char elem : lexems) {
			switch (elem) {
			case '(':
				st.push(elem); //st.Push(elem);
				break;
			case ')':
				StackElem = st.top(); //st.Pop(elem)
				st.pop();
				while (StackElem != '(') {
					postfix += StackElem;
					StackElem = st.top(); //st.Pop();
					st.pop();
				}
				break;
			case '+': case '-': case '*': case '/':
				while (!st.empty()) { // !st.IsEmpty()
					StackElem = st.top(); //st.Pop();
					st.pop();
					if (priority[elem] <= priority[StackElem])
						postfix += StackElem;
					else {
						st.push(StackElem); //st.Push(StackElem);
						break;
					}
				}
				st.push(elem); //st.Push(elem);
				break;
			default:
				operands.insert({ elem, 0.0 });
				postfix += elem;
			}
		}
		while (!st.empty()) { //!st.isEmpty()
			StackElem = st.top(); //st.Pop(); 
			st.pop();
			postfix += StackElem;
		}
	}
	TArithmeticExpression(string infix) :infix(infix) {
		priority = { {'+', 1}, {'-', 1}, {'*', 2}, {'/', 2} };
		ToPostfix();
	}
	string GetInfix() const {
		return infix;
	}
	string GetPostfix() const {
		return postfix;
	}
	vector<char> GetOperands() const {
		vector<char> op;
		for (const auto& elem : operands)
			op.push_back(elem.first);
		return op;
	}
	double Calculate(const map<char, double>& values) {
		for (auto& val : values) {
			try {
				operands.at(val.first) = val.second;
			}
			catch (out_of_range &e) { }
		}
		stack<double> st; //TDynamicStack<double> st;
		double leftOperand, rightOperand;
		for (char lexem : postfix) {
			switch (lexem) {
			case '+':
				rightOperand = st.top(); //st.Pop();
				st.pop();
				leftOperand = st.top(); //st.Pop();
				st.pop();
				st.push(leftOperand + rightOperand); //st.Push(leftOperand + rightOperand);
				break;
			case '-':
				rightOperand = st.top(); //st.Pop();
				st.pop();
				leftOperand = st.top(); //st.Pop();
				st.pop();
				st.push(leftOperand - rightOperand); //st.Push(leftOperand - rightOperand);
				break;
			case '*':
				rightOperand = st.top(); //st.Pop();
				st.pop();
				leftOperand = st.top(); //st.Pop();
				st.pop();
				st.push(leftOperand * rightOperand); //st.Push(leftOperand * rightOperand);
				break;
			case '/':
				rightOperand = st.top(); //st.Pop();
				st.pop();
				leftOperand = st.top(); //st.Pop();
				st.pop();
				if (rightOperand == 0)
					throw "An attempt to divide by zero!";
				st.push(leftOperand / rightOperand); //st.Push(leftOperand / rightOperand);
				break;
			default:
				st.push(operands[lexem]); //st.Push(operands[lexem]);
			}
		}
		if (st.size() != 1) {
			throw "Incorrect expression";
		}
		return st.top(); //st.Pop();
	}
};

#endif