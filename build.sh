clang++ -std=c++17 test.cpp -o test $(python3.14-config --include) $(python3.14-config --ldflags --embed)

