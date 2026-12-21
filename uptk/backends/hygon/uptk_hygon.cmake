# 自动生成：UPTK 后端 海光 BW100（DTK 26.04） 的 CMake 配置。生成工具 tools/gen_cmake.py，请勿手工修改。
# 本文件的全部内容来自自动探查（build/platform/hygon.json），是唯一包含平台信息的 CMake 文件。
set(UPTK_PLATFORM_CXX_COMPILER "/opt/dtk-26.04/bin/hipcc")
set(UPTK_PLATFORM_INCLUDE_DIRS "${CMAKE_CURRENT_LIST_DIR}/include;/opt/dtk-26.04/hip/include;/opt/dtk-26.04/include")
set(UPTK_PLATFORM_LINK_DIRS "/opt/dtk-26.04/lib")
set(UPTK_PLATFORM_RPATH_OPTIONS "-Wl,-rpath,/opt/dtk-26.04/lib")
set(UPTK_DEVICE_COMPILE_OPTIONS "-x;hip;--offload-arch=gfx936")
# 本后端对标的 CUDA 版本（按平台能力推断，与 UPTKRT_VERSION 一致），替代工程中的 CUDA 编译器/工具包版本
set(UPTK_CUDA_VERSION "12.6")
# 原 nvcc 参数的对照表（由智能体生成）
set(UPTK_CUDA_FLAG_MAP "-std=c++17|keep|;-Wno-deprecated-gpu-targets|replace|;-use_fast_math|replace|;-D_FORCE_INLINES|keep|;-Xcompiler|pass_next|;-fopenmp=libomp|keep|")
set(UPTK_PLATFORM_LIB_fft "hipfft")  # cuFFT → hipfft
