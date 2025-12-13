#include <cmath>

#ifdef _WIN32
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif

extern "C" EXPORT double plugin_function(double x) {
    return std::cos(x);
}

extern "C" EXPORT int plugin_arity() {
    return 1;
}

extern "C" EXPORT const char* plugin_name() {
    return "cos";
}
