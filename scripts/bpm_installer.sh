#!/bin/bash
# Build Project Manager (bpm) — automated installer: venv, deps, PyInstaller, system install.
set -euo pipefail

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
VENV_DIR="${PROJECT_DIR}/.venv"
DIST_BINARY="${PROJECT_DIR}/dist/bpm"



check_venv() {
	local root="${1:-.}"
	[[ -f "${root}/.venv/pyvenv.cfg" ]]
}

ensure_venv() {
	if check_venv "${PROJECT_DIR}"; then
		echo "Virtual environment found at ${VENV_DIR}"
	else
		echo "Creating virtual environment at ${VENV_DIR}..."
		python3 -m venv "${VENV_DIR}"
	fi
	# shellcheck source=/dev/null
	source "${VENV_DIR}/bin/activate"
}

install_dependencies() {
	echo "Installing Python dependencies..."
	python -m pip install --upgrade pip
	python -m pip install -r "${PROJECT_DIR}/requirements.txt"
}

build_bpm() {
	echo "Building bpm executable with PyInstaller..."
	cd "${PROJECT_DIR}"
	pyinstaller --onefile --clean \
		--paths scripts \
		--name bpm \
		scripts/bpm.py \
		--distpath dist
}

install_bpm() {
	if [[ "${BPM_INSTALL_USER:-0}" == "1" ]]; then
		mkdir -p "${INSTALL_DIR}"
		install -m 755 "${DIST_BINARY}" "${INSTALL_DIR}/bpm"
	elif [[ "$(id -u)" -eq 0 ]]; then
		install -m 755 "${DIST_BINARY}" "/usr/local/bin/bpm"
	elif command -v sudo &>/dev/null; then
		sudo install -m 755 "${DIST_BINARY}" "/usr/local/bin/bpm"
	else
		echo "No sudo and not root. Use: BPM_INSTALL_USER=1 $0" >&2
		exit 1
	fi
}

verify_bpm() {
	local bpm_cmd="bpm"

	if ! command -v bpm &>/dev/null; then
		if [[ ":${PATH}:" != *":${INSTALL_DIR}:"* ]]; then
			echo "Warning: ${INSTALL_DIR} is not on your PATH." >&2
			echo "Add this to your shell profile (~/.bashrc or ~/.zshrc):" >&2
			echo "  export PATH=\"${INSTALL_DIR}:\$PATH\"" >&2
		fi
		bpm_cmd="${INSTALL_DIR}/bpm"
	fi

	echo "Verifying installation..."
	"${bpm_cmd}" --version
}

main() {
	ensure_venv
	install_dependencies
	build_bpm
	install_bpm
	verify_bpm
	echo "bpm installed successfully."
}

main "$@"
