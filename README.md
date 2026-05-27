# Temperature and Humidity Sensor (THS)

Firmware and tooling for the THS project: CMake-based C application, unit tests (GoogleTest), **Build Project Manager (`bpm`)**, and Docker-based dev/CI workflows.

## Roadmap

- [x] Base project structure (CMake, `app/`, presets)
- [x] Build Project Manager (`bpm`) and installer
- [x] Docker base image, `docker-compose`, and GitHub Actions CI
- [x] Unit test scaffold (GoogleTest via CMake `FetchContent`)
- [ ] Mock temperature and humidity sensor module
- [ ] Application scenario (readings to stdout)
- [ ] Expanded sensor and application tests

## Project structure

```text
.
├── app/                      # Application logic (app.c, app.h)
├── bpm/                      # Build Project Manager (Python source)
│   ├── main.py
│   └── error_handler.py
├── docker/
│   └── Dockerfile.base       # Dev/CI image (toolchain, bpm, entrypoint)
├── docs/
│   └── HowToStart/           # Tutorials (bpm, CMake, Docker)
├── scripts/
│   ├── bpm_installer.sh      # Install bpm locally or in Docker
│   └── entrypoint.sh         # Container entrypoint (CI / dev / test modes)
├── tests/                    # GoogleTest targets (enabled in Debug preset)
├── .github/workflows/
│   └── ci.yml                # Build image and run tests in Docker
├── docker-compose.yml        # Local dev and test profiles
├── CMakeLists.txt
├── CMakePresets.json
├── main.c
├── requirements.txt          # Python deps for bpm / PyInstaller
└── .dockerignore
```

| Path | Purpose |
|------|---------|
| `app/`, `main.c` | THS firmware application |
| `bpm/` | `bpm` CLI source (configure, build, test, clean) |
| `docker/Dockerfile.base` | Reproducible build environment |
| `scripts/entrypoint.sh` | Runs CI pipeline or drops into shell |
| `tests/` | C++ unit tests (Debug preset) |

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
