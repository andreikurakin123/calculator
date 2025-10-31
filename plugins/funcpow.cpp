#include <cmath>

extern "C" double plugin_function(double x, double y) {
    return std::pow(x, y);
}

extern "C" int plugin_arity() {
    return 2; // два аргумента: основание и степень
}

extern "C" const char* plugin_name() {
    return "pow";
}