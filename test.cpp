#include <Python.h>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char **argv) {
  PyStatus status;
  PyConfig config;
  PyConfig_InitPythonConfig(&config); // "python-like" defaults

  config.isolated = 0;

  const std::vector<std::string> modules{
      "numpy",  "sys",     "tensorflow", "matplotlib.pyplot",
      "pandas", "discord", "matplotx"};
  std::string code;
  for (auto m : modules) {
    code += "import " + m + "\nprint(" + m + ")\n";
  }

  std::cout << "executing: \n" << code << std::endl;

  status = PyConfig_SetBytesArgv(&config, argc, argv);
  if (PyStatus_Exception(status))
    goto fail;

  status = Py_InitializeFromConfig(&config);
  if (PyStatus_Exception(status))
    goto fail;

  PyConfig_Clear(&config);

  PyRun_SimpleString(code.c_str());

  return Py_FinalizeEx() < 0 ? 120 : 0;

fail:
  PyConfig_Clear(&config);
  if (PyStatus_IsExit(status))
    return status.exitcode;
  Py_ExitStatusException(status); // does not return
  return 1;
}
