#pragma once
#include <map>
#include <string>
#include <functional>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

struct Plugin {
    void* handle;
    std::function<double(std::vector<double>)> func;
    int arity;
    int precedence;
    std::string name;
};

class PluginManager {
public:
    void loadPlugins(const std::string& path);
    void unloadAll();
    std::map<std::string, Plugin> getFunctions() const;

private:
    std::vector<Plugin> loaded;
};
