#!/usr/bin/env python3
"""
Project Pipeline Manager
========================
A unified command-line tool for configuring, building, and testing C/C++ projects.

This tool provides a consistent interface for developer pipelines and CI systems.

Usage examples:
    ppm --config Debug
    ppm --build Release
    ppm --project IoT --config Debug --build Debug
    ppm --test Unit
    ppm --version

Key Features:
    • Configure CMake projects using presets
    • Build project targets
    • Run unit tests or coverage tests
    • Centralized logging via custom Log() handler
"""

from __future__ import annotations
import argparse
import subprocess
import shlex
import sys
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
# Pipeline Operations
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


# --------------------------------------------------------------------------- #
# CLI Initialization
# --------------------------------------------------------------------------- #

def create_cli_parser() -> argparse.ArgumentParser:
    """
    Creates and returns the command-line argument parser.
    """
    parser = argparse.ArgumentParser(
        prog="ppm",
        description="Project Pipeline Manager CLI"
    )

    parser.add_argument(
        "--version",
        action="version",
        version="Project Pipeline Manager 1.0",
        help="Show version information and exit"
    )

    parser.add_argument(
        "--project",
        type=str,
        choices=["IoT", "Railway"],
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

    return parser


# --------------------------------------------------------------------------- #
# Main Entry Point
# --------------------------------------------------------------------------- #

def main(argv: Optional[List[str]] = None) -> int:
    """
    Main entry point of the Project Pipeline Manager CLI.
    """
    parser = create_cli_parser()
    args = parser.parse_args(argv)

    # Run configuration
    if args.config:
        if not args.project:
            log.error("You must specify --project when using --config.")
            return 1

        ok = configure_project(args.config, args.project)
        if not ok:
            return 1

    # Run build
    if args.build:
        if not build_project(args.build):
            return 1


    return 0


if __name__ == "__main__":
    sys.exit(main())