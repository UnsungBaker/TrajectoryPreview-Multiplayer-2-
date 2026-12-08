#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CXX="${CXX:-g++}"
OUT="$(mktemp -d)"
trap 'rm -rf "$OUT"' EXIT

echo "=== trajectory_physics_test ==="
"$CXX" -std=c++20 -Wall -Wextra -Werror     -I "$ROOT/include" -I "$ROOT/src"     "$ROOT/tests/trajectory_physics_test.cpp"     -o "$OUT/trajectory_physics_test"
"$OUT/trajectory_physics_test"

echo
echo "=== trajectory_test ==="
"$CXX" -std=c++20 -Wall -Wextra -Werror     -I "$ROOT/include" -I "$ROOT/src"     -I "$ROOT/tests/fakepl" -I "$ROOT/tests/fakejson"     "$ROOT/tests/trajectory_test.cpp" "$ROOT/src/core/events/Events.cpp"     -o "$OUT/trajectory_test"
"$OUT/trajectory_test"

echo
echo "all tests passed"
