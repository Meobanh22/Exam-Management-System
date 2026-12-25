#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
mkdir -p "$ROOT_DIR/bin"

PY_BIN="$ROOT_DIR/.venv/bin/python"
if [[ ! -x "$PY_BIN" ]]; then
    PY_BIN="python3"
fi

EXT_SUFFIX="$("$PY_BIN" -c "import sysconfig; print(sysconfig.get_config_var('EXT_SUFFIX'))")"
PYBIND_INCLUDES="$("$PY_BIN" -m pybind11 --includes)"

echo "Đang biên dịch pybind11 module (exam_core)..."
# shellcheck disable=SC2086
g++ -std=c++17 -O2 -shared -fPIC \
    $PYBIND_INCLUDES \
    -I"$ROOT_DIR/include" \
    "$ROOT_DIR/bindings.cpp" \
    "$ROOT_DIR"/modules/*.cpp \
    -o "$ROOT_DIR/bin/exam_core${EXT_SUFFIX}"

echo "Biên dịch thành công -> bin/exam_core${EXT_SUFFIX}"

if [[ "${1:-}" == "run" ]]; then
    exec "$PY_BIN" "$ROOT_DIR/python/main.py"
fi
