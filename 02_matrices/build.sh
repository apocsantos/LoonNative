#!/bin/sh
set -eu
cd "$(dirname "$0")"
cc -O3 -std=c11 -Wall -Wextra -o host host.c -ldl
cc -O3 -fPIC -shared -o libbaseline.so kernel.c
gfortran -O3 -fPIC -shared -o libfast.so kernel.f90
cc -O3 -fPIC -shared -o liblocal.so kernel_local.c
