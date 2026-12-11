#!/bin/sh
set -eu
cd "$(dirname "$0")"
c++ -std=c++17 -O3 -fPIC -shared engine.cpp -o libbase.so
c++ -std=c++17 -O3 -fPIC -shared -DPRUNE engine.cpp -o libab.so
cc -std=c11 -O2 host.c -ldl -o chess
