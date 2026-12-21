# UPTK双平台源码说明

本仓库按工程提供UPTK接口、海光BW100及沐曦C500后端。两个平台应使用独立源码副本和构建目录。历史测试在Linux x86_64环境完成。发布时没有重新执行整套编译与GPU回归，具体还原范围见首页。

| 项目 | 海光BW100 | 沐曦C500 |
|---|---|---|
| 软件栈 | DTK 26.04 | MACA 3.5.3系列 |
| 架构 | gfx936 | xcore1000 |
| 设备编译器 | hipcc | mxcc |
| CMake后端 | `-DUPTK_BACKEND=hygon` | `-DUPTK_BACKEND=metax` |
| 预处理宏 | `-DUPTK_BACKEND_HYGON` | `-DUPTK_BACKEND_METAX` |
| 后端文件 | [hygon](uptk/backends/hygon) | [metax](uptk/backends/metax) |

## 配置顺序

1. 在已分配目标设备的计算节点载入相应SDK。默认路径为`/opt/dtk-26.04`和`/opt/maca-3.5.3`，安装位置不同时相应调整环境脚本及CMake配置。
2. 若本仓库提供`metax/platform.patch`，在干净的沐曦副本中先执行`git apply --check metax/platform.patch`，再执行`git apply metax/platform.patch`。海光版本不应用此补丁。
3. 直接编译时将仓库的`uptk/include`加入包含路径，选择一个平台宏。[统一入口](uptk/include/uptk.h)负责选择对应后端。CMake工程使用`-DCMAKE_TOOLCHAIN_FILE="$PWD/uptk/cmake/uptk-toolchain.cmake"`并显式设置后端。
4. 部分上游构建系统仍把nvcc及CUDA库名作为输入。历史构建依赖额外的UPTK工具链包装环境来转换这些参数。仓库提供工程适配文件，不含自动迁移工具、完整工具链镜像或供应商SDK。仅克隆仓库不足以复现所有原构建命令。

公共入口和CMake模块由保存的双平台适配层整理，机器专用路径已改用相对位置。项目专用头文件不可随意替换。沐曦历史数据来自C500切片，主机资源和设备配额会影响结果，计时数据仅对应所记录配置。

原作者和组件的许可证及第三方声明保留在项目中，新增文件的适用范围请结合各自声明阅读。
