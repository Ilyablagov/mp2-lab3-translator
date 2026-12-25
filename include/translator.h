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

/*enum class LexType
{ 
	UNKNOWN, 
	OPERAND, 
	OPERATOR, 
	OPEN_BRACKET, 
	CLOSE_BRACKET 
};*/

class TArithmeticExpression {
	string infix;
	string postfix;
	vector<string> lexems;
	vector<string> postfixlexems;
	map<char, int> priority = { {'+', 1}, {'-', 1}, {'*', 2}, {'/', 2} };;
	map<string, double> operands;

	bool is_operator(const string& s) const{
		return (s == "+" || s == "-" || s == "*" || s == "/");
	}
	bool is_const(const string& s) const {
		return isdigit(static_cast<unsigned char>(s[0]));
	}
public:
	void Parse() {
		for (size_t i = 0; i < infix.size(); i++) {
			char c = infix[i];
			if (isspace(static_cast<unsigned char>(c)))
				continue;
			if (isdigit(static_cast<unsigned char>(c))) {
				string num;
				bool point_flag = false;
				while (i < infix.size() && (isdigit(static_cast<unsigned char>(infix[i])) || infix[i] == '.')) {
					if (infix[i] == '.') {
						if (point_flag == true)
							throw invalid_argument("Error: to many points in the number");
						point_flag = true;
					}
					num += infix[i];
					i++;
				}
				i--;
				if (num.back() == '.')
					throw invalid_argument("Error: a number ends with point");
				lexems.push_back(num);
			}
			else {
				lexems.push_back(string(1, c));
			}
		}
	}
	void ToPostfix() {
		/*Parse();
		stack<char> st;		//TDynamicStack<char> st;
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
		}*/
		stack<string> st;		//TDynamicStack<char> st;
		for (const string lexem : this->lexems) {
			if (lexem == "(") {
				st.push(lexem); //st.Push(elem);
			}
			else if (lexem == ")") {
				while (!st.empty() && st.top() != "(") {
					this->postfixlexems.push_back(st.top());
					st.pop();
				}
				if (st.empty())
					throw invalid_argument("Error: unopened bracket present");
				st.pop();
			}
			else if (is_operator(lexem)) {
				while (!st.empty() && st.top() != "(" && priority.at(st.top()[0]) >= priority.at(lexem[0])) {
					this->postfixlexems.push_back(st.top());
					st.pop();
				}
				st.push(lexem);
			}
			else {
				this->postfixlexems.push_back(lexem);
				if (!is_const(lexem))
					operands[lexem] = 0.0;
			}
		}
		while (!st.empty()) {
			if (st.top() == "(")
				throw invalid_argument("Error: unclosed bracket present");
			this->postfixlexems.push_back(st.top());
			st.pop();
		}
		for (size_t i = 0; i < postfixlexems.size(); ++i) {
			if (i > 0) postfix += ' ';
			this->postfix += postfixlexems[i]; //Поскольку лексемы теперь не односимвольные, выражения типа 1-11 и 11-1 в обратной польской форме могут выглядеть одинаково. Поэтому в обратную польскую форму добавляется вывод через пробел
		}
	}
	TArithmeticExpression(const string& infix) : infix(infix) {
		Parse();
		ToPostfix();
	}
	string GetInfix() const {
		return this->infix;
	}
	string GetPostfix() const {
		return this->postfix;
	}
	vector<string> GetOperands() const {
		vector<string> op;
		for (const auto& elem : this->operands)
			op.push_back(elem.first);
		return op;
	}
	double Calculate(const map<string, double>& values) {
		for (const auto& val : values) {
			if (operands.find(val.first) == operands.end())
				throw invalid_argument("Неизвестный операнд: " + val.first);
			operands[val.first] = val.second;
		}
		stack<double> st; //TDynamicStack<double> st;
		for (string& lexem : this->postfixlexems) {
			if (is_const(lexem)) {
				st.push(stod(lexem));
			}
			else if (is_operator(lexem)) {
				double rightOperand = st.top();
				st.pop();
				double leftOperand = st.top();
				st.pop();
				switch (lexem[0]) {
				case '+':
					st.push(leftOperand + rightOperand);
					break; //st.Push(leftOperand + rightOperand);
				case '-':
					st.push(leftOperand - rightOperand); //st.Push(leftOperand - rightOperand);
					break;
				case '*':
					st.push(leftOperand * rightOperand); //st.Push(leftOperand * rightOperand);
					break;
				case '/':
					if (rightOperand == 0)
						throw invalid_argument("An attempt to divide by zero!");
					st.push(leftOperand / rightOperand); //st.Push(leftOperand / rightOperand);
					break;
				}
			}
			else {
				st.push(this->operands.at(lexem));   // переменная — из словаря значений
			}
		}
		if (st.size() != 1) {
			throw invalid_argument("Incorrect expression");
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