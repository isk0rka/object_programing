#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")"
mkdir -p build

compiler="${CXX:-clang++}"
flags=(-std=c++20 -Wall -Wextra -Wpedantic -Werror)
sources=(src/model/real_array.cpp src/model/array_operations.cpp src/app/array_service.cpp src/infrastructure/console.cpp)

"$compiler" "${flags[@]}" "${sources[@]}" src/app/source.cpp -o build/lab_5

if [[ "${1:-}" == test ]]; then
    "$compiler" "${flags[@]}" -fsanitize=address,undefined -fno-omit-frame-pointer "${sources[@]}" tests/test.cpp -o build/lab_5_test
    ./build/lab_5_test
fi
