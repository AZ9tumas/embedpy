#!/bin/sh
set -e
XC=/Applications/Xcode.app/Contents/Developer/Library/Frameworks
clang++ -std=c++17 test.cpp -o test \
  -I$XC/Python3.framework/Versions/3.9/include/python3.9 \
  -F$XC -framework Python3 \
  -Wl,-rpath,$XC
