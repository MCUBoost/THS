# Docker and containers

THS uses a **single base image** (`docker/Dockerfile.base`) for local development, manual testing, and GitHub Actions CI. Target-specific images (STM32, ESP32, Raspberry Pi) can be added later as separate Dockerfiles on top of this base.

## What the image contains

- Ubuntu 22.04
- Build tools (`build-essential`, CMake from apt, Python 3)
- Project sources copied to `/ths-project`
- **`bpm`** installed via `scripts/bpm_installer.sh`
- **`entrypoint.sh`** as container entrypoint

Build:

```sh
docker build -t ths-project-dev -f docker/Dockerfile.base .
```

`.dockerignore` excludes `.venv/`, `build/`, `.git/`, and most docs so `COPY` stays small and cache-friendly.

## Layer caching

Docker caches each `RUN` / `COPY` layer. To avoid rebuilding heavy steps when only app code changes:

1. Keep **slow, stable** steps (apt, toolchain) **before** `COPY .`
2. Put **`COPY .`** late (as in `Dockerfile.base`)
3. Do not use `docker build --no-cache` unless needed
4. For daily work, mount the repo with Compose instead of rebuilding after every edit

See comments in `docker/Dockerfile.base` for the intended layer order.

## docker-compose profiles

File: `docker-compose.yml` at the repo root.

### `dev` profile — interactive development

```sh
docker compose --profile dev up -d --build
docker compose exec dev bash
```

- Image: built from `docker/Dockerfile.base`
- Volume: `.` → `/ths-project`
- Entrypoint runs in **development mode** and starts `bash`
- Use `bpm` inside the container against the mounted tree

### `test` profile — local debug test pipeline

```sh
docker compose --profile test run --rm tester
```

- Same image, command: `--debug-test`
- Entrypoint runs (Debug preset):

  ```text
  bpm --config Debug --project $TARGET_PROJECT
  bpm --build Debug
  bpm --test Debug
  ```

Set the project name if needed:

```sh
TARGET_PROJECT=THS docker compose --profile test run --rm tester
```

(Default in CI is `THS`.)

## Entrypoint modes

`scripts/entrypoint.sh` behavior:

| Condition | Mode | Action |
|-----------|------|--------|
| `$1 = --debug-test` | Local debug test | `bpm` configure/build/test (Debug) |
| `CI=true` | CI | `bpm` configure/build/test (Release) |
| Otherwise | Development | `exec` the command (e.g. `bash`) |

## GitHub Actions CI

Workflow: `.github/workflows/ci.yml`

- Triggers: push/PR to `master`, `develop`
- Steps:
  1. `docker build -t ths-test -f docker/Dockerfile.base .`
  2. `docker run -e CI=true -e TARGET_PROJECT=THS ths-test`

No extra install on the runner; everything runs inside the image.

## Common commands

```sh
# One-off shell (no compose)
docker run --rm -it -v "$(pwd):/ths-project" -w /ths-project ths-project-dev

# Rebuild only after Dockerfile / dependency changes
docker compose --profile dev build

# Run app binary after build
docker compose exec dev ./build/Debug/app

# Generate docs (install doxygen + texlive in container first if needed)
docker compose exec dev bpm --doc Debug
```

For Doxygen prerequisites and output paths, see [doxygen.md](./doxygen.md).

## Future: multi-target images

For STM32, ESP32, and Raspberry Pi, prefer:

- `docker/Dockerfile.base` — shared CMake, `bpm`, common tools  
- `docker/Dockerfile.stm32`, `docker/Dockerfile.esp32`, … — per-SDK layers  

Avoid one mega-image with all vendor toolchains unless prototyping alone.
