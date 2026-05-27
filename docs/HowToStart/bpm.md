# Build Project Manager (`bpm`)

`bpm` is the THS command-line tool for configuring, building, testing, and cleaning CMake projects. Source lives in `bpm/` (`main.py`, `error_handler.py`).

## Install `bpm`

### Quick install with `bpm_installer` (recommended)

From the project root:

```sh
bash scripts/bpm_installer.sh
```

This script:

1. Creates or reuses `.venv`
2. Installs `requirements.txt`
3. Builds a standalone binary with PyInstaller (`bpm/main.py` → `dist/bpm`)
4. Installs to `/usr/local/bin/bpm` (or `~/.local/bin` with `BPM_INSTALL_USER=1`)
5. Verifies with `bpm --version`

**User-only install (no sudo):**

```sh
BPM_INSTALL_USER=1 bash scripts/bpm_installer.sh
```

**Custom directory:**

```sh
BPM_INSTALL_USER=1 BPM_INSTALL_DIR=/path/to/bin bash scripts/bpm_installer.sh
```

Inside `docker/Dockerfile.base`, the installer runs automatically during image build.

### Manual install

```sh
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
pyinstaller --onefile --paths bpm --name bpm bpm/main.py --distpath dist
sudo install -m 755 dist/bpm /usr/local/bin/bpm
```

## Usage

| Flag | Description |
|------|-------------|
| `--project THS` | Required with `--config` (project name for CMake) |
| `--config Debug\|Release` | Run `cmake --preset` |
| `--build Debug\|Release` | Run `cmake --build --preset` |
| `--test Debug\|Release` | Run `ctest` in `build/<preset>` |
| `--clean Debug\|Release` | Run `cmake --build --target clean` |
| `--remove Debug\|Release` | Remove `build/<preset>` |
| `--version` | Print version |

### Examples

```sh
bpm --version
bpm --help

# Configure and build THS (Debug, with tests enabled in preset)
bpm --project THS --config Debug --build Debug

# Run unit tests (requires Debug configure; tests enabled in preset)
bpm --project THS --config Debug --build Debug --test Debug

# Clean or remove build tree
bpm --clean Debug
bpm --remove Debug
```

Expected version string:

```text
Build Project Manager 1.1
```

## Python virtual environment (development)

To run or edit `bpm` without PyInstaller:

```sh
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
python bpm/main.py --help
```

## Updating `bpm`

After changing `bpm/main.py` or `bpm/error_handler.py`:

```sh
bash scripts/bpm_installer.sh
```

Rebuild the Docker image if you rely on the bundled `bpm` in the container.

## See also

- [Docker](./docker.md) — CI and compose use `bpm` via `scripts/entrypoint.sh`
- [CMake](./cmake.md) — underlying presets and manual commands
