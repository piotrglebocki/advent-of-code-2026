#!/usr/bin/env bash
# Create a new day from templates/day:  ./new.sh <day>   e.g. ./new.sh 1
set -euo pipefail

ROOT="$(cd "$(dirname "$0")" && pwd)"
DAY_NUM="${1:?Usage: ./new.sh <day>   e.g. ./new.sh 1}"
DAY="day$(printf '%02d' "$((10#$DAY_NUM))")"
DIR="$ROOT/days/$DAY"

if [[ -e "$DIR" ]]; then
  echo "$DIR already exists" >&2
  exit 1
fi

cp -R "$ROOT/templates/day" "$DIR"
touch "$DIR/input.txt" "$DIR/example.txt"

echo "Created days/$DAY (target: $DAY)"
echo "  paste puzzle input into  days/$DAY/input.txt"
echo "  paste example input into days/$DAY/example.txt"
echo "  run: ./run.sh $DAY_NUM   |   ./run.sh $DAY_NUM example.txt"
