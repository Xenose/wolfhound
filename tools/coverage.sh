#!/bin/bash

# Terminal summary table (matches the GCC Code Coverage Report format)
# gcovr -r . --object-directory build/clang-unix-makefiles-linux-x64

# Detailed HTML report for FastAPI / browser viewing
mkdir -p build/coverage
gcovr -r . --object-directory build/clang-unix-makefiles-linux-x64 --gcov-executable "llvm-cov gcov" --html-details -o build/coverage/index.html
