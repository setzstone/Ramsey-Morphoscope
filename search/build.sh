#!/bin/sh
# Compiles the program. Each medium is compiled the way the search program it came from was, so both run at their first speed.
set -e
cc=${CC:-gcc}
$cc -O3 -march=native -mprefer-vector-width=512 -c medium_6_6.c 2>/dev/null || $cc -O3 -march=native -c medium_6_6.c
$cc -O3 -march=native -c medium_5_7.c morphoscope.c
$cc morphoscope.o medium_6_6.o medium_5_7.o -o morphoscope -lm
rm -f morphoscope.o medium_6_6.o medium_5_7.o
