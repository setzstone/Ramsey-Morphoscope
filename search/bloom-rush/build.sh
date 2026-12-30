#!/bin/sh
# Compiles build, bloom, split and rush. CC=clang sh build.sh uses clang.
set -e
CC=${CC:-gcc}
$CC -O3 -w -march=native build.c -o build
$CC -O3 -march=native -mprefer-vector-width=512 bloom.c -o bloom -lm
$CC -O3 -w -march=native -ffp-contract=off split.c -o split -lm
$CC -O3 -w -march=native -ffp-contract=off rush.c -o rush -lm
