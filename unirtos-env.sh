#!/usr/bin/env bash
# Optional Linux SDK environment helper. Source it; do not execute it.
# Usage:
#   export UNIRTOS_TOOLCHAIN_ROOT="/path/to/unirtos-toolchain"
#   source /path/to/sdk/unirtos-env.sh
# Activate your CLI virtual environment separately, if one is needed.
# A successful load configures the environment; it does not certify a build.

if [ -z "${BASH_VERSION:-}" ]; then
    printf '[unirtos-env] ERROR: source this script from Bash.\n' >&2
    return 1 2>/dev/null || exit 1
fi

if [[ "${BASH_SOURCE[0]}" == "$0" ]]; then
    printf '[unirtos-env] ERROR: use source so changes affect the current shell.\n' >&2
    exit 1
fi

_unirtos_env_load() {
    local sdk_root toolchain_root

    if [[ "$(uname -s)" != Linux ]]; then
        printf '[unirtos-env] ERROR: this helper supports Linux only.\n' >&2
        return 1
    fi

    # Resolve this SDK, not a user-specific installation or a fixed SDK version.
    sdk_root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P) || return 1
    if [[ ! -f "$sdk_root/build.sh" || ! -d "$sdk_root/qos_kernel" ]]; then
        printf '[unirtos-env] ERROR: keep this script in the SDK root.\n' >&2
        return 1
    fi

    if [[ -z "${UNIRTOS_TOOLCHAIN_ROOT:-}" ]]; then
        printf '[unirtos-env] ERROR: export UNIRTOS_TOOLCHAIN_ROOT to your toolchain directory first.\n' >&2
        return 1
    fi
    toolchain_root=$(cd -- "$UNIRTOS_TOOLCHAIN_ROOT" && pwd -P) || return 1
    if [[ ! -r "$toolchain_root/env_setup.sh" || ! -d "$toolchain_root/bin" ]]; then
        printf '[unirtos-env] ERROR: toolchain must contain env_setup.sh and bin: %s\n' "$toolchain_root" >&2
        return 1
    fi

    # Do not edit the toolchain environment or choose a Python virtualenv here.
    export UNIRTOS_TOOLCHAIN_ROOT="$toolchain_root"
    if ! source "$toolchain_root/env_setup.sh"; then
        printf '[unirtos-env] ERROR: toolchain environment setup failed.\n' >&2
        return 1
    fi
    export UNIRTOS_TOOLCHAIN_ROOT="$toolchain_root"
    export UNIRTOS_SDK_ROOT="$sdk_root"
    # Prefer the shared launcher; never pin PATH to ~/.unirtos/sdk/vmain.
    export PATH="$toolchain_root/bin:$PATH"
    hash -r

    printf '[unirtos-env] SDK: %s\n' "$UNIRTOS_SDK_ROOT"
    printf '[unirtos-env] Toolchain: %s\n' "$UNIRTOS_TOOLCHAIN_ROOT"
    if [[ ! -x "$toolchain_root/bin/unirtos" ]]; then
        printf '[unirtos-env] WARNING: install the Linux unirtos launcher in %s/bin before using the shared entry.\n' "$toolchain_root" >&2
    fi
}

if _unirtos_env_load; then
    unset -f _unirtos_env_load
else
    unset -f _unirtos_env_load
    return 1
fi