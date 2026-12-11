#!/bin/sh
# Same compiler flags and source for both variants; only cache differs.
set -eu
cd "$(dirname "$0")"
${CXX:-c++} -std=c++17 -O3 -Wall -Wextra -fPIC -shared engine.cpp -o libbase.so
${CXX:-c++} -std=c++17 -O3 -Wall -Wextra -fPIC -shared -DCACHE engine.cpp -o libcache.so
${CC:-cc} -std=c11 -O3 -Wall -Wextra host.c -ldl -o worker
