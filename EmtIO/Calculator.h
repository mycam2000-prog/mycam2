#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <string>
#include <vector>
using namespace std;

const string simbols = "(+-*/) ";

bool GetPostFix(string infixExpression,string &postfixExpression);
BOOL Calculate(const string postfixExpression,double & val);

#endif