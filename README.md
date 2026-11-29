# Advent of Code 2026 — C++20

## Daily workflow

```bash
./new.sh 1                 # create days/day01 from templates/day
# paste puzzle input into days/day01/input.txt, example into example.txt
./run.sh 1 example.txt     # build + run on the example
./run.sh 1                 # build + run on input.txt
```

The binary runs with cwd = `days/dayNN`, so input paths are relative to the day directory.

## Layout

```
advent-of-code-2026/
├── CMakeLists.txt     # root — aoc_utils (header-only) + days/
├── days/              # every days/dayNN/ with *.cpp becomes target dayNN (auto-discovered)
├── templates/day/     # starter copied by new.sh
├── utils/             # shared headers — #include "utils/<name>.h"
├── new.sh             # ./new.sh <day>
└── run.sh             # ./run.sh <day> [input file]
```

Binaries land in `build/bin/dayNN`. Puzzle inputs (`input.txt`) are git-ignored.

## VS Code / Cursor

- **Build**: `Cmd+Shift+B` → "Build day" → type day (`01`)
- **Run**: Tasks: Run Task → "Run day"
- **Debug**: `F5` → pick "(lldb) Debug day" or "(CodeLLDB) Debug day" → type day, choose input file

Sanitizers: `cmake --preset asan && cmake --build --preset asan`.
