#include <cmath>

extern "C" double plugin_function(double x) {
    // Перевод градусов в радианы
    return x * M_PI / 180.0;
}

extern "C" int plugin_arity() {
    return 1;
}

extern "C" const char* plugin_name() {
    return "deg";
}
