# Using CMake and CMake Presets

> **Recommendation:** Use [`bpm`](./bpm.md) (Build Project Manager) for the same workflow with less typing. This guide covers CMake directly.

## Prerequisites

- [CMake](https://cmake.org/) 3.22+ (see `cmake_minimum_required` in `CMakePresets.json`)
- A C/C++ compiler (gcc, clang)
- For tests: C++ compiler for GoogleTest (Debug preset)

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

Test sources: `tests/test.cpp`, `tests/CMakeLists.txt`.

## Clean build directory

```sh
cmake --build --preset Debug --target clean
# or remove entirely:
rm -rf build/Debug
```

`bpm --clean Debug` and `bpm --remove Debug` wrap these steps.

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
| All-in-one (tool) | `bpm --project THS --config Debug --build Debug --test Debug` |
