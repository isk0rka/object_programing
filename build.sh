#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")"
mkdir -p build

compiler="${CXX:-clang++}"
flags=(-std=c++20 -Wall -Wextra -Wpedantic -Werror)
sources=(src/model/learner.cpp src/model/schoolchild.cpp src/model/student.cpp src/app/registry.cpp src/infrastructure/console.cpp)

"$compiler" "${flags[@]}" "${sources[@]}" src/app/source.cpp -o build/lab_4_2

if [[ "${1:-}" == "test" ]]; then
    "$compiler" "${flags[@]}" -fsanitize=address,undefined -fno-omit-frame-pointer "${sources[@]}" tests/test.cpp -o build/lab_4_2_test
    ./build/lab_4_2_test
fi
