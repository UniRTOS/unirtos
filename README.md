# UniRTOS SDK

[English](README.md) | [简体中文](README_zh.md)

UniRTOS SDK is a unified embedded development kit for multiple Quectel cellular module platforms. It provides consistent APIs and component architecture, supports cross-platform development and efficient porting, and integrates rich middleware, drivers, protocol stacks, and application examples to accelerate the development and deployment of intelligent embedded devices.

## Key Features
- Multi-platform support (for example, eigen_718)
- Based on the FreeRTOS kernel and adaptable to multiple hardware architectures
- Modular design with flexible feature trimming
- Rich drivers and middleware (networking, storage, audio, camera, FOTA, NVM, and more)
- Kconfig-based configuration with menuconfig UI support
- CMake build system with Ninja/Make backends
- Standard application examples and secondary development interfaces

## Directory Structure
```
├── build.sh                # SDK build entry (Windows; Linux app dispatch)
├── unirtos-env.sh          # Optional Bash environment helper for Linux
├── CMakeLists.txt          # Top-level CMake configuration
├── Kconfig                 # Main configuration entry
├── qos_applications/       # Application examples and business code
│   ├── app_init/           # Application initialization and registration
│   └── unirtos_std/        # Standard application set
├── qos_components/         # System components and middleware
│   ├── components/         # Modular feature components
│   └── system/             # System services, drivers, protocol stacks
├── qos_kernel/             # Platform kernel adaptation and libraries
│   └── eigen_718/          # Typical platform adaptation
├── qos_tools/              # Build toolchain and scripts
│   └── python/             # Python tools for build/config/package
└── ...
```

## Quick Start

### 1. Install Toolchain and CLI

- [Development Preparation](https://www.quectel.com.cn/unirtos/docs?docs_page=%E5%BF%AB%E9%80%9F%E4%B8%8A%E6%89%8B/%E5%BC%80%E5%8F%91%E5%87%86%E5%A4%87/%E5%BC%80%E5%8F%91%E5%87%86%E5%A4%87.html)
- [Install Cross-Compilation Toolchain](https://www.quectel.com.cn/unirtos/docs?docs_page=%E5%BF%AB%E9%80%9F%E4%B8%8A%E6%89%8B/%E7%8E%AF%E5%A2%83%E6%90%AD%E5%BB%BA/%E7%8E%AF%E5%A2%83%E6%90%AD%E5%BB%BA.html)
- [Install Python3](https://www.python.org/downloads/)
- [Install Git](https://git-scm.com)
- Install `unirtos-cli`: `pip install unirtos-cli`

Verify the environment:

```bash
python --version # Python3
git --version
unirtos --version # 1.0.5 or later
unirtos-cli version # 1.0.15 or later
```

### 2. Create a Project with unirtos-cli

```bash
unirtos-cli new unirtos-app
cd unirtos-app
```

Edit `env_config.json` and configure at least:
- `sdk.version`
- `build.module`

Optional fields:
- `build.version`
- `libraries.list`

### 3. Pull SDK and Libraries

```bash
unirtos-cli env-setup
```

### 4. Configure, Build, and Clean

```bash
unirtos-cli menuconfig
unirtos-cli build
unirtos-cli clean
```

### Build Outputs
- Build outputs are generated in `qos_build/release/<version>/` under the project directory.
- `<version>` is resolved in this order: use the name passed by `unirtos-cli build -v/--version` first; if not provided, use `build.version` from `env_config.json`; otherwise, use the app root folder name (the folder containing `env_config.json`).

## Linux Application Builds

### Requirements and Scope

- Linux toolchain download: <!-- Add the new toolchain release URL before publishing. -->
- Use a Linux toolchain release containing the updated executable `bin/unirtos` shared entry. It is distributed with the toolchain, **not copied into this SDK**. An older archive without this entry is insufficient; the download URL is intentionally left blank until the new toolchain is published.
- Validated host: Ubuntu 22.04 x86-64, Bash, Python 3.10.12, Git, and `unirtos-cli` 1.0.20. Validated tools: ARM GCC 10.2.1, CMake 3.28.3, and Ninja 1.12.1.
- Validated target: **EG800ZCN_LA / eigen_718, application mode (`type=app`) only**. This does not certify other modules, Linux builds of other platforms, platform/`all` builds, or device operation.

### Load the Environment and Build

After obtaining an SDK containing these changes and configuring the application's `sdk.version` and `build.module` to select it:

```bash
export UNIRTOS_TOOLCHAIN_ROOT="/path/to/unirtos-toolchain"
source "/path/to/selected-sdk/unirtos-env.sh"

# Activate your CLI virtual environment separately, if required.
command -v unirtos
unirtos --version

cd "/path/to/application"
unirtos-cli build -m EG800ZCN_LA
```

Source [unirtos-env.sh](unirtos-env.sh) from Bash; do not execute it as a child process. It locates the SDK from its own directory, exports `UNIRTOS_SDK_ROOT`, loads the existing toolchain environment, puts the toolchain `bin` first in `PATH`, and refreshes the command cache. It does not activate a virtual environment, install software, or pin `PATH` to a particular SDK version. It warns if the shared `unirtos` entry is missing; a successful environment load alone does not mean a build can run.

The CLI must select the adapted SDK, not an older installed copy. Its selected SDK working directory takes precedence over a stale `UNIRTOS_SDK_ROOT`. The build route is:

**unirtos-cli build → toolchain bin/unirtos → selected SDK CMake/Ninja**

Direct calls through [build.sh](build.sh) use the same shared entry for Linux `make`. For example, from the SDK root:

```bash
sh ./build.sh make --project EG800ZCN_LA --version LINUX_APP --type app --operation r --jobs 2
```

The default direct-build output is under the SDK's `qos_build`; external applications built by the CLI keep outputs under the application. Use the same non-root build user consistently. Do not copy Windows build caches to Linux.

### Host Libraries and File Permissions

The SDK packaging tools are 32-bit x86 Linux executables. The updated toolchain entry checks `libc6-i386`, `lib32gcc-s1`, and `lib32stdc++6` before building. On supported Ubuntu/Debian x86-64 hosts it attempts to install only missing packages with `apt-get`; only installation may use `sudo`. Installed dependencies are skipped. It does not run a system upgrade and rejects dependency plans that upgrade or remove existing packages. No permission, unsupported hosts, stale package lists, or installation failures produce an error instead of continuing the build. Only Ubuntu 22.04 has been build-validated.

For CI or administrator-managed hosts, preinstall the libraries and set `UNIRTOS_AUTO_INSTALL_DEPS=0` to disable automatic installation. Noninteractive sessions without usable noninteractive `sudo` fail rather than waiting for a password. Do not run the whole build with `sudo`.

The SDK records executable mode for the three packaging tools in Git and uses case-correct platform directories and header names. Prefer `git clone` on a Linux filesystem; extraction or copying through filesystems/tools that lose execute bits or change filename case can require repairs. No header-content changes or case-compatibility symlinks are needed.

## Community Forum
[Visit the Forum](https://forumschinese.quectel.com/c/66-category/66)

## Contribution Guide
Issues and pull requests are welcome.
Please include a clear change summary and basic verification results in your submission.

---

For commercial support or custom development, please contact the maintainers.
