#pragma once
#include <string>
#include <map>
#include <functional>
#include <vector>

class CalculatorEngine {
public:
    void registerFunction(const std::string& name,
                          std::function<double(std::vector<double>)> func,
                          int arity,
                          int precedence = 0);

    double evaluate(const std::string& expression);

private:
    std::map<std::string, std::function<double(std::vector<double>)>> functions;
    std::map<std::string, int> arities;
    std::map<std::string, int> precedences;
};
