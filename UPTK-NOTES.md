# 海光BW100源码适配说明

本仓库保存UPTK迁移后的应用源码及工程配套的海光后端。适用于Linux x86_64、海光BW100（gfx936）及DTK 26.04。各工程的接口映射和编译选项有差异，请使用当前仓库中的uptk目录。

## 使用前检查

在已安装海光驱动与DTK的环境中，从仓库根目录执行下列命令。若DTK安装位置不同，请先检查uptk/backends/hygon中的默认路径。

```bash
source /opt/dtk-26.04/env.sh
export UPTK_ROOT="$PWD/uptk"
export UPTK_BACKEND=hygon
export UPTK_DIR="$UPTK_ROOT/cmake"
command -v hipcc
test -r "$UPTK_ROOT/include/uptk.h"
```

- 通用入口为`uptk/include/uptk.h`。直接调用编译器时需指定`-DUPTK_BACKEND_HYGON`和`-I$UPTK_ROOT/include`。设备代码使用hipcc，目标参数为`--offload-arch=gfx936`。
- 使用CMake的适配工程可通过`-DCMAKE_TOOLCHAIN_FILE="$UPTK_ROOT/cmake/uptk-toolchain.cmake" -DUPTK_BACKEND=hygon`选择后端。请另行安装各项目依赖。
- 传统构建系统中出现的nvcc、CUDA库名和目录参数可能仍是原构建系统的输入。部分工程历史构建使用额外的编译器包装脚本将这些参数映射到DTK。仓库不附带生成这些包装脚本的迁移工具或原服务器的工具链镜像。
- 本次发布检查覆盖源码、接口文件和版本提交，尚未对公开快照完成独立环境的全量重建与设备回归。历史记录仅对应当时的具体版本和测试参数。

## 版本与许可

保留上游源码及其版权、许可和第三方声明。变更主要涉及设备接口、内核或构建配置，以及随工程提供的UPTK适配文件。各文件的许可范围请参照原项目和组件声明。未随仓库发布供应商驱动、SDK、私有测试环境或迁移智能体。
