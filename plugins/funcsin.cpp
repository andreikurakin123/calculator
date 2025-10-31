#include <cmath>

extern "C" double plugin_function(double x) {
    return std::sin(x);
}

extern "C" int plugin_arity() {
    return 1; // один аргумент
}

extern "C" const char* plugin_name() {
    return "sin";
}
