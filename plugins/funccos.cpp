#include <cmath>

extern "C" double plugin_function(double x) {
    return std::cos(x);
}

extern "C" int plugin_arity() {
    return 1;
}

extern "C" const char* plugin_name() {
    return "cos";
}
