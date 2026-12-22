#!/usr/bin/env sh

set -eu

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [ "$(uname -s)" = "Linux" ] && [ "${1:-}" = "make" ]; then
	export UNIRTOS_SDK_ROOT="$SCRIPT_DIR"
	cd -- "$SCRIPT_DIR"
	if [ -n "${UNIRTOS_TOOLCHAIN_ROOT:-}" ]; then
		ENTRY="$UNIRTOS_TOOLCHAIN_ROOT/bin/unirtos"
		if [ ! -x "$ENTRY" ]; then
			printf 'ERROR: Linux toolchain entry is not executable: %s\n' "$ENTRY" >&2
			exit 1
		fi
	else
		ENTRY=$(command -v unirtos) || {
			printf 'ERROR: load the Linux toolchain environment first (unirtos not found).\n' >&2
			exit 1
		}
	fi
	exec "$ENTRY" "$@"
fi

PYTHON_BIN="${PY3:-python}"

exec "$PYTHON_BIN" "$SCRIPT_DIR/qos_tools/python/unirtos_build.py" "$@"
