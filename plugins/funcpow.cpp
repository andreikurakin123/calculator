#include <cmath>

#ifdef _WIN32
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif

extern "C" EXPORT double plugin_function(double x, double y) {
    return std::pow(x, y);
}

extern "C" EXPORT int plugin_arity() {
    return 2;
}

extern "C" EXPORT int plugin_precedence() {
    return 3;
}

extern "C" EXPORT const char* plugin_name() {
    return "^";
}