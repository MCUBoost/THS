#!/usr/bin/env python3
"""
Build Project Manager
=====================
A unified command-line tool for configuring, building, and testing C/C++ projects.

This tool provides a consistent interface for local builds and CI/CD workflows.

Usage examples:
    bpm --config Debug
    bpm --build Release
    bpm --project THS --config Debug --build Debug
    bpm --test Debug
    bpm --project THS --check Debug
    bpm --analyze Debug
    bpm --memcheck Debug
    bpm --doc Debug
    bpm --version

Key Features:
    • Configure CMake projects using presets
    • Build project targets
    • Run unit tests
    • Run quality checks (cppcheck, clang analyzer, valgrind)
    • Generate Doxygen HTML and PDF documentation
    • Centralized logging via custom Log() handler
"""

from __future__ import annotations
import argparse
import subprocess
import shlex
import sys
import shutil
import webbrowser
from pathlib import Path
from typing import Optional, List, Dict

from error_handler import Log

# Global logger instance
log = Log()

# --------------------------------------------------------------------------- #
# Helper Functions
# --------------------------------------------------------------------------- #

def _run(cmd: List[str], cwd: Optional[Path] = None,
         env: Optional[Dict[str, str]] = None) -> int:
    """
    Execute a shell command and stream output.
    Returns the command's exit code.
    """
    pretty = " ".join(shlex.quote(p) for p in cmd)
    log.message(f"Executing: {pretty}")
    process = subprocess.Popen(cmd, cwd=cwd, env=env)
    process.wait()
    return process.returncode


# --------------------------------------------------------------------------- #
# Project Operations
# --------------------------------------------------------------------------- #

def configure_project(build_type: str, project_name: str) -> bool:
    """
    Configure the CMake project using a named preset and optional project name.
    """
    log.info(f"Configuring project using preset '{build_type}'...")

    ret = _run([
        "cmake",
        "--preset", build_type,
        f"-DCMAKE_PROJECT_NAME={project_name}"
    ])

    if ret != 0:
        log.error(f"CMake configuration failed (exit code {ret}).")
        return False

    log.success(f"Configuration successful using preset: {build_type}")
    return True


def build_project(build_type: str) -> bool:
    """
    Build the project using the provided CMake preset.
    """
    log.info(f"Building project with configuration '{build_type}'...")

    ret = _run([
        "cmake",
        "--build",
        "--preset", build_type
    ])

    if ret != 0:
        log.fatal(f"Build failed (exit code {ret}).")
        return False

    log.success("Build completed successfully.")
    return True

def clean_project(build_type: str) -> bool:
    """
    Clean the project using the provided CMake preset.
    """
    log.info(f"Cleaning project with configuration '{build_type}'...")

    ret = _run([
        "cmake",
        "--build",
        "--preset", build_type,
        "--target",
        "clean"
    ])

    if ret != 0:
        log.fatal(f"Clean failed (exit code {ret}).")
        return False

    log.success("Clean completed successfully.")
    return True

def remove_project(build_type: str) -> bool:
    """
    Remove the project.
    """
    log.info(f"Removing project with configuration '{build_type}'...")

    ret = _run([
        "rm",
        "-rf", f"build/{build_type}"
    ])

    if ret != 0:
        log.fatal(f"Remove failed (exit code {ret}).")
        return False

    log.success("Remove completed successfully.")
    return True

def test_project(build_type: str) -> bool:
    """
    Test the project.
    """
    log.info(f"Testing project with configuration '{build_type}'...")

    ret = _run([
        "ctest",
        "--test-dir", f"build/{build_type}",
        "--output-on-failure"
    ])

    if ret != 0:
        log.fatal(f"Test failed (exit code {ret}).")
        return False

    log.success("Test completed successfully.")
    return True


def _require_tool(tool_name: str) -> bool:
    if shutil.which(tool_name) is None:
        log.error(f"Required tool not found: {tool_name}")
        return False
    return True


def _detect_project_root() -> Path:
    """
    Resolve project root from current working directory first.
    Works reliably for both source runs and PyInstaller binaries.
    """
    cwd = Path.cwd().resolve()

    for candidate in [cwd, *cwd.parents]:
        if (candidate / "CMakeLists.txt").exists() and (candidate / "src" / "ths").exists():
            return candidate

    source_guess = Path(__file__).resolve().parent.parent
    if (source_guess / "CMakeLists.txt").exists():
        return source_guess

    return cwd
def _memcheck_binary(project_root: Path, test_binary: Path) -> bool:
    if not test_binary.exists():
        log.error(f"Test binary not found: {test_binary}")
        return False

    valgrind_cmd = [
        "valgrind",
        "--leak-check=full",
        "--show-leak-kinds=all",
        "--track-origins=yes",
        "--error-exitcode=1",
    ]
    suppression_file = project_root / "valgrind.supp"
    if suppression_file.exists():
        valgrind_cmd.append(f"--suppressions={suppression_file}")
    valgrind_cmd.append(str(test_binary))

    if _run(valgrind_cmd, cwd=project_root) != 0:
        log.error("valgrind checks failed.")
        return False

    log.success("valgrind checks passed.")
    return True

def check_project(build_type: str) -> bool:
    """
    Run static and runtime checks: cppcheck, clang --analyze, and valgrind.
    """
    project_root = _detect_project_root()
    log.info(f"Project root: {project_root}")

    for tool in ["cppcheck", "clang", "valgrind"]:
        if not _require_tool(tool):
            return False

    log.info("Running cppcheck...")
    cppcheck_cmd = [
        "cppcheck",
        "--enable=warning,style,performance,portability",
        "--std=c11",
        "--error-exitcode=1",
        "--inline-suppr",
        "-I", str(project_root / "app"),
        "-I", str(project_root / "src" / "ths"),
        str(project_root / "main.c"),
        str(project_root / "app" / "app.c"),
        str(project_root / "src" / "ths" / "ths.c"),
    ]
    if _run(cppcheck_cmd, cwd=project_root) != 0:
        log.error("cppcheck failed.")
        return False
    log.success("cppcheck passed.")    
    return True

def analyze_project(build_type: str) -> bool:
    """
    Run clang static analysis.
    """
    log.info(f"Analyzing project with configuration '{build_type}'...")
    project_root = _detect_project_root()
    include_args = [
        "-I", str(project_root / "app"),
        "-I", str(project_root / "src" / "ths"),
    ]
    for source in [
        project_root / "main.c",
        project_root / "app" / "app.c",
        project_root / "src" / "ths" / "ths.c",
    ]:
        clang_cmd = [
            "clang",
            "--analyze",
            "-std=c11",
            *include_args,
            str(source),
        ]
        if _run(clang_cmd, cwd=project_root) != 0:
            log.error(f"clang static analysis failed for {source.name}.")
            return False
    log.success("clang static analysis passed.")
    return True

def memcheck_project(build_type: str) -> bool:
    """
    Run valgrind memory checks.
    """
    log.info(f"Memchecking project with configuration '{build_type}'...")
    project_root = _detect_project_root()
    test_binary = project_root / "build" / build_type / "tests" / "THS_tests"
    if not _memcheck_binary(project_root, test_binary):
        return False
    app_binary = project_root / "build" / build_type / "app"
    if not _memcheck_binary(project_root, app_binary):
        return False
    log.success("Memory checks passed.")
    return True

def generate_documentation(build_type: str) -> bool:
    """
    Generate HTML and PDF documentation (Doxygen + non-interactive pdflatex).
    """
    log.info("Generating documentation (Doxygen HTML + PDF)...")
    project_root = _detect_project_root()

    if not _require_tool("doxygen"):
        return False

    if _run(["doxygen", "Doxyfile"], cwd=project_root) != 0:
        log.error("doxygen failed.")
        return False

    latex_dir = project_root / "docs" / "doxygen" / "latex"
    makefile = latex_dir / "Makefile"
    if makefile.is_file():
        if shutil.which("pdflatex") is None:
            log.warning(
                "pdflatex not found; HTML docs generated, PDF skipped. "
                "Install: sudo apt-get install -y texlive-latex-extra "
                "texlive-fonts-recommended texlive-latex-recommended"
            )
        elif not _require_tool("make"):
            log.warning("make not found; HTML docs generated, PDF skipped.")
        else:
            # -interaction=nonstopmode: never wait for keyboard on LaTeX errors
            latex_cmd = "pdflatex -interaction=nonstopmode -halt-on-error"
            if _run(
                ["make", "pdf", f"LATEX_CMD={latex_cmd}"],
                cwd=latex_dir,
            ) != 0:
                log.error(
                    "PDF build failed (see docs/doxygen/latex/refman.log)."
                )
                return False
            log.success(f"PDF: {latex_dir / 'refman.pdf'}")

    index_html = project_root / "docs" / "doxygen" / "html" / "index.html"
    webbrowser.open(index_html.as_uri())
    log.success("Documentation generated (HTML; PDF if LaTeX is installed).")
    return True
# --------------------------------------------------------------------------- #
# CLI Initialization
# --------------------------------------------------------------------------- #

def create_cli_parser() -> argparse.ArgumentParser:
    """
    Creates and returns the command-line argument parser.
    """
    parser = argparse.ArgumentParser(
        prog="bpm",
        description="Build Project Manager CLI"
    )

    parser.add_argument(
        "--version",
        action="version",
        version="Build Project Manager 0.2.0",
        help="Show version information and exit"
    )

    parser.add_argument(
        "--project",
        type=str,
        choices=["THS"],
        help="Select which project configuration to use"
    )

    parser.add_argument(
        "--config",
        type=str,
        choices=["Debug", "Release"],
        help="Configure the project using the specified build type"
    )

    parser.add_argument(
        "--build",
        type=str,
        choices=["Debug", "Release"],
        help="Build the project using the specified build type"
    )
    
    parser.add_argument(
        "--clean",
        type=str,
        choices=["Debug", "Release"],
        help="Clean the project using the specified build type"
    )
    
    parser.add_argument(
        "--remove",
        type=str,
        choices=["Debug", "Release"],
        help="Remove the project using the specified build type"
    )
    
    parser.add_argument(
        "--test",
        type=str,
        choices=["Debug", "Release"],
        help="Test the project using the specified build type"
    )
    parser.add_argument(
        "--check",
        type=str,
        choices=["Debug", "Release"],
        help="Run cppcheck static analysis checks"
    )
    parser.add_argument(
        "--analyze",
        type=str,
        choices=["Debug", "Release"],
        help="Run clang static analyzer checks"
    )
    parser.add_argument(
        "--memcheck",
        type=str,
        choices=["Debug", "Release"],
        help="Run valgrind memory checks on THS_tests"
    )
    parser.add_argument(
        "--doc",
        type=str,
        choices=["Debug", "Release"],
        help="Generate Doxygen HTML and PDF from Doxyfile (opens HTML in browser; "
             "Debug|Release accepted for CLI consistency, same doc output)",
    )

    return parser


# --------------------------------------------------------------------------- #
# Main Entry Point
# --------------------------------------------------------------------------- #

def main(argv: Optional[List[str]] = None) -> int:
    """
    Main entry point of the Build Project Manager CLI.
    """
    parser = create_cli_parser()
    args = parser.parse_args(argv)
    
    
    if args.clean:
        if not clean_project(args.clean):
            return 1
    
    if args.remove:
        if not remove_project(args.remove):
            return 1
    
    if args.check:
        if not check_project(args.check):
            return 1
    # Run configuration
    if args.config:
        if not args.project:
            log.error("You must specify --project when using --config.")
            return 1

        if not configure_project(args.config, args.project):
            return 1

    if args.analyze:
        if not analyze_project(args.analyze):
            return 1

        
    # Run build
    if args.build:
        if not build_project(args.build):
            return 1

 
    if args.test:
        if not test_project(args.test):
            return 1

    if args.memcheck:
        if not memcheck_project(args.memcheck):
            return 1
    if args.doc:
        if not generate_documentation(args.doc):
            return 1
        
    return 0


if __name__ == "__main__":
    sys.exit(main())
