# Doxygen documentation (HTML and PDF)

THS API and project docs are generated with [Doxygen](https://www.doxygen.org/) from `Doxyfile` at the repo root. The main page is [README.md](../../README.md) (`USE_MDFILE_AS_MAINPAGE`).

## Quick start with `bpm`

From the project root (after [installing `bpm`](./bpm.md)):

```sh
bpm --doc Debug
```

This runs:

1. `doxygen Doxyfile` → HTML under `docs/doxygen/html/`
2. `make pdf` in `docs/doxygen/latex/` → `refman.pdf` (if `make` and LaTeX are installed)
3. Opens `docs/doxygen/html/index.html` in your default browser

`Debug` and `Release` are both accepted; documentation does not depend on the CMake preset.

## Prerequisites

### Required

```sh
sudo apt-get update
sudo apt-get install -y doxygen graphviz
```

`graphviz` provides `dot` for call graphs and diagrams.

### Optional (PDF output)

```sh
sudo apt-get install -y texlive-latex-extra texlive-fonts-recommended \
  texlive-latex-recommended latexmk make
```

Without LaTeX, `bpm --doc` still produces HTML and skips PDF with a warning.

## Manual commands

Same steps without `bpm`:

```sh
doxygen Doxyfile
make -C docs/doxygen/latex pdf \
  LATEX_CMD='pdflatex -interaction=nonstopmode -halt-on-error'
```

Output:

| Format | Path |
|--------|------|
| HTML (main page) | `docs/doxygen/html/index.html` |
| PDF | `docs/doxygen/latex/refman.pdf` |

## What is documented

Configured in `Doxyfile` `INPUT`:

- `README.md` (main page)
- `CHANGELOG.md`
- `app/`, `src/ths/`, `main.c`
- `docs/HowToStart/`, `docs/VERSIONING.md`, `docs/bugs/`

Headers need a **`@file` block** for file briefs in the file list:

```c
/**
 * @file ths.h
 * @brief Public C API for the THS library.
 */
```

## PDF notes

- **Non-interactive build:** `LATEX_BATCHMODE = YES` in `Doxyfile`; `bpm --doc` passes `-interaction=nonstopmode` to `pdflatex`.
- **Unicode:** `README.md` must avoid emoji and box-drawing characters (`├`, `✅`, etc.) or pdfLaTeX fails. Use ASCII in trees (`+--`, `|`) and `[x]` / `[ ]` in checklists.
- **Errors:** See `docs/doxygen/latex/refman.log` if PDF build fails.

## Configuration highlights

| Doxyfile tag | Value | Purpose |
|--------------|-------|---------|
| `OUTPUT_DIRECTORY` | `docs/doxygen` | Generated output root |
| `USE_MDFILE_AS_MAINPAGE` | `README.md` | Home page content |
| `GENERATE_LATEX` | `YES` | Enable PDF build |
| `LATEX_BATCHMODE` | `YES` | No interactive LaTeX prompts |
| `EXCLUDE` | `build`, `.venv`, `docs/doxygen`, … | Skip build artifacts |

## See also

- [bpm](./bpm.md) — `--doc` and other commands
- [CMake](./cmake.md) — build presets (separate from docs)
- [Doxyfile](../../Doxyfile) — full configuration
