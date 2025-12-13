#include <cmath>
#include <limits>

#ifdef _WIN32
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif

extern "C" EXPORT double plugin_function(double x) {
    try {
        if (x <= 0)
            return std::numeric_limits<double>::quiet_NaN();
        return std::log(x);
    } catch (...) {
        return std::numeric_limits<double>::quiet_NaN();
    }
}

extern "C" EXPORT int plugin_arity() {
    return 1;
}

extern "C" EXPORT const char* plugin_name() {
    return "ln";
}
