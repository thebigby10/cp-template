#!/usr/bin/env bash
# Stress test: compares sol against brute on random inputs until they diverge.
#
# Requires sol.cpp, brute.cpp, gen.cpp in the current directory.
# gen.cpp should read a seed from argv[1] and print one test case to stdout.
#
# Usage: ./stress.sh [iterations]     (default 1000)

set -u

CXX="${CXX:-g++}"
FLAGS="-std=c++20 -O2"
ITERS="${1:-1000}"

for f in sol brute gen; do
    if [ ! -f "$f.cpp" ]; then
        echo "missing $f.cpp" >&2
        exit 1
    fi
    echo "compiling $f.cpp..."
    $CXX $FLAGS "$f.cpp" -o "$f" || exit 1
done

for ((i = 1; i <= ITERS; i++)); do
    ./gen "$i" > in.txt

    if ! ./sol < in.txt > out_sol.txt 2>/dev/null; then
        echo "sol crashed on iteration $i (input in in.txt)"
        exit 1
    fi
    ./brute < in.txt > out_brute.txt 2>/dev/null

    if ! diff -qwB out_sol.txt out_brute.txt > /dev/null; then
        echo "MISMATCH on iteration $i"
        echo "--- input ---";    cat in.txt
        echo "--- sol ---";      cat out_sol.txt
        echo "--- brute ---";    cat out_brute.txt
        echo "(failing input left in in.txt)"
        exit 1
    fi

    printf '\rpassed %d/%d' "$i" "$ITERS"
done

echo -e "\nall $ITERS tests passed"
