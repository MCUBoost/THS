# Temperature and Humidity Sensor (THS)

Firmware and tooling for the THS project: CMake-based C application, unit tests (GoogleTest), **Build Project Manager (`bpm`)**, and Docker-based dev/CI workflows.

**Current release:** [v0.1.0](CHANGELOG.md#010---2026-05-27)

## Version summary

| Component | Version | Location |
|-----------|---------|----------|
| Firmware (`app`) | 0.1.0 | `CMakeLists.txt` |
| THS library | 0.1.0 | `src/ths/CMakeLists.txt` |
| bpm (Build Project Manager) | 0.1.0 | `bpm/main.py` |
| Test suite | 0.1.0 | `tests/CMakeLists.txt` |

All components follow [Semantic Versioning](https://semver.org/). See [CHANGELOG.md](CHANGELOG.md) for release notes and [docs/VERSIONING.md](docs/VERSIONING.md) for how to bump and tag versions.

## Roadmap

### v0.1.0 (released)

- [x] Base project structure (CMake, `app/`, `src/ths/`, presets)
- [x] THS sensor library — instance pool, create/destroy, temperature & humidity reads
- [x] Application integration — init sensor, sample readings, cleanup (`app/app.c`)
- [x] Unit tests — `tests/ths_unit_tests.cpp` (create/destroy lifecycle)
- [x] Build Project Manager (`bpm` 0.1.0) and `scripts/bpm_installer.sh`
- [x] Docker base image, `docker-compose`, and GitHub Actions CI
- [x] Developer docs — bpm, CMake, Docker, versioning tutorial
- [x] `CHANGELOG.md` and IDE support (`.clangd`, `compile_commands.json`)
- [x] API header comments in `ths.h`

### v0.2.0 (planned)

- [ ] **Static analysis** — integrate a C/C++ analyzer (e.g. `cppcheck`, `clang-tidy`) in local workflow and CI
- [ ] **Valgrind** — memory and leak checks for `app` and `ths` in Debug builds
- [ ] **Doxygen documentation** — generated HTML/API docs from `src/ths/` and public headers
- [ ] Mock sensor improvements and expanded unit tests (readings, error paths)
- [ ] CI/CD extensions — analyzer and Valgrind jobs in GitHub Actions

## Project structure

```text
.
├── app/                      # Application logic (app.c, app.h)
├── src/ths/                  # THS sensor library (ths.c, ths.h)
├── bpm/                      # Build Project Manager (Python source)
│   ├── main.py
│   └── error_handler.py
├── docker/
│   └── Dockerfile.base       # Dev/CI image (toolchain, bpm, entrypoint)
├── docs/
│   ├── HowToStart/           # Tutorials (bpm, CMake, Docker)
│   └── VERSIONING.md         # Version bump and release guide
├── scripts/
│   ├── bpm_installer.sh      # Install bpm locally or in Docker
│   └── entrypoint.sh         # Container entrypoint (CI / dev / test modes)
├── tests/                    # GoogleTest (ths_unit_tests.cpp)
├── .github/workflows/
│   └── ci.yml                # Build image and run tests in Docker
├── CHANGELOG.md              # Release history
├── docker-compose.yml
├── CMakeLists.txt
├── CMakePresets.json
├── main.c
├── requirements.txt
└── .dockerignore
```

| Path | Purpose |
|------|---------|
| `app/`, `main.c` | THS firmware application |
| `src/ths/` | Sensor library (API, instance pool) |
| `bpm/` | `bpm` CLI source (configure, build, test, clean) |
| `docker/Dockerfile.base` | Reproducible build environment |
| `scripts/entrypoint.sh` | Runs CI pipeline or drops into shell |
| `tests/` | C++ unit tests (Debug preset) |
| `CHANGELOG.md` | Per-version release notes |

## Quick start

### Docker (recommended)

Build the base image:

```sh
docker build -t ths-project-dev -f docker/Dockerfile.base .
```

Interactive development shell (repo mounted at `/ths-project`):

```sh
docker compose --profile dev up -d
docker compose exec dev bash
# inside container:
bpm --project THS --config Debug --build Debug
./build/Debug/app
```

Run the debug test workflow (configure, build, test with `bpm`):

```sh
docker compose --profile test run --rm tester
```

See [docs/HowToStart/docker.md](./docs/HowToStart/docker.md) for details, caching, and CI.

### Local build with `bpm`

Install `bpm` once:

```sh
bash scripts/bpm_installer.sh
```

Configure, build, and test:

```sh
bpm --project THS --config Debug --build Debug --test Debug
```

Quality checks:

```sh
# install tools once
sudo apt-get update && sudo apt-get install -y cppcheck clang valgrind

bpm --check Debug
bpm --analyze Debug
bpm --memcheck Debug
```

See [docs/HowToStart/bpm.md](./docs/HowToStart/bpm.md).

### CMake directly

```sh
cmake --preset Debug
cmake --build --preset Debug
ctest --test-dir build/Debug --output-on-failure
```

See [docs/HowToStart/cmake.md](./docs/HowToStart/cmake.md).

## CI/CD

On push/PR to `master` or `develop`, GitHub Actions (`.github/workflows/ci.yml`):

1. Builds `docker/Dockerfile.base` as `ths-test`
2. Runs the container with `CI=true` and `TARGET_PROJECT=THS`
3. The entrypoint runs `bpm` (Release): configure → build → test

## Documentation

| Guide | Description |
|-------|-------------|
| [Versioning](./docs/VERSIONING.md) | Step-by-step guide to bump, tag, and release versions |
| [Changelog](./CHANGELOG.md) | Release history and notable changes |
| [bpm](./docs/HowToStart/bpm.md) | Install and use Build Project Manager |
| [CMake](./docs/HowToStart/cmake.md) | Presets, build, and tests without `bpm` |
| [Docker](./docs/HowToStart/docker.md) | Images, Compose profiles, entrypoint, CI |

## License

[MIT License](./LICENSE)
