#include <cmath>
#include <stdexcept>

extern "C" double plugin_function(double x) {
    if (x <= 0)
        throw std::runtime_error("ln: аргумент <= 0");
    return std::log(x);
}

extern "C" int plugin_arity() {
    return 1;
}

extern "C" const char* plugin_name() {
    return "ln";
}
