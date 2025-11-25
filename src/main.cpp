#include "calculator/Calculator.h"
#include "calculator/PluginManager.h"
#include "terminal/Console.h"
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

int main() {
    try {
        PluginManager pm;

        // Автоопределяем путь к папке plugins относительно запускаемого файла
        fs::path exePath = fs::current_path();
        fs::path pluginsPath = exePath / "plugins";

        if(!fs::exists(pluginsPath) || !fs::is_directory(pluginsPath)) {
            std::cerr << "Папка с плагинами не найдена: " << pluginsPath << "\n";
            return 1;
        }

        // Загружаем плагины
        pm.loadPlugins(pluginsPath.string());

        CalculatorEngine engine;
        for(auto& [name, plugin] : pm.getFunctions()) {
            engine.registerFunction(name, plugin.func, plugin.arity);
        }

        // Запуск консольного интерфейса
        ConsoleInterface ui(engine);
        ui.run();

        // Очистка ресурсов плагинов
        pm.unloadAll();
    } 
    catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
