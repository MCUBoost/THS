# Build Project Manager (`bpm`)

`bpm` is the THS command-line tool for configuring, building, testing, quality checks (`cppcheck`, `clang --analyze`, `valgrind`), and **Doxygen documentation** (`--doc`). Source lives in `bpm/` (`main.py`, `error_handler.py`).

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

## Install quality-check tools

On Ubuntu/WSL:

```sh
sudo apt-get update
sudo apt-get install -y cppcheck clang valgrind
```

Verify:

```sh
cppcheck --version
clang --version
valgrind --version
```

## Install documentation tools

For `bpm --doc` (Doxygen HTML + PDF):

```sh
sudo apt-get update
sudo apt-get install -y doxygen graphviz make
sudo apt-get install -y texlive-latex-extra texlive-fonts-recommended \
  texlive-latex-recommended
```

See [doxygen.md](./doxygen.md) for manual steps, output paths, and PDF troubleshooting.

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
| `--check Debug\|Release` | Run `cppcheck` static checks |
| `--analyze Debug\|Release` | Run `clang --analyze` static checks |
| `--memcheck Debug\|Release` | Run `valgrind` on `build/<preset>/tests/THS_tests` |
| `--doc Debug\|Release` | Run `doxygen Doxyfile`, build `refman.pdf`, open HTML in browser |
| `--version` | Print version |

### Examples

```sh
bpm --version
bpm --help

# Configure and build THS (Debug, with tests enabled in preset)
bpm --project THS --config Debug --build Debug

# Run unit tests (requires Debug configure; tests enabled in preset)
bpm --project THS --config Debug --build Debug --test Debug

# Run static checks
bpm --check Debug
bpm --analyze Debug

# Run memory checks on test binary
bpm --memcheck Debug

# Generate Doxygen HTML + PDF (opens index.html)
bpm --doc Debug

# Clean or remove build tree
bpm --clean Debug
bpm --remove Debug
```

Expected version string:

```text
Build Project Manager 0.2.0
```

## Run checks directly (without `bpm`)

From project root:

```sh
# cppcheck
cppcheck --enable=warning,style,performance,portability --std=c11 --error-exitcode=1 \
  -I app -I src/ths main.c app/app.c src/ths/ths.c

# clang static analyzer
clang --analyze -std=c11 -I app -I src/ths main.c
clang --analyze -std=c11 -I app -I src/ths app/app.c
clang --analyze -std=c11 -I app -I src/ths src/ths/ths.c

# valgrind (after Debug build/tests)
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --error-exitcode=1 \
  build/Debug/tests/THS_tests
```

If `valgrind.supp` exists at repo root, use:

```sh
valgrind --suppressions=valgrind.supp ...
```

## Best practices

- Run `--check` and `--analyze` early (fast feedback), then `--memcheck` before merge.
- Prefer `Debug` preset for `--memcheck` so symbols are available in reports.
- Keep `valgrind.supp` minimal; suppress only known external noise, not project leaks.
- In CI, split these into separate jobs so failures are easy to triage.
- Re-run `bpm --project THS --config Debug --build Debug --test Debug` after fixing analyzer findings.
- Regenerate docs before release tags: `bpm --doc Debug` (see [doxygen.md](./doxygen.md)).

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

- [Doxygen](./doxygen.md) — HTML/PDF output, `Doxyfile`, PDF troubleshooting
- [Docker](./docker.md) — CI and compose use `bpm` via `scripts/entrypoint.sh`
- [CMake](./cmake.md) — underlying presets and manual commands
