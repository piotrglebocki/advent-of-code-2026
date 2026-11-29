#!/usr/bin/env bash
# Build and run a day:  ./run.sh <day> [input file]   e.g. ./run.sh 1   ./run.sh 1 example.txt
# The binary runs with cwd = days/dayNN, so input paths are relative to the day directory.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")" && pwd)"
DAY_NUM="${1:?Usage: ./run.sh <day> [input file]   e.g. ./run.sh 1 example.txt}"
INPUT="${2:-input.txt}"
TARGET="day$(printf '%02d' "$((10#$DAY_NUM))")"

if [[ ! -d "$ROOT/days/$TARGET" ]]; then
  echo "days/$TARGET does not exist - create it with ./new.sh $DAY_NUM" >&2
  exit 1
fi

echo "==> Configuring..."
cmake -S "$ROOT" -B "$ROOT/build" -DCMAKE_BUILD_TYPE=Debug -Wno-dev > /dev/null

echo "==> Building $TARGET..."
cmake --build "$ROOT/build" --target "$TARGET" -j"$(sysctl -n hw.logicalcpu)"

echo "==> Running $TARGET ($INPUT)..."
echo "---"
cd "$ROOT/days/$TARGET"
"$ROOT/build/bin/$TARGET" "$INPUT"
