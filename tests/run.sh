#!/usr/bin/env bash
# Compile and run every C++ solution test. Each file asserts the examples + random cross-checks.
set -u
cd "$(dirname "$0")/cpp"
out="${TMPDIR:-/tmp}/dsa-tests-$$"; mkdir -p "$out"
fail=0
for f in *.cpp; do
  if g++ -std=c++17 -O1 -Wall -Wno-sign-compare -Wno-char-subscripts -o "$out/${f%.cpp}" "$f" && "$out/${f%.cpp}"; then :; else echo "FAIL $f"; fail=1; fi
done
exit $fail
