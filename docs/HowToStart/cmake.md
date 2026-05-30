# Using CMake and CMake Presets

> **Recommendation:** Use [`bpm`](./bpm.md) (Build Project Manager) for the same workflow with less typing. This guide covers CMake directly.

## Prerequisites

- [CMake](https://cmake.org/) 3.22+ (see `cmake_minimum_required` in `CMakePresets.json`)
- A C/C++ compiler (gcc, clang)
- For tests: C++ compiler for GoogleTest (Debug preset)
- Optional quality tools: `cppcheck`, `clang`, `valgrind`

Install optional quality tools on Ubuntu/WSL:

```sh
sudo apt-get update
sudo apt-get install -y cppcheck clang valgrind
```

## Presets

`CMakePresets.json` defines:

| Preset | Build type | Tests | Output directory |
|--------|------------|-------|------------------|
| `Debug` | Debug | Enabled (`build_tests_enable`) | `build/Debug/` |
| `Release` | Release | Disabled | `build/Release/` |

Set the project name when configuring (used by test targets):

```sh
export CMAKE_PROJECT_NAME=THS
```

## Configure and build

```sh
cmake --preset Debug
cmake --build --preset Debug
```

Release:

```sh
cmake --preset Release
cmake --build --preset Release
```

Binaries (e.g. `app`) are under `build/Debug/` or `build/Release/`.

## Run the application

```sh
./build/Debug/app
```

## Unit tests

Tests are added when `build_tests_enable` is ON (Debug preset). GoogleTest is fetched via `FetchContent` in the root `CMakeLists.txt`.

```sh
cmake --preset Debug
cmake --build --preset Debug
ctest --test-dir build/Debug --output-on-failure
```

Or with `bpm`:

```sh
bpm --project THS --config Debug --build Debug --test Debug
```

Test sources: `tests/ths_unit_tests.cpp`, `tests/CMakeLists.txt`.

## Static analysis and memory checks (direct)

After configuring/building Debug:

```sh
cmake --preset Debug
cmake --build --preset Debug
```

Run checks manually:

```sh
cppcheck --enable=warning,style,performance,portability --std=c11 --error-exitcode=1 \
  -I app -I src/ths main.c app/app.c src/ths/ths.c

clang --analyze -std=c11 -I app -I src/ths main.c
clang --analyze -std=c11 -I app -I src/ths app/app.c
clang --analyze -std=c11 -I app -I src/ths src/ths/ths.c

valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --error-exitcode=1 \
  build/Debug/tests/THS_tests
```

Or use `bpm` wrappers:

```sh
bpm --check Debug
bpm --analyze Debug
bpm --memcheck Debug
```

## Clean build directory

```sh
cmake --build --preset Debug --target clean
# or remove entirely:
rm -rf build/Debug
```

`bpm --clean Debug` and `bpm --remove Debug` wrap these steps.

## Documentation

Generate API and project docs (see [doxygen.md](./doxygen.md)):

```sh
bpm --doc Debug
```

Or manually: `doxygen Doxyfile` from the repo root.

## Notes

- Customize presets in `CMakePresets.json` (cache variables, `binaryDir`, test flags).
- CI via Docker uses the Release preset in `scripts/entrypoint.sh`; local test profile uses Debug so tests are built.
- For Docker-based builds, see [docker.md](./docker.md).

## Summary

| Task | Command |
|------|---------|
| Configure | `cmake --preset Debug` |
| Build | `cmake --build --preset Debug` |
| Test | `ctest --test-dir build/Debug --output-on-failure` |
| cppcheck (tool) | `bpm --check Debug` |
| clang analyzer (tool) | `bpm --analyze Debug` |
| valgrind (tool) | `bpm --memcheck Debug` |
| Doxygen HTML+PDF (tool) | `bpm --doc Debug` |
| Build+Test (tool) | `bpm --project THS --config Debug --build Debug --test Debug` |
