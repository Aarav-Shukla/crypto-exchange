#include <pybind11/pybind11.h>

PYBIND11_MODULE(exchange_native, module) {
    module.attr("version") = EXCHANGE_VERSION;
}
