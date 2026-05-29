# Changelog

All notable changes to the THS project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- `bpm --doc` — generate Doxygen HTML and PDF (`docs/doxygen/`), open HTML in browser
- [Doxygen guide](docs/HowToStart/doxygen.md) — prerequisites, output paths, PDF notes
- `bpm` quality commands: `--check`, `--analyze`, and `--memcheck`
- Documentation for installing/using `cppcheck`, `clang --analyze`, and `valgrind`

### Changed

- `bpm --help` descriptions updated for quality commands and `--doc`

### Fixed

### Removed

---

## [0.1.0] - 2026-05-27

First release — firmware app **0.1.0**, THS library **0.1.0**, bpm **0.1.0**, tests **0.1.0**.

### Added

- THS sensor library (`src/ths/ths.c`, `ths.h`) with instance pool API and `THS_MAX_INSTANCES`
- Static `ths` library and CMake integration with main `app` target
- Application integration in `app/app.c` (create sensor, read temperature/humidity)
- Build Project Manager (**bpm** 0.1.0) — configure, build, test, clean, remove
- `scripts/bpm_installer.sh` and `bpm/` Python package
- Docker base image (`docker/Dockerfile.base`), `docker-compose.yml`, `scripts/entrypoint.sh`
- GitHub Actions CI (`.github/workflows/ci.yml`)
- GoogleTest via CMake `FetchContent` (Debug preset)
- `tests/ths_unit_tests.cpp` — lifecycle tests for `ths_create` / `ths_destroy`
- Documentation: [bpm](docs/HowToStart/bpm.md), [CMake](docs/HowToStart/cmake.md), [Docker](docs/HowToStart/docker.md)
- [Versioning tutorial](docs/VERSIONING.md)
- `.dockerignore` for faster Docker builds

### Changed

- `ths_destroy` takes `ths_t *` and nullifies the caller's handle after destroy
- Test target renamed to `THS_tests`; source is `ths_unit_tests.cpp`

### Fixed

- C++ test linkage: `extern "C"` guards in `ths.h`
- `bpm` fatal handler uses `sys.exit(1)` instead of bare `exit(1)`

### Removed

- `tests/test.cpp` (replaced by `ths_unit_tests.cpp`)

---

## Component versions (reference)

| Component | Version | Where defined |
|-----------|---------|---------------|
| Firmware (`app`) | 0.1.0 | `CMakeLists.txt` |
| THS library | 0.1.0 | `src/ths/CMakeLists.txt` |
| bpm | 0.1.0 | `bpm/main.py` |
| Test target | 0.1.0 | `tests/CMakeLists.txt` |

[Unreleased]: https://github.com/MCUBoost/THS/compare/v0.1.0...HEAD
[0.1.0]: https://github.com/MCUBoost/THS/releases/tag/v0.1.0
