#pragma once
#include "../calculator/Calculator.h"
#include <string>

class ConsoleInterface {
public:
    explicit ConsoleInterface(CalculatorEngine& engine);
    void run();
private:
    CalculatorEngine& engine;
};
