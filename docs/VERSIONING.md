# Versioning tutorial

This guide walks you through how to **read**, **bump**, and **release** versions in the THS project. THS has several components (firmware, library, `bpm`, Docker). Each has its own version string in the repo.

---

## Step 1: Understand SemVer

THS uses [Semantic Versioning](https://semver.org/): **`MAJOR.MINOR.PATCH`**

Example: `1.2.3`

| Part | Meaning | When to increase |
|------|---------|------------------|
| **MAJOR** (`1`) | Breaking change | Removed API, incompatible OTA, big CMake/layout change |
| **MINOR** (`2`) | New feature, still compatible | New sensor function, new `bpm` command |
| **PATCH** (`3`) | Bug fix only | Fix crash, wrong reading, typo in CLI help |

Optional suffixes (later):

- Pre-release: `1.0.0-rc.1`
- Build info: `1.0.0+git.a1b2c3d`

---

## Step 2: Find where versions are stored

Open these files to see the current numbers:

### Firmware application (`app`)

File: `CMakeLists.txt`

```cmake
project(app VERSION 1.0.0 LANGUAGES C)
```

This is the version of the main firmware executable.

### THS sensor library

File: `src/ths/CMakeLists.txt`

```cmake
project(ths VERSION 0.1.0 LANGUAGES C)
```

Bump this when you change the sensor module API or behavior in `src/ths/`.

### Build Project Manager (`bpm`)

File: `bpm/main.py` — search for `--version`:

```python
version="Build Project Manager 1.1",
```

Check the installed CLI:

```sh
bpm --version
```

### Docker base image

There is no version inside the Dockerfile yet. You add a **tag** when you build:

```sh
docker build -t ths-base:1.0.0 -f docker/Dockerfile.base .
```

### Git release tag

A Git tag marks a full snapshot of the repository:

```sh
git tag -l 'v*'
```

---

## Step 3: Check versions before you change anything

Run these from the project root:

```sh
# bpm CLI
bpm --version

# CMake project versions (from CMakeLists files)
grep -E 'project\(.*VERSION' CMakeLists.txt src/ths/CMakeLists.txt

# Git tags (if any)
git tag -l 'v*'
```

**Current THS snapshot:**

| Component | Version | File |
|-----------|---------|------|
| Firmware (`app`) | 1.0.0 | `CMakeLists.txt` |
| THS library | 0.1.0 | `src/ths/CMakeLists.txt` |
| bpm | 1.1 | `bpm/main.py` |
| Docker base | (no tag yet) | build with `-t ths-base:X.Y.Z` |

---

## Step 4: Decide which version to bump

You only bump the parts you changed.

### Example A — Bug fix in `ths.c`

1. Bump **THS library** PATCH: `0.1.0` → `0.1.1` in `src/ths/CMakeLists.txt`
2. If you ship firmware with this fix, also bump **app** PATCH: `1.0.0` → `1.0.1` in `CMakeLists.txt`

### Example B — New `bpm` flag (e.g. `--deploy`)

1. Bump **bpm** MINOR: `1.1` → `1.2` in `bpm/main.py`
2. Reinstall: `bash scripts/bpm_installer.sh` (or rebuild Docker)

### Example C — Toolchain change in Docker only

1. Tag a new image: `ths-base:1.0.1`
2. Document the change in release notes or `CHANGELOG.md`
3. Firmware/library versions may stay the same

---

## Step 5: Bump the version in code

### 5.1 Firmware — `CMakeLists.txt`

Change the `VERSION` in the root `project()` line:

```cmake
project(app VERSION 1.0.1 LANGUAGES C)
```

Reconfigure and build:

```sh
bpm --project THS --config Debug --build Debug
```

### 5.2 THS library — `src/ths/CMakeLists.txt`

```cmake
project(ths VERSION 0.1.1 LANGUAGES C)
```

Rebuild and run tests:

```sh
bpm --project THS --config Debug --build Debug --test Debug
```

### 5.3 bpm — `bpm/main.py`

Find the `--version` argument and update the string:

```python
version="Build Project Manager 1.2",
```

Reinstall and verify:

```sh
bash scripts/bpm_installer.sh
bpm --version
```

---

## Step 6: Write a changelog entry

Edit **`CHANGELOG.md`** at the repo root (see [Keep a Changelog](https://keepachangelog.com/) format).

Add under `[Unreleased]` while developing, then rename to a version section on release:

```markdown
## [0.2.1] - 2026-05-28

### Fixed
- THS temperature read returns correct value after init

### Changed
- ths library 0.2.0 → 0.2.1
```

On release, move items from `[Unreleased]` into the new version block and update the comparison links at the bottom of `CHANGELOG.md`.

---

## Step 7: Test before you tag a release

From the project root:

```sh
# Local Debug build + tests
bpm --project THS --config Debug --build Debug --test Debug

# Release build (same as CI)
bpm --project THS --config Release --build Release
```

Or use Docker (matches CI):

```sh
docker build -t ths-test -f docker/Dockerfile.base .
docker run -e CI=true -e TARGET_PROJECT=THS ths-test
```

Fix any failures before tagging.

---

## Step 8: Create a Git release tag

When the build is ready to share (field test, OTA candidate, or milestone):

```sh
git add CMakeLists.txt src/ths/CMakeLists.txt bpm/main.py CHANGELOG.md
git commit -m "Release firmware 1.0.1, ths 0.1.1"
git tag -a v1.0.1 -m "THS v1.0.1 — firmware 1.0.1, ths 0.1.1, bpm 1.1"
git push origin HEAD
git push origin v1.0.1
```

Use the **`v`** prefix: `v1.0.1`, not `1.0.1`.

To inspect a tag later:

```sh
git show v1.0.1
git checkout v1.0.1   # detached HEAD — for building that exact snapshot
```

---

## Step 9: Version a Docker image

Build with an explicit tag so CI and teammates can pin it:

```sh
docker build -t ths-base:1.0.1 -f docker/Dockerfile.base .
```

Use the same number as the firmware release when the image is part of that release, or bump the image tag alone if only Docker changed.

List local images:

```sh
docker images ths-base
```

---

## Step 10: Prepare for OTA (future)

When you add over-the-air updates, the **firmware version** is what devices and the server will compare.

Planned flow:

1. **Define version once** in `CMakeLists.txt`:
   ```cmake
   project(app VERSION 1.2.0 LANGUAGES C)
   ```
2. **Expose in firmware** (to be added), e.g. generated header:
   ```c
   #define APP_VERSION "1.2.0"
   ```
3. **Ship in OTA manifest** (to be added), e.g.:
   ```json
   {
     "version": "1.2.0",
     "hardware": ["revA"],
     "url": "https://example.com/firmware/ths-1.2.0.bin"
   }
   ```

Until that exists, use the CMake `VERSION` and Git tag `vX.Y.Z` as the release identifier.

---

## Quick reference

| Task | Command / file |
|------|----------------|
| Show bpm version | `bpm --version` |
| Firmware version | `CMakeLists.txt` → `project(app VERSION …)` |
| Library version | `src/ths/CMakeLists.txt` → `project(ths VERSION …)` |
| Bump bpm | `bpm/main.py` → `--version` string |
| Tag release | `git tag -a vX.Y.Z -m "…"` |
| Push tag | `git push origin vX.Y.Z` |
| Tag Docker image | `docker build -t ths-base:X.Y.Z …` |
| Build + test | `bpm --project THS --config Debug --build Debug --test Debug` |

---

## See also

- [README](../README.md) — project overview
- [bpm](./HowToStart/bpm.md) — build and test commands
- [Docker / CI](./HowToStart/docker.md) — container builds and GitHub Actions
