#include "Console.h"
#include <iostream>
#include <exception>

ConsoleInterface::ConsoleInterface(CalculatorEngine& eng) : engine(eng) {}

void ConsoleInterface::run() {
    std::string input;
    std::cout << "Calculator ready. Type 'exit' to quit.\n";
    while(true) {
        std::cout << "> ";
        if(!std::getline(std::cin,input)) break;
        if(input=="exit") break;
        try {
            double result = engine.evaluate(input);
            std::cout << "= " << result << "\n";
        } catch(const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
        }
    }
}
