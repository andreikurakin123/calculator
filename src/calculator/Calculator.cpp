#include "Calculator.h"
#include "Parser.h"
#include "Interpreter.h"
#include <stdexcept>

void CalculatorEngine::registerFunction(const std::string& name,
                                        std::function<double(std::vector<double>)> func,
                                        int arity) {
    functions[name] = func;
    arities[name] = arity;
}

double CalculatorEngine::evaluate(const std::string& expression) {
    auto tokens = tokenize(expression);
    auto rpn = toRPN(tokens, arities);
    return evaluateRPN(rpn, functions, arities);
}
