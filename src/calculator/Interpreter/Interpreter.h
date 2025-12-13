#pragma once
#include "calculator/Parser/Parser.h"
#include <map>
#include <functional>

double evaluateRPN(const std::vector<Token>& rpn,
                   const std::map<std::string, std::function<double(std::vector<double>)>>& funcMap,
                   const std::map<std::string, int>& funcArity);
