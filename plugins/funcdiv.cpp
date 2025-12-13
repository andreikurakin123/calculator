#include <cmath>
#include <limits>

#ifdef _WIN32
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif

extern "C" EXPORT double plugin_function(double a, double b) {
    try {
        if (b == 0)
            return std::numeric_limits<double>::quiet_NaN();
        return a / b;
    } catch (...) {
        return std::numeric_limits<double>::quiet_NaN();
    }
}

extern "C" EXPORT int plugin_arity() {
    return 2;
}

extern "C" EXPORT int plugin_precedence() {
    return 2;
}

extern "C" EXPORT const char* plugin_name() {
    return "/";
}
