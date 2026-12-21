# GROMACS-UPTK · 海光BW100 / 沐曦C500

GROMACS 2024.6分子动力学模拟源码适配。仓库包括[非键相互作用内核](src/gromacs/nbnxm/cuda)、[长程静电计算](src/gromacs/ewald)、海光与沐曦两套平台适配文件。

[平台配置](UPTK-NOTES.md) · [海光后端](uptk/backends/hygon) · [沐曦后端](uptk/backends/metax) · [测试数据](validation/metax.csv)

## 构建配置

原测试采用混合精度、OpenMP和单进程运行。构建目标为gmx。请先载入平台SDK和UPTK构建环境，再选择以下配置。旧构建界面使用GMX_GPU=CUDA表示需要编译的设备代码路径，实际设备编译器和数学库由后端决定。

| 配置项 | BW100 | C500 |
|---|---|---|
| UPTK_BACKEND | hygon | metax |
| 设备编译器 | hipcc | mxcc |
| CPU快速傅里叶变换 | 自行构建FFTW | 外部单精度FFTW 3.3.8 |
| 设备快速傅里叶变换 | DTK配套库 | mcFFT |

沐曦版[编译分发脚本](uptk/backends/metax/uptk-cxx)来自原构建归档，已将头文件位置改成相对路径。普通C++源文件使用GCC，设备源文件由mxcc处理。原配置还使用了UPTK生成的CUDA工具链兼容目录，需自行准备。外部FFTW通过FFTWF_INCLUDE_DIR和FFTWF_LIBRARY指定。

## 验证记录

C500历史测试中42个短算例通过势能检查，另有38个算例完成2000步性能测试。表中的势能取自短算例。耗时采用运行中途重置计时器后GROMACS报告的Wall t，包含CPU与GPU协同工作。未做长程测试的4例保留空值。C500为切片环境，跨平台时间仅供核对。

[上游说明](README) · [引用信息](CITATION.cff) · [作者](AUTHORS) · [许可文本](COPYING)
