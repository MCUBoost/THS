# Temperature and Humidity Sensor (THS)

Firmware and tooling for a **field-ready, secure embedded platform** around temperature and humidity sensing: portable C firmware, host-side tests, **Build Project Manager (`bpm`)**, and Docker-based **embedded CI/CD**. The repo is a mono-repo so application, sensor library, build tooling, and pipelines evolve together with clear versioning.

**Current release:** [v0.1.0](CHANGELOG.md#010---2026-05-27) (firmware); tooling on `develop` includes bpm **0.2.0** quality checks.

## Project aims

THS is built for products that run for years in the field—not one-off demos. The goals below guide architecture, APIs, and the roadmap.

### Embedded CI/CD

- Reproducible builds in Docker and GitHub Actions (configure → build → test on every change).
- Quality gates before merge: unit tests, static analysis (`cppcheck`, `clang --analyze`), and memory checks (`valgrind`) on host builds.
- Same `bpm` workflow locally and in CI so “works on my machine” matches the pipeline.
- Future: preset/matrix jobs per target, signed artifact publishing, and release automation.

### Multi-target support

- One codebase, multiple boards and toolchains (e.g. host simulation, STM32, ESP32) via CMake presets and a thin **HAL / board layer**.
- Per-target configuration (clocks, pins, drivers) without forking the THS library or application logic.
- Host builds for fast iteration; cross-compile and on-target tests in CI as targets are added.

### Multiple THS devices

- Library design supports **several sensor instances** on one node (`THS_MAX_INSTANCES`, instance pool in `src/ths/`).
- Roadmap: distinct device IDs, calibration per instance, and coordinated sampling when several sensors share one MCU or bus.

### Modern project maintenance

- Semantic versioning across firmware, library, tests, and `bpm`; [CHANGELOG](CHANGELOG.md) and [versioning guide](docs/VERSIONING.md).
- Mono-repo layout with documented structure, Doxygen API docs, and IDE-friendly `compile_commands.json` / `.clangd`.
- Clear docs ([HowToStart](docs/HowToStart/)), issue-driven fixes (e.g. [Docker compose tester](docs/bugs/docker-compose-tester.md)), and planned independent component versions in one repo.

### Over-the-air (OTA) updates

- Safe, verifiable firmware updates in the field: download, verify, install, and rollback.
- Planned: dual-bank or A/B slots, update orchestration in application layer, and CI-produced signed images consumed by devices.

### High security

Security is treated end-to-end, not as a single feature:

| Area | Direction |
|------|-----------|
| **Transport** | TLS (or equivalent) for send/receive to cloud or edge servers; authenticated sessions, no plaintext secrets in firmware. |
| **Boot** | Secure boot / verified boot chain where hardware allows; only signed or hashed images run. |
| **Storage** | Encrypted or integrity-protected credentials, keys, and configuration at rest; minimal trust surface. |
| **OTA** | Signed update packages, version anti-rollback, and fail-safe apply so a bad image does not brick the device. |

Host-side development uses mocks and test doubles; production paths use real crypto and platform secure elements when available.

### Additional goals

- **Observability** — structured logs and diagnostics for field support without exposing sensitive data.
- **Resilience** — watchdogs, safe defaults on sensor/read failures, and defined behavior when the network is down.
- **Power awareness** — configurable sample intervals and sleep between readings for battery-powered nodes.
- **Testability** — GoogleTest on host, HAL mocks, and room for HIL (hardware-in-the-loop) in CI later.
- **Documentation** — generated API docs (Doxygen), operator/setup guides, and security/OTA design notes as features land.

Today the repository delivers the **foundation** (library, app, `bpm`, Docker CI, quality commands). Multi-target, OTA, and production security are described in [Overall vision](#overall-vision) and tracked release-by-release in the roadmap.

## Version summary

| Component | Version | Location |
|-----------|---------|----------|
| Firmware (`app`) | 0.1.0 | `CMakeLists.txt` |
| THS library | 0.1.0 | `src/ths/CMakeLists.txt` |
| bpm (Build Project Manager) | 0.2.0 | `bpm/main.py` |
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

### v0.2.0 (in progress on `develop`)

- [x] **Static analysis** — `bpm --check`, `bpm --analyze` (`cppcheck`, `clang --analyze`)
- [x] **Valgrind** — `bpm --memcheck` on `THS_tests` (Debug)
- [x] **Doxygen** — `bpm --doc`, HTML + PDF (`docs/doxygen/`), [doxygen guide](docs/HowToStart/doxygen.md)
- [ ] Mock sensor improvements and expanded unit tests (readings, error paths)
- [ ] CI/CD — analyzer and Valgrind jobs in GitHub Actions
- [ ] `bpm --memcheck` coverage for `app` binary (not only tests)


## Project structure

```text
.
+-- app/                      # Application logic (app.c, app.h)
+-- src/ths/                  # THS sensor library (ths.c, ths.h)
+-- bpm/                      # Build Project Manager (Python source)
|   +-- main.py
|   +-- error_handler.py
+-- docker/
|   +-- Dockerfile.base       # Dev/CI image (toolchain, bpm, entrypoint)
+-- docs/
|   +-- HowToStart/           # Tutorials (bpm, CMake, Docker, Doxygen)
|   +-- VERSIONING.md         # Version bump and release guide
|   +-- doxygen/              # Generated HTML/PDF (not committed)
+-- scripts/
|   +-- bpm_installer.sh      # Install bpm locally or in Docker
|   +-- entrypoint.sh         # Container entrypoint (CI / dev / test modes)
+-- tests/                    # GoogleTest (ths_unit_tests.cpp)
+-- .github/workflows/
|   +-- ci.yml                # Build image and run tests in Docker
+-- CHANGELOG.md              # Release history
+-- docker-compose.yml
+-- CMakeLists.txt
+-- CMakePresets.json
+-- main.c
+-- requirements.txt
+-- .dockerignore
```

| Path | Purpose |
|------|---------|
| `app/`, `main.c` | THS firmware application |
| `src/ths/` | Sensor library (API, instance pool) |
| `bpm/` | `bpm` CLI source (configure, build, test, docs, quality checks) |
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

Documentation (Doxygen HTML + PDF):

```sh
# install once: doxygen graphviz make texlive-latex-extra (see HowToStart/doxygen.md)
bpm --doc Debug
# HTML: docs/doxygen/html/index.html
# PDF:  docs/doxygen/latex/refman.pdf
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
| [Doxygen](./docs/HowToStart/doxygen.md) | Generate HTML/PDF docs with `bpm --doc` |
| [CMake](./docs/HowToStart/cmake.md) | Presets, build, and tests without `bpm` |
| [Docker](./docs/HowToStart/docker.md) | Images, Compose profiles, entrypoint, CI |

## License

[MIT License](./LICENSE)
