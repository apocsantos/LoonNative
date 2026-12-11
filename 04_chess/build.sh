#!/bin/sh
set -eu
cd "$(dirname "$0")"
: "${CXX:=c++}" "${CC:=cc}" "${CXXFLAGS:=-O3}" "${CFLAGS:=-O2}"
for variant in base ab tt mask; do
 case $variant in base) flags='';; ab) flags=-DPRUNE;; tt) flags='-DPRUNE -DTT';; mask) flags='-DPRUNE -DMASK';; esac
 $CXX -std=c++17 $CXXFLAGS -fPIC -shared $flags engine.cpp -o lib$variant.so
done
$CC -std=c11 $CFLAGS host.c -ldl -o chess
