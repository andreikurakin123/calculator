#include "calculator/Calculator/Calculator.h"
#include "calculator/PluginManager/PluginManager.h"
#include "terminal/Console.h"
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

int main() {
    try {
        PluginManager pm;


        fs::path searchPath = fs::current_path();
        if (fs::exists(searchPath / "bin")) {
            searchPath = searchPath / "bin";
        }

        pm.loadPlugins(searchPath.string());

        CalculatorEngine engine;
        for(auto& [name, plugin] : pm.getFunctions()) {
            engine.registerFunction(name, plugin.func, plugin.arity, plugin.precedence);
        }

        ConsoleInterface ui(engine);
        ui.run();

        pm.unloadAll();
    } 
    catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
