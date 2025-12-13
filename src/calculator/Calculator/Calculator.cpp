#include "Calculator.h"
#include "calculator/Parser/Parser.h"
#include "calculator/Interpreter/Interpreter.h"
#include <stdexcept>

void CalculatorEngine::registerFunction(const std::string& name,
                                        std::function<double(std::vector<double>)> func,
                                        int arity,
                                        int precedence) {
    functions[name] = func;
    arities[name] = arity;
    precedences[name] = precedence;
}

double CalculatorEngine::evaluate(const std::string& expression) {
    auto tokens = tokenize(expression);
    auto rpn = toRPN(tokens, arities, precedences);
    return evaluateRPN(rpn, functions, arities);
}
