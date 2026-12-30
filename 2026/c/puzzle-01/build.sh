#!/usr/bin/env bash
# Build the application for the NUCLEO-F401RE board.
# Usage: ./build.sh [extra west build arguments, for example -p always]

set -euo pipefail

BOARD="nucleo_f401re"
APP_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
VENV_DIR="${APP_DIR}/../../.venv"

if [[ ! -f "${VENV_DIR}/bin/activate" ]]; then
    echo "Error: virtual environment not found at ${VENV_DIR}" >&2
    exit 1
fi

# The activate script also sets ZEPHYR_BASE.
source "${VENV_DIR}/bin/activate"

west build -b "${BOARD}" -d "${APP_DIR}/build" "${APP_DIR}" "$@"
