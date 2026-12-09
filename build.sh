#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")"
mkdir -p build

compiler="${CXX:-clang++}"
flags=(-std=c++20 -Wall -Wextra -Wpedantic -Werror)
sources=(src/model/polygon.cpp src/model/triangle/triangle.cpp src/model/rectangle/rectangle.cpp src/model/rhombus/rhombus.cpp src/model/trapezoid/trapezoid.cpp src/app/scene.cpp src/infrastructure/console.cpp src/infrastructure/console_renderer.cpp)

"$compiler" "${flags[@]}" "${sources[@]}" src/app/source.cpp -o build/lab_4

if [[ "${1:-}" == test ]]; then
    "$compiler" "${flags[@]}" -fsanitize=address,undefined -fno-omit-frame-pointer "${sources[@]}" tests/test.cpp -o build/lab_4_test
    ./build/lab_4_test
fi
