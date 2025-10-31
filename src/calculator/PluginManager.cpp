#include "PluginManager.h"
#include <filesystem>
#include <iostream>
#include <stdexcept>

namespace fs = std::filesystem;

void PluginManager::loadPlugins(const std::string& path) {
    for (const auto& entry : fs::directory_iterator(path)) {
        if (!entry.is_regular_file()) continue;

        std::string ext = entry.path().extension().string();
#ifdef __APPLE__
        if (ext != ".dylib") continue;
#elif _WIN32
        if (ext != ".dll") continue;
#else
        if (ext != ".so") continue;
#endif

        std::string file = entry.path().string();
        void* handle = nullptr;

#ifdef _WIN32
    handle = LoadLibrary(file.c_str());
        if (!handle) { std::cerr << "Cannot load " << file << "\n"; continue; }
        using arity_fn_t = int(*)();
        using func1_t = double(*)(double);
        using func2_t = double(*)(double,double);
    using name_fn_t = const char*(*)();
        auto arity_ptr = (arity_fn_t)GetProcAddress((HINSTANCE)handle, "plugin_arity");
#else
    handle = dlopen(file.c_str(), RTLD_LAZY);
        if (!handle) { std::cerr << "Cannot load " << file << ": " << dlerror() << "\n"; continue; }
        using arity_fn_t = int(*)();
        using func1_t = double(*)(double);
        using func2_t = double(*)(double,double);
    using name_fn_t = const char*(*)();
        auto arity_ptr = (arity_fn_t)dlsym(handle, "plugin_arity");
#endif

        if (!arity_ptr) {
            std::cerr << "Invalid plugin: " << file << "\n";
#ifdef _WIN32
            FreeLibrary((HINSTANCE)handle);
#else
            dlclose(handle);
#endif
            continue;
        }

        int arity = arity_ptr();

        // Получаем указатель на функцию после определения арности
#ifdef _WIN32
    void* raw_func = (void*)GetProcAddress((HINSTANCE)handle, "plugin_function");
    auto name_ptr = (name_fn_t)GetProcAddress((HINSTANCE)handle, "plugin_name");
#else
    void* raw_func = dlsym(handle, "plugin_function");
    auto name_ptr = (name_fn_t)dlsym(handle, "plugin_name");
#endif
        if (!raw_func) {
            std::cerr << "Invalid plugin (no plugin_function): " << file << "\n";
#ifdef _WIN32
            FreeLibrary((HINSTANCE)handle);
#else
            dlclose(handle);
#endif
            continue;
        }
    if (!name_ptr) {
        std::cerr << "Invalid plugin (no plugin_name): " << file << "\n";
#ifdef _WIN32
        FreeLibrary((HINSTANCE)handle);
#else
        dlclose(handle);
#endif
        continue;
    }

        Plugin p;
        p.handle = handle;
        p.arity = arity;

        // Имя функции — из экспортируемого символа plugin_name(), а не из имени файла
        const char* cname = name_ptr();
        if (!cname || std::string(cname).empty()) {
            std::cerr << "Invalid plugin (empty plugin_name): " << file << "\n";
#ifdef _WIN32
            FreeLibrary((HINSTANCE)handle);
#else
            dlclose(handle);
#endif
            continue;
        }
        p.name = std::string(cname);

        // Обёртка для std::function с корректной сигнатурой
        if (arity == 1) {
            auto f1 = reinterpret_cast<func1_t>(raw_func);
            p.func = [f1, arity](std::vector<double> args) -> double {
                if (args.size() != static_cast<size_t>(arity))
                    throw std::runtime_error("Wrong number of arguments for function");
                return f1(args[0]);
            };
        } else if (arity == 2) {
            auto f2 = reinterpret_cast<func2_t>(raw_func);
            p.func = [f2, arity](std::vector<double> args) -> double {
                if (args.size() != static_cast<size_t>(arity))
                    throw std::runtime_error("Wrong number of arguments for function");
                return f2(args[0], args[1]);
            };
        } else {
            std::cerr << "Unsupported arity (" << arity << ") in plugin: " << file << "\n";
#ifdef _WIN32
            FreeLibrary((HINSTANCE)handle);
#else
            dlclose(handle);
#endif
            continue;
        }

        loaded.push_back(p);
    }
}

void PluginManager::unloadAll() {
    for (auto& p : loaded) {
#ifdef _WIN32
        FreeLibrary((HINSTANCE)p.handle);
#else
        dlclose(p.handle);
#endif
    }
    loaded.clear();
}

std::map<std::string, Plugin> PluginManager::getFunctions() const {
    std::map<std::string, Plugin> funcs;
    for (size_t i = 0; i < loaded.size(); ++i) {
        // Регистрируем под осмысленным именем (sin, cos, sqrt, ...)
        funcs[loaded[i].name] = loaded[i];
    }
    return funcs;
}
