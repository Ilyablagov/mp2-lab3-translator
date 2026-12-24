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

enum class LexType 
{ 
	UNKNOWN, 
	OPERAND, 
	OPERATOR, 
	OPEN_BRACKET, 
	CLOSE_BRACKET 
};

class TArithmeticExpression {
	string infix;
	string postfix;
	vector<char> lexems;
	vector<char> postfixlexems;
	map<char, int> priority;
	map<char, double> operands;

public:
	void Parse() {
		for (char c : infix)
			this->lexems.push_back(c);
	}
	void ToPostfix() {
		Parse();
		stack<char> st;		//TDynamickStack<char> st;
		char StackElem;
		for (char elem : this->lexems) {
			switch (elem) {
			case '(':
				st.push(elem); //st.Push(elem);
				break;
			case ')':
				StackElem = st.top(); //st.Pop(elem)
				st.pop();
				while (StackElem != '(') {
					this->postfix += StackElem;
					StackElem = st.top(); //st.Pop();
					st.pop();
				}
				break;
			case '+': case '-': case '*': case '/':
				while (!st.empty()) { // !st.IsEmpty()
					StackElem = st.top(); //st.Pop();
					st.pop();
					if (this->priority[elem] <= this->priority[StackElem])
						this->postfix += StackElem;
					else {
						st.push(StackElem); //st.Push(StackElem);
						break;
					}
				}
				st.push(elem); //st.Push(elem);
				break;
			default:
				this->operands.insert({ elem, 0.0 });
				this->postfix += elem;
			}
		}
		while (!st.empty()) { //!st.isEmpty()
			StackElem = st.top(); //st.Pop(); 
			st.pop();
			this->postfix += StackElem;
		}
	}
	TArithmeticExpression(string infix) :infix(infix) {
		this->priority = { {'+', 1}, {'-', 1}, {'*', 2}, {'/', 2} };
		ToPostfix();
	}
	string GetInfix() const {
		return this->infix;
	}
	string GetPostfix() const {
		return this->postfix;
	}
	vector<char> GetOperands() const {
		vector<char> op;
		for (const auto& elem : this->operands)
			op.push_back(elem.first);
		return op;
	}
	double Calculate(const map<char, double>& values) {
		for (auto& val : values) {
			try {
				this->operands.at(val.first) = val.second;
			}
			catch (out_of_range &e) { }
		}
		stack<double> st; //TDynamicStack<double> st;
		double leftOperand, rightOperand;
		for (char lexem : this->postfix) {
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
				st.push(this->operands[lexem]); //st.Push(operands[lexem]);
			}
		}
		if (st.size() != 1) {
			throw "Incorrect expression";
		}
		return st.top(); //st.Pop();
	}
	/*bool IsOperator(const std::string& s) const {
		return s == "+" || s == "-" || s == "*" || s == "/";
	}
	bool IsOpenBracket(const std::string& s) const { return s == "("; }
	bool IsCloseBracket(const std::string& s) const { return s == ")"; }

	LexType GetType(const std::string& s) const {
		if (IsOperator(s))     return LexType::OPERATOR;
		if (IsOpenBracket(s))  return LexType::OPEN_BRACKET;
		if (IsCloseBracket(s)) return LexType::CLOSE_BRACKET;
		return LexType::OPERAND;
	}

	// ---------- Лексический анализ ----------
	// Строка -> последовательность лексем. Группирует числа и идентификаторы,
	// отбрасывает пробелы, бросает исключение на недопустимом символе.
	void LexicalAnalyser() {
		size_t i = 0;
		while (i < infix.size()) {
			char c = infix[i];
			if (isspace(static_cast<unsigned char>(c))) { ++i; continue; }

			if (IsOperator(std::string(1, c)) || c == '(' || c == ')') {
				lexems.push_back(std::string(1, c));
				++i;
				continue;
			}
			if (isalpha(static_cast<unsigned char>(c))) {
				std::string token;
				while (i < infix.size() &&
					(isalnum(static_cast<unsigned char>(infix[i])) || infix[i] == '_')) {
					token += infix[i]; ++i;
				}
				lexems.push_back(token);
				continue;
			}
			if (isdigit(static_cast<unsigned char>(c))) {
				std::string token;
				bool hasPoint = false;
				while (i < infix.size() && (isdigit(static_cast<unsigned char>(infix[i])) || infix[i] == '.')) {
					if (infix[i] == '.') {
						if (hasPoint)
							throw std::invalid_argument("Лишняя точка в числе: " + token);
						hasPoint = true;
					}
					token += infix[i]; ++i;
				}
				if (token.back() == '.')
					throw std::invalid_argument("Некорректное число: " + token);
				lexems.push_back(token);
				continue;
			}
			throw std::invalid_argument(std::string("Недопустимый символ: ") + c);
		}
	}

	// ---------- Синтаксический анализ ----------
	// Проверяет допустимость порядка лексем и баланс скобок по конечному автомату:
	// каждая пара «предыдущий тип -> текущий тип» либо разрешена, либо — ошибка.
	void SyntaxisAnalysis() const {
		if (lexems.empty())
			throw std::invalid_argument("Пустое выражение");

		int balance = 0;
		LexType prev = LexType::UNKNOWN;

		for (const auto& lex : lexems) {
			LexType cur = GetType(lex);
			switch (cur) {
			case LexType::OPEN_BRACKET:
				++balance;
				// операнд или ')' перед '(' — пропущен оператор: a(b), (a)b...
				if (prev == LexType::OPERAND || prev == LexType::CLOSE_BRACKET)
					throw std::invalid_argument("Пропущен оператор перед '('");
				break;
			case LexType::CLOSE_BRACKET:
				--balance;
				if (balance < 0)
					throw std::invalid_argument("Лишняя закрывающая скобка");
				// '(' или оператор перед ')' — пустые скобки, висячий оператор: (), (a+)
				if (prev == LexType::OPERATOR || prev == LexType::OPEN_BRACKET)
					throw std::invalid_argument("Пустые скобки или оператор без операнда");
				break;
			case LexType::OPERATOR:
				// начало строки, другой оператор или '(' — нет левого операнда: +a, a++b, (+
				if (prev == LexType::UNKNOWN || prev == LexType::OPERATOR ||
					prev == LexType::OPEN_BRACKET)
					throw std::invalid_argument("Оператор без левого операнда");
				break;
			case LexType::OPERAND:
				// два операнда подряд или операнд сразу после ')': ab, (a+b)c
				if (prev == LexType::OPERAND || prev == LexType::CLOSE_BRACKET)
					throw std::invalid_argument("Пропущен оператор между операндами");
				break;
			default:
				break;
			}
			prev = cur;
		}
		if (balance != 0)
			throw std::invalid_argument("Незакрытая скобка");
		if (prev != LexType::OPERAND && prev != LexType::CLOSE_BRACKET)
			throw std::invalid_argument("Выражение не завершается операндом");
	}*/

};

#endif