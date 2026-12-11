#include "stdafx.h"
#include "Calculator.h"
#include <sstream>

bool GetPostFix(string infixExpression,string &postfixExpression)
{
	bool rt=true;

	string::iterator i = infixExpression.begin();
	string::iterator start = infixExpression.begin();
	string::iterator end;

	vector<char> stack;

	for (; i != infixExpression.end(); ++i)
	{
		// 연산자 아닐경우에 패스
		if (simbols.find(*i) == string::npos)
		{
			postfixExpression += *i;
			continue;
		}

		// 연산자 처리
		postfixExpression += " ";
		switch (*i)
		{
		case '(': stack.push_back('('); break;
		case ')': 
			while (stack.back() != '(')
			{
				postfixExpression += stack.back();
				postfixExpression += " ";
				stack.pop_back();
			}
			stack.pop_back();
			break;
		case '+':
		case '-':
			while(stack.size() != 0 && stack.back() != '(')
			{
				postfixExpression += stack.back();
				postfixExpression += " ";
				stack.pop_back();
			}
			stack.push_back(*i);
			break;
		case '*':
		case '/':
			while(stack.size() != 0 && (stack.back() == '*' || stack.back() == '/'))
			{
				postfixExpression += stack.back();
				postfixExpression += " ";
				stack.pop_back();
			}
			stack.push_back(*i);
			break;
		case ' ': break;

		default:
			rt = false;//error//
			break;
		}
		postfixExpression += " ";
	}

	size_t stackSize = stack.size();
	for (size_t i = 0; i < stackSize; ++i)
	{
		postfixExpression += " ";
		postfixExpression += stack.back();
		stack.pop_back();
	}

	return rt;
}

BOOL Calculate(const string postfixExpression,double & val)
{
	BOOL rt = TRUE;
	val = 0;
	vector<double> stack;
	string str = "dumy";

	stringstream temp(postfixExpression);
	while(!temp.eof())
	{
		temp >> str;
		if(simbols.find(str) == string::npos)
		{
			double dtemp;
			stringstream(str) >> dtemp;
			stack.push_back(dtemp);
		}
		else
		{
			double d1, d2;
			int size = stack.size();
			if(size == 0)
				return FALSE;
			d2 = stack.back();
			stack.pop_back();
			if(stack.empty() == false)
			{
				d1 = stack.back();
				stack.pop_back();
				switch (simbols[simbols.find(str)])
				{
				case '+':
					stack.push_back(d1 + d2); break;
				case '-':
					stack.push_back(d1 - d2); break;
				case '*':
					stack.push_back(d1 * d2); break;
				case '/':
					stack.push_back(d1 / d2); break;
				}
			}
			else
			{
				switch (simbols[simbols.find(str)])
				{
				case '*':
				case '/':
				case '+':
					stack.push_back(d2); break;
				case '-':
					stack.push_back(0 - d2); break;
				default:
					return FALSE;
				}
			}
		}
	}
	val = stack.back();
	return TRUE;
}