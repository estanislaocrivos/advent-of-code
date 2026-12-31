#!/usr/bin/env bash
# Flash the last build to the NUCLEO-F401RE board through the on-board ST-LINK.
# Usage: ./flash.sh
# Run ./build.sh first.

set -euo pipefail

# The board default runner is STM32CubeProgrammer. It is not installed, so use OpenOCD.
RUNNER="openocd"
APP_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
VENV_DIR="${APP_DIR}/../../.venv"
BUILD_DIR="${APP_DIR}/build"

if [[ ! -f "${VENV_DIR}/bin/activate" ]]; then
    echo "Error: virtual environment not found at ${VENV_DIR}" >&2
    exit 1
fi

if [[ ! -f "${BUILD_DIR}/zephyr/zephyr.elf" ]]; then
    echo "Error: no build found. Run ./build.sh first." >&2
    exit 1
fi

if ! command -v openocd > /dev/null; then
    echo "Error: openocd not found in PATH." >&2
    exit 1
fi

# The activate script also sets ZEPHYR_BASE.
source "${VENV_DIR}/bin/activate"

west flash -d "${BUILD_DIR}" --runner "${RUNNER}"
