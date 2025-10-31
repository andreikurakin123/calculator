#include <cmath>
#include <stdexcept>

extern "C" double plugin_function(double x) {
    if (x < 0)
        throw std::runtime_error("sqrt: отрицательный аргумент");
    return std::sqrt(x);
}

extern "C" int plugin_arity() {
    return 1;
}

extern "C" const char* plugin_name() {
    return "sqrt";
}
