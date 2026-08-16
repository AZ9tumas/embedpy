#include <pybind11/embed.h>

namespace py = pybind11;

int main() {

  py::print("Hello, World! (from embedded Python)");

  return 0;
}
