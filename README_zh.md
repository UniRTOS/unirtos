# UniRTOS SDK

[English](README.md) | 简体中文

UniRTOS SDK 是一个面向移远通信蜂窝模组各类平台的统一嵌入式开发套件，提供一致的接口与组件体系，支持跨平台开发与高效移植，集成丰富的中间件、驱动、协议栈和应用示例，助力快速开发和部署嵌入式智能终端。

## 主要特性
- 支持多平台（如 eigen_718）
- 基于 FreeRTOS 内核，适配多种硬件架构
- 组件化设计，支持灵活裁剪
- 丰富的驱动与中间件（网络、存储、音频、摄像头、FOTA、NVM 等）
- Kconfig 配置系统，支持 menuconfig 图形化配置
- CMake 构建系统，支持 Ninja/Make 多后端
- 提供标准应用示例和二次开发接口

## 目录结构
```
├── build.sh                # SDK 构建入口（Windows；Linux 应用构建转发）
├── unirtos-env.sh          # Linux 可选 Bash 环境加载脚本
├── CMakeLists.txt          # 顶层 CMake 配置
├── Kconfig                 # 主配置入口
├── qos_applications/       # 应用示例与业务代码
│   ├── app_init/           # 应用初始化与注册
│   └── unirtos_std/        # 标准应用集
├── qos_components/         # 系统组件与中间件
│   ├── components/         # 可裁剪功能组件
│   └── system/             # 系统服务、驱动、协议栈
├── qos_kernel/             # 平台内核适配与库
│   └── eigen_718/          # 典型平台适配
├── qos_tools/              # 构建工具链与脚本
│   └── python/             # 构建/配置/打包 Python 工具
└── ...
```

## 快速上手

### 1. 安装工具链与 CLI

- [开发准备](https://www.quectel.com.cn/unirtos/docs?docs_page=快速上手/开发准备/开发准备.html)
- [安装交叉编译工具链](https://www.quectel.com.cn/unirtos/docs?docs_page=快速上手/环境搭建/环境搭建.html)
- [安装 Python3](https://www.python.org/downloads/)
- [安装 Git](https://git-scm.com)
- 安装 `unirtos-cli`：`pip install unirtos-cli`

安装完成后，确认以下命令可用：

```bash
python --version # Python3
git --version
unirtos --version # 1.0.5 及以上版本
unirtos-cli version # 1.0.15 及以上版本
```

### 2. 使用 unirtos-cli 创建项目

```bash
unirtos-cli new unirtos-app
cd unirtos-app
```

编辑 `env_config.json`，至少配置以下字段：
- `sdk.version`
- `build.module`

可选字段：
- `build.version`
- `libraries.list`

### 3. 拉取 SDK 与依赖库

```bash
unirtos-cli env-setup
```

### 4. 配置、编译与清理

```bash
unirtos-cli menuconfig
unirtos-cli build
unirtos-cli clean
```

Windows 下 BK7258 构建会临时映射空闲盘符。增量构建在映射成功后按实际虚拟路径检查 CMake 缓存；若盘符变化或缓存来自实体路径，会自动清理不兼容的构建目录，路径一致时保留缓存。

### 产物说明
- 构建产物位于项目目录下的 `qos_build/release/<version>/`
- 其中 `<version>` 取值规则：优先使用 `unirtos-cli build -v/--version` 指定的名称；未指定时使用 `env_config.json` 中的 `build.version`；若仍未配置，则使用应用根目录名称（即 `env_config.json` 所在文件夹名称）。

## Linux 应用构建

### 前置条件与支持范围

- Linux 工具链下载：<!-- 新版工具链发布前补充下载链接。 -->
- 使用包含新版可执行 `bin/unirtos` 共享入口的 Linux 工具链。该入口**随工具链发布，不放入本 SDK**；旧工具链缺少此入口时不能直接使用。本处下载链接暂留空，待新版工具链发布后补充。
- 已验证宿主机：Ubuntu 22.04 x86-64、Bash、Python 3.10.12、Git、`unirtos-cli` 1.0.20。已验证工具：ARM GCC 10.2.1、CMake 3.28.3、Ninja 1.12.1。
- 已验证目标仅为 **EG800ZCN_LA / eigen_718 的应用模式（`type=app`）**。不代表其他机型、其他平台的 Linux 构建、平台/`all` 构建或设备运行已通过验证。

### 加载环境并编译

获取包含本适配的 SDK，并在应用配置中通过 `sdk.version` 和 `build.module` 选中该 SDK 与目标机型后：

```bash
export UNIRTOS_TOOLCHAIN_ROOT="/path/to/unirtos-toolchain"
source "/path/to/selected-sdk/unirtos-env.sh"

# 如需使用 CLI 虚拟环境，请单独激活。
command -v unirtos
unirtos --version

cd "/path/to/application"
unirtos-cli build -m EG800ZCN_LA
```

应在 Bash 中 `source` [unirtos-env.sh](unirtos-env.sh)，不要作为子进程直接执行。它根据自身位置定位 SDK 并设置 `UNIRTOS_SDK_ROOT`，加载既有工具链环境，将工具链 `bin` 放到 `PATH` 前面并清除命令缓存。它不自动激活虚拟环境、不安装软件，也不将 `PATH` 固定到某个 SDK 版本。缺少共享 `unirtos` 时会给出警告；环境加载成功本身不代表构建条件已齐全。

CLI 应选中包含适配的新 SDK，而不是旧的安装副本。CLI 选定的 SDK 工作目录优先于陈旧的 `UNIRTOS_SDK_ROOT`。调用关系为：

**unirtos-cli build → 工具链 bin/unirtos → 选定 SDK 的 CMake/Ninja**

通过 [build.sh](build.sh) 直接调用 Linux `make` 时，也转交同一工具链入口。例如在 SDK 根目录中执行：

```bash
sh ./build.sh make --project EG800ZCN_LA --version LINUX_APP --type app --operation r --jobs 2
```

直接构建默认输出到 SDK 的 `qos_build`；通过 CLI 构建外部应用时，产物仍在应用目录。全程使用同一非 root 用户，不要将 Windows 构建缓存复制到 Linux 使用。

### 系统运行库与文件权限

SDK 打包工具是 32 位 x86 Linux 可执行文件。新版工具链入口会在构建前检查 `libc6-i386`、`lib32gcc-s1`、`lib32stdc++6`。在受支持的 Ubuntu/Debian x86-64 上，缺失时通过 `apt-get` 尝试安装，仅安装步骤可能调用 `sudo`；已安装则跳过。不执行系统升级，并拒绝需要升级或卸载已有包的依赖计划。无权限、系统不支持、软件源索引过期或安装失败时明确报错，不继续编译。目前实际构建验证仅覆盖 Ubuntu 22.04。

CI 或统一管理的主机可由管理员预装依赖，并设置 `UNIRTOS_AUTO_INSTALL_DEPS=0` 禁止自动安装。非交互会话没有可用的非交互 `sudo` 权限时直接失败，不等待密码。不要用 `sudo` 执行整个编译流程。

SDK 在 Git 中记录三个打包工具的执行位，并修正平台目录和头文件名的大小写。建议在 Linux 文件系统上通过 `git clone` 获取；压缩包解压或跨文件系统复制若丢失执行位、改变名称大小写，需要额外修复。不修改头文件内容，也不需要大小写兼容符号链接。

## 论坛社区
[点击访问](https://forumschinese.quectel.com/c/66-category/66)

## 贡献指南
欢迎提交 Issue、PR 参与共建。
提交时请附上清晰的改动说明与基础验证结果。

---

如需商业支持或定制开发，请联系维护者。
